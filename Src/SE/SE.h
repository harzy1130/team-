#pragma once
#include <memory>

class KdSoundInstance;

class C_SE
{
public:
    bool Init();
    void Release();
    void PlayBoss1Defeat();
    static C_SE& GetInstance() { static C_SE instance; return instance; }

private:
    C_SE() = default;
    C_SE(const C_SE&) = delete;
    C_SE& operator=(const C_SE&) = delete;
    std::shared_ptr<KdSoundInstance> m_boss1Defeat;
};

#define SE C_SE::GetInstance()
