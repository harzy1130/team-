#include "Pch.h"
#include "SlowMotion.h"
#include <cmath>

bool SlowMotion::Start(float timeScale, float durationSeconds)
{
    if (!std::isfinite(timeScale) || timeScale <= 0.0f || timeScale > 1.0f
        || !std::isfinite(durationSeconds) || durationSeconds <= 0.0f) return false;
    m_timeScale = timeScale;
    m_remainingSeconds = durationSeconds;
    m_worldAccumulator = 0.0f;
    m_lastUpdate = Clock::now();
    return true;
}

void SlowMotion::Reset()
{
    m_timeScale = 1.0f;
    m_remainingSeconds = 0.0f;
    m_worldAccumulator = 0.0f;
    m_lastUpdate = Clock::now();
}

bool SlowMotion::Update()
{
    const auto now = Clock::now();
    const float seconds = std::chrono::duration<float>(now - m_lastUpdate).count();
    m_lastUpdate = now;
    return Update(seconds);
}

bool SlowMotion::Update(float realDeltaSeconds)
{
    if (!IsActive()) return true;
    if (std::isfinite(realDeltaSeconds) && realDeltaSeconds > 0.0f)
        m_remainingSeconds -= realDeltaSeconds;
    // 効果時間は遅くしない。処理停止後も残り時間を延長しない。
    if (m_remainingSeconds <= 0.00001f)
    {
        Reset();
        return true;
    }
    // 既存の移動量や攻撃タイマーは1更新あたりの値なので、固定更新の頻度を変える。
    m_worldAccumulator += m_timeScale;
    if (m_worldAccumulator + 0.00001f < 1.0f) return false;
    m_worldAccumulator -= 1.0f;
    return true;
}
