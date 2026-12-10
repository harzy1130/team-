#include "Pch.h"
#include "PoisonSwampParticles.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
    float RandomRange(float minimum, float maximum)
    {
        return minimum + (maximum - minimum) * (static_cast<float>(std::rand()) / RAND_MAX);
    }
}

void C_PoisonSwampParticles::Update(bool emitting, const Math::Vector2& position, float width)
{
    for (auto& bubble : m_bubbles)
    {
        bubble.position += bubble.velocity;
        ++bubble.age;
    }
    m_bubbles.erase(std::remove_if(m_bubbles.begin(), m_bubbles.end(),
        [](const Bubble& bubble) { return bubble.age >= bubble.lifespan; }), m_bubbles.end());

    if (!emitting || ++m_emissionFrames < 4) return;
    m_emissionFrames = 0;
    if (m_bubbles.size() >= 32) return;

    Bubble bubble;
    bubble.position = position + Math::Vector2(RandomRange(-width * 0.42f, width * 0.42f), 4.0f);
    bubble.velocity = {RandomRange(-0.12f, 0.12f), RandomRange(0.45f, 0.85f)};
    bubble.size = RandomRange(6.0f, 11.0f);
    bubble.age = 0;
    bubble.lifespan = 32 + std::rand() % 17;
    m_bubbles.push_back(bubble);
}

void C_PoisonSwampParticles::Draw(const Math::Vector2& cameraPosition, const KdTexture& texture, float zoom) const
{
    if (texture.GetInfo().Width == 0 || texture.GetInfo().Height == 0) return;

    // 生成画像の透明な余白を除き、小さな泡として描画する。
    const Math::Rectangle source(560, 342, 416, 390);
    auto& sprite = SHADER.m_spriteShader;
    if (!std::isfinite(zoom) || zoom <= 0.0f) zoom = 1.0f;
    for (const auto& bubble : m_bubbles)
    {
        const float progress = static_cast<float>(bubble.age) / bubble.lifespan;
        const int size = static_cast<int>(std::lround(bubble.size * (0.7f + 0.5f * progress)));
        const auto drawPosition = (bubble.position - cameraPosition) * zoom;
        sprite.SetMatrix(Math::Matrix::CreateScale(zoom, zoom, 1.0f)
            * Math::Matrix::CreateTranslation(drawPosition.x, drawPosition.y, 0.0f));
        const Math::Color color(1.0f, 1.0f, 1.0f, (1.0f - progress) * 0.85f);
        sprite.DrawTex(&texture,
            0, 0,
            size, size, &source, &color, {0.5f, 0.5f});
    }
    sprite.SetMatrix(Math::Matrix::Identity);
}

void C_PoisonSwampParticles::Reset()
{
    m_bubbles.clear();
    m_emissionFrames = 0;
}

