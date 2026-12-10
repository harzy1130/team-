#pragma once
#include <chrono>

// 時間倍率と残り時間だけを管理する。キー入力やゲームオブジェクトは参照しない。
class SlowMotion
{
public:
    bool Start(float timeScale, float durationSeconds);
    void Reset();
    // 毎描画フレーム呼び、ワールドの固定更新を行うフレームならtrueを返す。
    bool Update();
    bool Update(float realDeltaSeconds);
    bool IsActive() const { return m_remainingSeconds > 0.0f; }
    float GetTimeScale() const { return m_timeScale; }
    float GetRemainingSeconds() const { return m_remainingSeconds; }

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point m_lastUpdate = Clock::now();
    float m_timeScale = 1.0f;
    float m_remainingSeconds = 0.0f;
    float m_worldAccumulator = 0.0f;
};
