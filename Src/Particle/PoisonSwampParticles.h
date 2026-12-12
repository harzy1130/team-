#pragma once

#include "Pch.h"
#include <vector>

// 毒沼の位置から発生し、上昇しながら消える泡のパーティクル。
class C_PoisonSwampParticles
{
public:
    static bool PreloadMistTexture();
    void Update(bool emitting, const Math::Vector2& position, float width);
    void Draw(const Math::Vector2& cameraPosition, const KdTexture& texture, float zoom = 1.0f) const;
    void Reset();

private:
    struct Bubble
    {
        Math::Vector2 position;
        Math::Vector2 velocity;
        float size;
        int age;
        int lifespan;
    };

    std::vector<Bubble> m_bubbles;
    struct Mist
    {
        Math::Vector2 position;
        Math::Vector2 velocity;
        float size;
        float phase;
        bool foreground;
        int age;
        int lifespan;
    };
    std::vector<Mist> m_mist;
    int m_emissionFrames = 0;
    int m_mistEmissionFrames = 0;
};

// 毒針が通過した経路に残す霧。弾が消えても、寿命まで独立して更新する。
class C_PoisonNeedleTrailParticles
{
public:
    void EmitSegment(const Math::Vector2& start, const Math::Vector2& end);
    void Update();
    void Draw(const Math::Vector2& cameraPosition, float zoom = 1.0f) const;
    void Reset();

private:
    float Random(float minimum, float maximum);
    struct Puff
    {
        Math::Vector2 position;
        Math::Vector2 velocity;
        float size;
        float angle;
        int age;
        int lifespan;
    };
    std::vector<Puff> m_puffs;
    unsigned int m_randomState = 0x5a17c93du;
};

