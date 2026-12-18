#include "Pch.h"
#include "SE.h"

namespace
{
    constexpr int BgmReturnDelayFrames = 60 * 3; // 60 FPSで脱戦後3秒待機する。
    constexpr int BgmFadeOutFrames = 60; // 60 FPSで約1秒かけて消音する。

    std::shared_ptr<KdSoundInstance> LoadSound(const char* path)
    {
        auto sound = std::make_shared<KdSoundEffect>();
        if (sound->Load(path))
        {
            auto instance = sound->CreateInstance(false);
            if (instance) return instance;
        }
        const std::string message = std::string("SE: failed to prepare sound: ") + path + "\n";
        OutputDebugStringA(message.c_str());
        return nullptr;
    }
}

bool C_SE::Init(const char* titleBgmPath)
{
    Release();
    // 交戦開始時の読み込み停止を避けるため、起動時に全音源を用意する。
    m_boss1Defeat = LoadSound("Sound/Boss1Defeat.wav");
    m_stageSelectBgm = LoadSound("Sound/BGM/01_Solemn_Theme.wav");
    m_normalBgm = LoadSound("Sound/BGM/02_Exploration_Stars.wav");
    m_battleBgm = LoadSound("Sound/BGM/03_Battle.wav");
    m_bossBattleBgm = LoadSound("Sound/BGM/04_Boss_Battle.wav");
    m_attackSword = LoadSound("Sound/Attack_Sword.wav");
    SetSeVolume(m_seVolume);
    // 音源だけを準備し、再生する曲は Scene の状態から選ぶ。
    if (titleBgmPath != nullptr && titleBgmPath[0] != '\0')
        m_titleBgm = LoadSound(titleBgmPath);
    return m_boss1Defeat != nullptr && m_stageSelectBgm != nullptr
        && m_normalBgm != nullptr && m_battleBgm != nullptr && m_bossBattleBgm != nullptr
        && m_attackSword != nullptr;
}

void C_SE::UpdateBgm(BgmContext context, bool inCombat)
{
    // 脱戦待機は探索中だけ使い、タイトル・選択・ボス戦へ持ち越さない。
    if (context != BgmContext::Field) m_combatReleaseFramesRemaining = 0;
    else if (inCombat) m_combatReleaseFramesRemaining = BgmReturnDelayFrames;
    else if (m_combatReleaseFramesRemaining > 0) --m_combatReleaseFramesRemaining;
    BgmTrack next = BgmTrack::None;
    switch (context)
    {
    case BgmContext::Title: next = m_titleBgm ? BgmTrack::Title : BgmTrack::None; break;
    case BgmContext::StageSelect: next = BgmTrack::StageSelect; break;
    case BgmContext::BossBattle: next = BgmTrack::BossBattle; break;
    case BgmContext::Field:
        next = (inCombat || m_combatReleaseFramesRemaining > 0) ? BgmTrack::Battle : BgmTrack::Normal;
        break;
    }
    // タイトルへ戻ったときは、他の曲を即座に止めて風の音へ戻す。
    if (context == BgmContext::Title && m_currentBgm != BgmTrack::Title && m_currentBgm != BgmTrack::None)
        StopBgm();
    const auto currentSound = GetBgmSound(m_currentBgm);
    if (next == m_currentBgm)
    {
        // 脱戦後のフェード中に再交戦したら、再生位置を保って音量を戻す。
        if (m_bgmFadeFrames > 0)
        {
            --m_bgmFadeFrames;
            if (currentSound) currentSound->SetVolume(m_bgmVolume
                * (1.0f - static_cast<float>(m_bgmFadeFrames) / BgmFadeOutFrames));
        }
        else if (currentSound) currentSound->SetVolume(m_bgmVolume);
        return;
    }
    if (m_currentBgm != BgmTrack::None && currentSound)
    {
        ++m_bgmFadeFrames;
        currentSound->SetVolume(m_bgmVolume
            * (1.0f - static_cast<float>(m_bgmFadeFrames) / BgmFadeOutFrames));
        if (m_bgmFadeFrames < BgmFadeOutFrames) return;
    }
    // 無音まで下げてから停止し、次の曲を開始する。
    StopBgm();
    m_currentBgm = next;
    const auto sound = GetBgmSound(next);
    if (!sound) return;
    sound->SetVolume(m_bgmVolume);
    sound->Play(true, false);
}

std::shared_ptr<KdSoundInstance> C_SE::GetBgmSound(BgmTrack track) const
{
    switch (track)
    {
    case BgmTrack::Title: return m_titleBgm;
    case BgmTrack::StageSelect: return m_stageSelectBgm;
    case BgmTrack::Normal: return m_normalBgm;
    case BgmTrack::Battle: return m_battleBgm;
    case BgmTrack::BossBattle: return m_bossBattleBgm;
    default: return nullptr;
    }
}

void C_SE::StopBgm()
{
    if (m_titleBgm) m_titleBgm->Stop();
    if (m_stageSelectBgm) m_stageSelectBgm->Stop();
    if (m_normalBgm) m_normalBgm->Stop();
    if (m_battleBgm) m_battleBgm->Stop();
    if (m_bossBattleBgm) m_bossBattleBgm->Stop();
    m_currentBgm = BgmTrack::None;
    m_bgmFadeFrames = 0;
}

void C_SE::PlayBoss1Defeat()
{
    //if (m_boss1Defeat) m_boss1Defeat->Play(false);
}

void C_SE::PlayAttackSword()
{
    if (m_attackSword) m_attackSword->Play(false);
}

void C_SE::Release()
{
    StopBgm();
    m_combatReleaseFramesRemaining = 0;
    if (m_boss1Defeat) m_boss1Defeat->Stop();
    m_boss1Defeat.reset();
    if (m_attackSword) m_attackSword->Stop();
    m_attackSword.reset();
    m_titleBgm.reset();
    m_stageSelectBgm.reset();
    m_normalBgm.reset();
    m_battleBgm.reset();
    m_bossBattleBgm.reset();
}

void C_SE::SetBgmVolume(float volume)
{
    if (std::isfinite(volume)) m_bgmVolume=std::max(0.0f,std::min(volume,1.0f));
}

void C_SE::SetSeVolume(float volume)
{
    if (!std::isfinite(volume)) return;
    m_seVolume=std::max(0.0f,std::min(volume,1.0f));
    if (m_boss1Defeat) m_boss1Defeat->SetVolume(m_seVolume);
    if (m_attackSword) m_attackSword->SetVolume(m_seVolume);
}
