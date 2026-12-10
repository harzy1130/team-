#include "Pch.h"
#include "EnemyDustParticles.h"
#include <algorithm>
#include <cmath>

namespace
{
    KdTexture& DustTexture()
    {
        static KdTexture texture;
        return texture;
    }
    constexpr std::size_t MaxParticles = 96;
}

bool C_EnemyDustParticles::PreloadTexture()
{
    auto& texture = DustTexture();
    return texture.GetInfo().Width > 0 || texture.Load("Texture/smoke.png");
}

float C_EnemyDustParticles::Random(float minimum, float maximum)
{
    // 戦闘側の乱数を消費せず、粒子ごとに形と動きを変える。
    m_randomState ^= m_randomState << 13;
    m_randomState ^= m_randomState >> 17;
    m_randomState ^= m_randomState << 5;
    return minimum + (maximum - minimum) * (m_randomState & 0xffffffu) / 16777215.0f;
}

void C_EnemyDustParticles::Add(const Math::Vector2& feet, float velocityX, bool landing)
{
    if (m_particles.size() >= MaxParticles) return;
    Particle p;
    p.position = feet + Math::Vector2(Random(-7.0f, 7.0f), Random(0.5f, 2.0f));
    p.velocity = {velocityX, landing ? Random(0.5f, 1.4f) : Random(0.25f, 0.7f)};
    p.size = landing ? Random(14.0f, 23.0f) : Random(10.0f, 16.0f);
    p.stretch = Random(1.1f, 1.6f);
    p.shade = Random(0.85f, 1.08f);
    p.age = 0;
    p.lifetime = static_cast<int>(landing ? Random(24.0f, 35.0f) : Random(16.0f, 25.0f));
    m_particles.push_back(p);
}

void C_EnemyDustParticles::EmitDash(const Math::Vector2& feet, int direction)
{
    if (!std::isfinite(feet.x) || !std::isfinite(feet.y)) return;
    // 突進中の実移動があるときだけ呼ばれ、2フレームに1度、後方へ砂を出す。
    if ((m_dashFrames++ % 2) != 0) return;
    const float sign = direction < 0 ? -1.0f : 1.0f;
    for (int i = 0; i < 2; ++i) Add(feet, -sign * Random(0.5f, 1.6f), false);
}

void C_EnemyDustParticles::EmitLanding(const Math::Vector2& feet)
{
    if (!std::isfinite(feet.x) || !std::isfinite(feet.y)) return;
    for (int i = 0; i < 14; ++i)
        Add(feet, (i % 2 == 0 ? -1.0f : 1.0f) * Random(0.8f, 2.6f), true);
}

void C_EnemyDustParticles::Update()
{
    for (auto& p : m_particles)
    {
        p.position += p.velocity;
        p.velocity.x *= 0.94f;
        p.velocity.y *= 0.97f;
        ++p.age;
    }
    m_particles.erase(std::remove_if(m_particles.begin(), m_particles.end(),
        [](const Particle& p) { return p.age >= p.lifetime; }), m_particles.end());
}

void C_EnemyDustParticles::Draw(const Math::Vector2& cameraPosition, float zoom) const
{
    const auto& texture = DustTexture();
    const auto& info = texture.GetInfo();
    if (info.Width == 0 || info.Height == 0) return;
    if (!std::isfinite(zoom) || zoom <= 0.0f) zoom = 1.0f;
    const Math::Rectangle source(0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
    auto& sprite = SHADER.m_spriteShader;
    for (const auto& p : m_particles)
    {
        const float progress = static_cast<float>(p.age) / p.lifetime;
        const float size = p.size * (0.7f + progress);
        const float alpha = std::min(1.0f, (p.age + 1) / 3.0f)
            * (1.0f - progress) * (1.0f - progress) * 0.65f;
        const Math::Color color(0.76f * p.shade, 0.59f * p.shade, 0.36f * p.shade, alpha);
        const auto position = (p.position - cameraPosition) * zoom;
        sprite.SetMatrix(Math::Matrix::CreateScale(zoom, zoom, 1.0f)
            * Math::Matrix::CreateTranslation(position.x, position.y, 0.0f));
        sprite.DrawTex(&texture, 0, 0,
            static_cast<int>(std::lround(size * p.stretch)), static_cast<int>(std::lround(size)),
            &source, &color, {0.5f, 0.0f});
    }
    sprite.SetMatrix(Math::Matrix::Identity);
}

void C_EnemyDustParticles::Reset()
{
    m_particles.clear();
    m_dashFrames = 0;
}
