#include "Pch.h"
#include "PoisonSwampParticles.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
    KdTexture& MistTexture()
    {
        static KdTexture texture;
        return texture;
    }
    float RandomRange(float minimum, float maximum)
    {
        return minimum + (maximum - minimum) * (static_cast<float>(std::rand()) / RAND_MAX);
    }
}

// 既存の柔らかい煙画像を共有し、緑色の毒霧として描画する。
bool C_PoisonSwampParticles::PreloadMistTexture()
{
    auto& texture = MistTexture();
    return texture.GetInfo().Width > 0 || texture.Load("Texture/smoke.png");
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

    for (auto& mist : m_mist)
    {
        mist.position += mist.velocity;
        mist.velocity.x *= 0.985f;
        ++mist.age;
    }
    m_mist.erase(std::remove_if(m_mist.begin(), m_mist.end(),
        [](const Mist& mist) { return mist.age >= mist.lifespan; }), m_mist.end());

    if (!emitting)
    {
        m_emissionFrames = 0;
        m_mistEmissionFrames = 0;
        return;
    }
    // 濃い手前の霧と、淡い奥の霧を重ねて、液面に厚みを持たせる。
    if (++m_mistEmissionFrames >= 6)
    {
        m_mistEmissionFrames = 0;
        for (int layer = 0; layer < 2 && m_mist.size() < 48; ++layer)
        {
            Mist mist;
            mist.foreground = layer == 1;
            mist.position = position + Math::Vector2(
                RandomRange(-width * 0.42f, width * 0.42f), layer == 0 ? 12.0f : 4.0f);
            mist.velocity = {RandomRange(-0.22f, 0.22f), RandomRange(0.18f, 0.38f)};
            mist.size = RandomRange(22.0f, 36.0f);
            mist.phase = RandomRange(0.0f, DirectX::XM_2PI);
            mist.age = 0;
            mist.lifespan = 54 + std::rand() % 25;
            m_mist.push_back(mist);
        }
    }

    if (++m_emissionFrames < 4) return;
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
    const auto drawMist = [&](bool foreground)
    {
        const auto& mistTexture = MistTexture();
        const auto& info = mistTexture.GetInfo();
        if (info.Width == 0 || info.Height == 0) return;
        const Math::Rectangle mistSource(0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
        for (const auto& mist : m_mist)
        {
            if (mist.foreground != foreground) continue;
            const float progress = static_cast<float>(mist.age) / mist.lifespan;
            const float fade = std::min(1.0f, (mist.age + 1) / 10.0f)
                * (1.0f - progress) * (1.0f - progress);
            const float size = mist.size * (0.8f + progress * 0.9f);
            const auto sway = Math::Vector2(std::sin(mist.age * 0.07f + mist.phase) * 3.0f, 0.0f);
            const auto position = (mist.position + sway - cameraPosition) * zoom;
            const Math::Color color = foreground
                ? Math::Color(0.50f, 0.95f, 0.18f, fade * 0.24f)
                : Math::Color(0.24f, 0.64f, 0.10f, fade * 0.18f);
            sprite.SetMatrix(Math::Matrix::CreateScale(zoom, zoom, 1.0f)
                * Math::Matrix::CreateTranslation(position.x, position.y, 0.0f));
            sprite.DrawTex(&mistTexture, 0, 0,
                static_cast<int>(std::lround(size * 1.8f)), static_cast<int>(std::lround(size)),
                &mistSource, &color, {0.5f, 0.5f});
        }
    };
    drawMist(false);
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
    drawMist(true);
    sprite.SetMatrix(Math::Matrix::Identity);
}

void C_PoisonSwampParticles::Reset()
{
    m_bubbles.clear();
    m_mist.clear();
    m_emissionFrames = 0;
    m_mistEmissionFrames = 0;
}

// 尾霧専用の乱数を使い、敵の行動などに使う rand() の順序を変えない。
float C_PoisonNeedleTrailParticles::Random(float minimum, float maximum)
{
    m_randomState ^= m_randomState << 13;
    m_randomState ^= m_randomState >> 17;
    m_randomState ^= m_randomState << 5;
    return minimum + (maximum - minimum) * (m_randomState & 0xffffffu) / 16777215.0f;
}

// 衝突補正後の移動区間から、針先ではなく針の後方へ霧を配置する。
void C_PoisonNeedleTrailParticles::EmitSegment(const Math::Vector2& start, const Math::Vector2& end)
{
    const auto delta = end - start;
    const float length = delta.Length();
    if (!std::isfinite(start.x) || !std::isfinite(start.y) || !std::isfinite(end.x)
        || !std::isfinite(end.y) || !std::isfinite(length) || length < 0.01f || length > 512.0f) return;
    constexpr std::size_t MaxPuffs = 256;
    if (m_puffs.size() >= MaxPuffs) return;
    if (m_puffs.capacity() < MaxPuffs) m_puffs.reserve(MaxPuffs);
    const Math::Vector2 direction = delta * (1.0f / length);
    const Math::Vector2 normal(-direction.y, direction.x);
    const int count = std::min(16, std::max(1, static_cast<int>(std::ceil(length / 5.0f))));
    for (int i = 0; i < count && m_puffs.size() < MaxPuffs; ++i)
    {
        Puff puff;
        puff.position = start + delta * ((i + 0.5f) / count) - direction * 18.0f
            + normal * Random(-2.0f, 2.0f);
        puff.velocity = direction * -0.12f + Math::Vector2(Random(-0.12f, 0.12f), Random(0.05f, 0.22f));
        puff.size = Random(7.0f, 12.0f);
        puff.angle = std::atan2(direction.y, direction.x);
        puff.age = 0;
        puff.lifespan = static_cast<int>(Random(14.0f, 23.0f));
        m_puffs.push_back(puff);
    }
}

// 弾とは別に寿命を進め、命中後の尾霧も自然に消す。
void C_PoisonNeedleTrailParticles::Update()
{
    for (auto& puff : m_puffs)
    {
        puff.position += puff.velocity;
        ++puff.age;
    }
    m_puffs.erase(std::remove_if(m_puffs.begin(), m_puffs.end(),
        [](const Puff& puff) { return puff.age >= puff.lifespan; }), m_puffs.end());
}

// 毒沼と同じ煙画像・緑色を使い、飛行方向に沿って薄く広げて描画する。
void C_PoisonNeedleTrailParticles::Draw(const Math::Vector2& cameraPosition, float zoom) const
{
    const auto& texture = MistTexture();
    const auto& info = texture.GetInfo();
    if (info.Width == 0 || info.Height == 0) return;
    if (!std::isfinite(zoom) || zoom <= 0.0f) zoom = 1.0f;
    const Math::Rectangle source(0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
    auto& sprite = SHADER.m_spriteShader;
    for (const auto& puff : m_puffs)
    {
        const float progress = static_cast<float>(puff.age) / puff.lifespan;
        const float fade = std::min(1.0f, (puff.age + 1) / 2.0f)
            * (1.0f - progress) * (1.0f - progress);
        const float size = puff.size * (0.75f + progress * 0.9f);
        const auto position = (puff.position - cameraPosition) * zoom;
        const Math::Color color(0.40f, 0.94f, 0.15f, fade * 0.32f);
        sprite.SetMatrix(Math::Matrix::CreateScale(zoom, zoom, 1.0f)
            * Math::Matrix::CreateRotationZ(puff.angle)
            * Math::Matrix::CreateTranslation(position.x, position.y, 0.0f));
        sprite.DrawTex(&texture, 0, 0,
            static_cast<int>(std::lround(size * 1.6f)), static_cast<int>(std::lround(size)),
            &source, &color, {0.5f, 0.5f});
    }
    sprite.SetMatrix(Math::Matrix::Identity);
}

// ステージ切り替え・敵の消滅時に、残っている尾霧をすべて破棄する。
void C_PoisonNeedleTrailParticles::Reset()
{
    m_puffs.clear();
    m_randomState = 0x5a17c93du;
}

