#include "Pch.h"
#include "SE.h"

bool C_SE::Init()
{
    Release();
    // ボス撃破時に読み込みで停止しないよう、起動時に音声を準備する。
    auto sound = std::make_shared<KdSoundEffect>();
    if (!sound->Load("Sound/Boss1Defeat.wav")) return false;
    m_boss1Defeat = sound->CreateInstance(false);
    return m_boss1Defeat != nullptr;
}

void C_SE::PlayBoss1Defeat()
{
    if (m_boss1Defeat) m_boss1Defeat->Play(false);
}

void C_SE::Release()
{
    if (m_boss1Defeat) m_boss1Defeat->Stop();
    m_boss1Defeat.reset();
}
