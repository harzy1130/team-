#include "Pch.h"
#include "SE.h"

namespace
{
    constexpr float BgmVolume = 0.35f;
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

bool C_SE::Init()
{
    Release();
    // 交戦開始時の読み込み停止を避けるため、起動時に全音源を用意する。
    m_boss1Defeat = LoadSound("Sound/Boss1Defeat.wav");
    m_normalBgm = LoadSound("Sound/BGM/DawnWinery.wav");
    m_battleBgm = LoadSound("Sound/BGM/RiteOfBattle.wav");
    UpdateBgm(false);
    return m_boss1Defeat != nullptr && m_normalBgm != nullptr && m_battleBgm != nullptr;
}

void C_SE::UpdateBgm(bool inCombat)
{
    if (inCombat) m_combatReleaseFramesRemaining = BgmReturnDelayFrames;
    else if (m_combatReleaseFramesRemaining > 0) --m_combatReleaseFramesRemaining;
    // 通常曲から戦闘曲への切替中も、最後の交戦から待機時間を数える。
    const BgmTrack next = (inCombat || m_combatReleaseFramesRemaining > 0)
        ? BgmTrack::Battle : BgmTrack::Normal;
    const auto& currentSound = m_currentBgm == BgmTrack::Battle ? m_battleBgm : m_normalBgm;
    if (next == m_currentBgm)
    {
        // 脱戦後のフェード中に再交戦したら、再生位置を保って音量を戻す。
        if (m_bgmFadeFrames > 0)
        {
            --m_bgmFadeFrames;
            if (currentSound) currentSound->SetVolume(BgmVolume
                * (1.0f - static_cast<float>(m_bgmFadeFrames) / BgmFadeOutFrames));
        }
        return;
    }
    if (m_currentBgm != BgmTrack::None && currentSound)
    {
        ++m_bgmFadeFrames;
        currentSound->SetVolume(BgmVolume
            * (1.0f - static_cast<float>(m_bgmFadeFrames) / BgmFadeOutFrames));
        if (m_bgmFadeFrames < BgmFadeOutFrames) return;
    }
    // 無音まで下げてから停止し、次の曲を開始する。
    StopBgm();
    m_currentBgm = next;
    const auto& sound = next == BgmTrack::Battle ? m_battleBgm : m_normalBgm;
    if (!sound) return;
    sound->SetVolume(BgmVolume);
    sound->Play(true, false);
}

void C_SE::StopBgm()
{
    if (m_normalBgm) m_normalBgm->Stop();
    if (m_battleBgm) m_battleBgm->Stop();
    m_currentBgm = BgmTrack::None;
    m_bgmFadeFrames = 0;
}

void C_SE::PlayBoss1Defeat()
{
    if (m_boss1Defeat) m_boss1Defeat->Play(false);
}

void C_SE::Release()
{
    StopBgm();
    m_combatReleaseFramesRemaining = 0;
    if (m_boss1Defeat) m_boss1Defeat->Stop();
    m_boss1Defeat.reset();
    m_normalBgm.reset();
    m_battleBgm.reset();
}
