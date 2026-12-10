#pragma once
#include <memory>

class KdSoundInstance;

class C_SE
{
public:
    bool Init();
    void Release();
    void PlayBoss1Defeat();
    // 切替前の曲をフェードアウトし、通常曲へは脱戦後の待機時間も挟む。
    void UpdateBgm(bool inCombat);
    static C_SE& GetInstance() { static C_SE instance; return instance; }

private:
    C_SE() = default;
    C_SE(const C_SE&) = delete;
    C_SE& operator=(const C_SE&) = delete;
    enum class BgmTrack { None, Normal, Battle };
    void StopBgm();
    std::shared_ptr<KdSoundInstance> m_boss1Defeat;
    std::shared_ptr<KdSoundInstance> m_normalBgm;
    std::shared_ptr<KdSoundInstance> m_battleBgm;
    BgmTrack m_currentBgm = BgmTrack::None;
    int m_combatReleaseFramesRemaining = 0;
    int m_bgmFadeFrames = 0;
};

#define SE C_SE::GetInstance()
