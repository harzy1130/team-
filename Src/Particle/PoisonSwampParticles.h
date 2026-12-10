#pragma once

#include "Pch.h"
#include <vector>

// 毒沼の位置から発生し、上昇しながら消える泡のパーティクル。
class C_PoisonSwampParticles
{
public:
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
    int m_emissionFrames = 0;
};

