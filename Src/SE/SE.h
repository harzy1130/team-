#pragma once
#include <memory>

class KdSoundInstance;

class C_SE
{
public:
    enum class BgmContext { Title, StageSelect, Field, BossBattle };
    // タイトル曲は任意。未指定・読み込み失敗時はタイトルを無音にする。
    bool Init(const char* titleBgmPath = nullptr);
    void Release();
    void PlayBoss1Defeat();
	void PlayAttackSword();
    void SetBgmVolume(float volume);
    void SetSeVolume(float volume);
    float GetBgmVolume() const { return m_bgmVolume; }
    float GetSeVolume() const { return m_seVolume; }
    // 切替前の曲をフェードアウトし、通常曲へは脱戦後の待機時間も挟む。
    void UpdateBgm(BgmContext context, bool inCombat = false);
    static C_SE& GetInstance() { static C_SE instance; return instance; }

private:
    C_SE() = default;
    C_SE(const C_SE&) = delete;
    C_SE& operator=(const C_SE&) = delete;
    enum class BgmTrack { None, Title, StageSelect, Normal, Battle, BossBattle };
    std::shared_ptr<KdSoundInstance> GetBgmSound(BgmTrack track) const;
    void StopBgm();
    std::shared_ptr<KdSoundInstance> m_boss1Defeat;
    std::shared_ptr<KdSoundInstance> m_titleBgm;
    std::shared_ptr<KdSoundInstance> m_stageSelectBgm;
    std::shared_ptr<KdSoundInstance> m_normalBgm;
    std::shared_ptr<KdSoundInstance> m_battleBgm;
    std::shared_ptr<KdSoundInstance> m_bossBattleBgm;
    std::shared_ptr<KdSoundInstance> m_attackSword;
    BgmTrack m_currentBgm = BgmTrack::None;
    int m_combatReleaseFramesRemaining = 0;
    int m_bgmFadeFrames = 0;
    float m_bgmVolume = 0.35f;
    float m_seVolume = 1.0f;
};

#define SE C_SE::GetInstance()
