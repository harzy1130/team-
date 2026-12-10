#pragma once
#include "Pch.h"
#include <cstdint>
#include <vector>

// 敵専用の砂煙。足元のワールド座標を保存し、描画時だけカメラの倍率を適用する。
class C_EnemyDustParticles
{
public:
    static bool PreloadTexture();
    void Update();
    void EmitDash(const Math::Vector2& feet, int direction);
    void EmitLanding(const Math::Vector2& feet);
    void Draw(const Math::Vector2& cameraPosition, float zoom = 1.0f) const;
    void Reset();
    std::size_t GetCount() const { return m_particles.size(); }

private:
    struct Particle
    {
        Math::Vector2 position;
        Math::Vector2 velocity;
        float size;
        float stretch;
        float shade;
        int age;
        int lifetime;
    };
    float Random(float minimum, float maximum);
    void Add(const Math::Vector2& feet, float velocityX, bool landing);
    std::vector<Particle> m_particles;
    unsigned int m_dashFrames = 0;
    std::uint32_t m_randomState = 0x9e3779b9u;
};
