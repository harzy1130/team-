#include "Pch.h"
#include "EnemySkill.h"
#include <cmath>
#include "Map/Map.h"
#include "Player/PlayerBase.h"

void C_EnemySkill::Init(const DashSettings& settings)
{
    m_settings = settings;
    // 既存の地形衝突で補正できるよう、突進の移動量をマップチップ半分以下に制限する。
    m_settings.speed = std::max(0.0f, std::min(settings.speed, static_cast<float>(CHIP_RADIUS)));
    m_settings.windupFrames = std::max(0, settings.windupFrames);
    m_settings.dashFrames = std::max(1, settings.dashFrames);
    m_settings.activationRange = std::max(0.0f, settings.activationRange);
    m_settings.damageMultiplier = std::max(0.0f, settings.damageMultiplier);
    ResetEncounter();
}

void C_EnemySkill::ResetEncounter()
{
    m_state = State::Ready;
    m_frames = 0;
    m_direction = 1;
    m_used = false;
    m_hit = false;
    m_damageActive = false;
}

void C_EnemySkill::Cancel()
{
    m_state = m_used ? State::Spent : State::Ready;
    m_frames = 0;
    m_damageActive = false;
}

bool C_EnemySkill::Update(const HitBase& owner, const HitBase* target,
    bool engaged, bool grounded, float& horizontalMove)
{
    m_damageActive = false;
    if (!engaged || target == nullptr)
    {
        ResetEncounter();
        return false;
    }
    if (m_state == State::Spent) return false;

    if (m_state == State::Ready)
    {
        const auto delta = target->GetPos() - owner.GetPos();
        const bool sameHeight = owner.GetHitTop() > target->GetHitBottom()
            && owner.GetHitBottom() < target->GetHitTop();
        if (!grounded || !sameHeight || delta.x * delta.x + delta.y * delta.y
            > m_settings.activationRange * m_settings.activationRange) return false;

        m_used = true;
        m_hit = false;
        m_direction = delta.x < 0.0f ? -1 : 1;
        m_state = State::Windup;
        m_frames = m_settings.windupFrames;
    }

    if (m_state == State::Windup)
    {
        horizontalMove = 0.0f;
        if (m_frames > 0) { --m_frames; return true; }
        m_state = State::Dashing;
        m_frames = m_settings.dashFrames;
    }

    horizontalMove = m_settings.speed * m_direction;
    m_damageActive = true;
    if (--m_frames <= 0) m_state = State::Spent;
    return true;
}

namespace
{
    // 地形衝突で補正された実際の移動経路を使い、ターゲットとの接触を判定する。
    // 補正前の移動量では判定せず、壁の向こうにいるターゲットへの命中を防ぐ。
    bool SweepAxis(float startMin, float startMax, float targetMin, float targetMax,
        float movement, float& entry, float& exit)
    {
        if (std::abs(movement) < 0.0001f)
            return startMin < targetMax && startMax > targetMin;
        float a = (targetMin - startMax) / movement;
        float b = (targetMax - startMin) / movement;
        if (a > b) std::swap(a, b);
        entry = std::max(entry, a);
        exit = std::min(exit, b);
        return entry < exit;
    }
}

bool C_EnemySkill::TryHit(const HitBase& owner, const Math::Vector2& previousPos,
    const HitBase& target)
{
    if (!m_damageActive || m_hit) return false;
    const auto rect = owner.GetRect();
    const auto movement = owner.GetPos() - previousPos;
    float entry = 0.0f, exit = 1.0f;
    if (!SweepAxis(previousPos.x + rect.left, previousPos.x + rect.right,
        target.GetHitLeft(), target.GetHitRight(), movement.x, entry, exit)
        || !SweepAxis(previousPos.y + rect.bottom, previousPos.y + rect.top,
            target.GetHitBottom(), target.GetHitTop(), movement.y, entry, exit)) return false;
    m_hit = true;
    return true;
}

void C_EnemySkill::StopAtWall()
{
    Cancel();
}


void C_EnemyBackstepSkill::Init(const Settings& settings)
{
    m_settings = settings;
    m_settings.triggerRange = std::isfinite(settings.triggerRange) ? std::max(0.0f, settings.triggerRange) : 160.0f;
    m_settings.horizontalSpeed = std::isfinite(settings.horizontalSpeed)
        ? std::max(0.0f, std::min(settings.horizontalSpeed, static_cast<float>(CHIP_RADIUS))) : 16.0f;
    m_settings.jumpSpeed = std::isfinite(settings.jumpSpeed)
        ? std::max(1.0f, std::min(settings.jumpSpeed, static_cast<float>(CHIP_RADIUS))) : 12.0f;
    m_settings.windupFrames = std::max(0, settings.windupFrames);
    m_settings.horizontalFrames = std::max(1, settings.horizontalFrames);
    ResetEncounter();
}

void C_EnemyBackstepSkill::ResetEncounter()
{
    m_state = State::Ready; m_frames = 0; m_direction = 1; m_used = false;
}

void C_EnemyBackstepSkill::Cancel()
{
    m_state = m_used ? State::Spent : State::Ready;
    m_frames = 0;
}

bool C_EnemyBackstepSkill::Update(const HitBase& owner, const HitBase* target,
    bool engaged, bool grounded, float& horizontalMove, float& jumpSpeed)
{
    jumpSpeed = 0.0f;
    if (!engaged || target == nullptr) { ResetEncounter(); return false; }
    if (m_state == State::Spent) return false;
    if (m_state == State::Ready)
    {
        const auto delta = target->GetPos() - owner.GetPos();
        if (!grounded || delta.LengthSquared() > m_settings.triggerRange * m_settings.triggerRange) return false;
        m_used = true;
        m_direction = delta.x < 0.0f ? 1 : -1;
        m_state = State::Windup; m_frames = m_settings.windupFrames;
    }
    if (m_state == State::Windup)
    {
        horizontalMove = 0.0f;
        if (m_frames > 0) { --m_frames; return true; }
        jumpSpeed = m_settings.jumpSpeed;
        m_state = State::Jumping; m_frames = 0;
    }
    else if (grounded || m_frames >= 120)
    {
        m_state = State::Spent; return false;
    }
    horizontalMove = m_frames < m_settings.horizontalFrames ? m_direction * m_settings.horizontalSpeed : 0.0f;
    ++m_frames;
    return true;
}


namespace
{
    KdTexture& PoisonSwampTexture()
    {
        static KdTexture texture;
        return texture;
    }

    KdTexture& PoisonBubbleTexture()
    {
        static KdTexture texture;
        return texture;
    }

    // 元画像の明暗と透明度を維持し、GPU へ渡す色だけを毒の緑色へ統一する。
    bool LoadGreenPoisonTexture(KdTexture& texture, const wchar_t* path)
    {
        if (texture.GetInfo().Width > 0) return true;
        DirectX::ScratchImage original, converted;
        if (FAILED(DirectX::LoadFromWICFile(path, DirectX::WIC_FLAGS_NONE, nullptr, original))) return false;
        const auto* image = original.GetImage(0, 0, 0);
        if (image == nullptr) return false;
        if (image->format != DXGI_FORMAT_R8G8B8A8_UNORM)
        {
            if (FAILED(DirectX::Convert(*image, DXGI_FORMAT_R8G8B8A8_UNORM,
                DirectX::TEX_FILTER_DEFAULT, 0.0f, converted))) return false;
            image = converted.GetImage(0, 0, 0);
        }
        if (image == nullptr || image->width == 0 || image->height == 0
            || image->width > 4096 || image->height > 4096) return false;
        for (std::size_t y = 0; y < image->height; ++y)
            for (std::size_t x = 0; x < image->width; ++x)
            {
                auto* pixel = image->pixels + y * image->rowPitch + x * 4;
                const int light = std::max({pixel[0], pixel[1], pixel[2]});
                const int dark = std::min({pixel[0], pixel[1], pixel[2]});
                pixel[0] = static_cast<unsigned char>(dark + (light - dark) * 0.22f);
                pixel[1] = static_cast<unsigned char>(light);
                pixel[2] = static_cast<unsigned char>(dark + (light - dark) * 0.08f);
            }
        D3D11_SUBRESOURCE_DATA data = {};
        data.pSysMem = image->pixels;
        data.SysMemPitch = static_cast<UINT>(image->rowPitch);
        return texture.Create(static_cast<int>(image->width), static_cast<int>(image->height),
            DXGI_FORMAT_R8G8B8A8_UNORM, 1, &data);
    }
}

bool C_EnemyPoisonSwampSkill::PreloadTextures()
{
    auto& pool = PoisonSwampTexture();
    auto& bubble = PoisonBubbleTexture();
    return LoadGreenPoisonTexture(pool, L"Src/Enemy/Texture/Enemy2_PoisonSwamp.png")
        && LoadGreenPoisonTexture(bubble, L"Src/Enemy/Texture/Enemy2_PoisonBubble.png")
        && C_PoisonSwampParticles::PreloadMistTexture();
}

void C_EnemyPoisonSwampSkill::Init(const Settings& settings)
{
    m_settings = settings;
    m_settings.durationFrames = std::max(1, settings.durationFrames);
    m_settings.poisonSeconds = std::isfinite(settings.poisonSeconds)
        ? std::max(0.1f, settings.poisonSeconds) : 2.0f;
    Reset();
}

void C_EnemyPoisonSwampSkill::Reset()
{
    m_ball = C_EnemyProjectile{};
    m_ballPoolWidth = 0.0f;
    m_lifetime = 0;
    m_position = {0.0f, 0.0f};
    m_width = 0.0f;
    m_pParticles.Reset();
}

bool C_EnemyPoisonSwampSkill::ThrowBall(const HitBase& owner, const HitBase& target)
{
    if (m_ball.GetAlive()) return false;

    const float direction = target.GetPos().x < owner.GetPos().x ? -1.0f : 1.0f;
    const auto start = owner.GetPos() + Math::Vector2(direction * 36.0f, 20.0f);
    constexpr float Gravity = 0.4f;
    constexpr float UpwardSpeed = 3.0f;
    const float height = std::max(0.0f, start.y - target.GetHitBottom());
    const float flightTime = (UpwardSpeed + std::sqrt(
        UpwardSpeed * UpwardSpeed + 2.0f * Gravity * height)) / Gravity;
    const float horizontalSpeed = std::max(-8.0f, std::min(
        (target.GetPos().x - start.x) / flightTime, 8.0f));

    // 発射時の位置へ狙いを固定し、以後は重力と地形の当たり判定だけで飛ばす。
    if (!m_ball.InitLob(start, {horizontalSpeed, UpwardSpeed}, Gravity)) return false;
    m_ballPoolWidth = std::max(1.0f, target.GetHitRight() - target.GetHitLeft()) * 2.0f;
    return true;
}

void C_EnemyPoisonSwampSkill::Update(C_Map* map, C_PlayerBase* player)
{
    if (m_lifetime > 0) --m_lifetime;
    if (m_ball.GetAlive())
    {
        m_ball.Update(map, nullptr);
        if (m_ball.HasLanded())
            PlacePool({m_ball.GetPos().x, m_ball.GetHitBottom()}, map);
    }
    m_pParticles.Update(IsActive(), m_position, m_width);
    CheckPlayerContact(player);
}

void C_EnemyPoisonSwampSkill::CheckPlayerContact(C_PlayerBase* player)
{
    if (!IsActive() || player == nullptr || !player->GetAFlg()) return;

    // 足が液面に触れたときだけ既存の中毒を更新し、上を飛び越えた場合は適用しない。
    const float feet = player->GetHitBottom();
    if (player->GetHitRight() > m_position.x - m_width * 0.5f
        && player->GetHitLeft() < m_position.x + m_width * 0.5f
        && feet >= m_position.y - 4.0f && feet <= m_position.y + 8.0f
        && player->GetHitTop() > m_position.y)
    {
        player->GetEffect()->SetPoison(m_settings.poisonSeconds);
    }
}

bool C_EnemyPoisonSwampSkill::PlacePool(const Math::Vector2& impact, C_Map* map)
{
    if (map == nullptr) return false;

    const float feet = impact.y;
    const int column = static_cast<int>(std::floor(
        (impact.x - LEFT_EDGE + CHIP_RADIUS) / CHIP_SIZE));
    const int row = static_cast<int>(std::floor(
        (TOP_EDGE + CHIP_RADIUS - feet + 1.0f) / CHIP_SIZE));
    const int columns = static_cast<int>(map->GetWidth());
    const int rows = static_cast<int>(map->GetHeight());
    if (row < 0 || row >= rows || column < 0 || column >= columns) return false;

    const auto supported = [map, row](int col)
    {
        return map->GetCollisionFlg(row, col)
            && (row == 0 || !map->GetCollisionFlg(row - 1, col));
    };
    const float surface = map->GetPosition(row, column).y + CHIP_RADIUS;
    if (!supported(column) || std::abs(surface - feet) > 2.0f) return false;

    // 全幅はプレイヤーの当たり判定幅の2倍。足場の端や壁を越えて広がらない。
    const float halfWidth = m_ballPoolWidth * 0.5f;
    const float desiredLeft = impact.x - halfWidth;
    const float desiredRight = impact.x + halfWidth;
    int leftColumn = column;
    int rightColumn = column;
    while (leftColumn > 0 && map->GetPosition(row, leftColumn).x - CHIP_RADIUS > desiredLeft
        && supported(leftColumn - 1)) --leftColumn;
    while (rightColumn + 1 < columns && map->GetPosition(row, rightColumn).x + CHIP_RADIUS < desiredRight
        && supported(rightColumn + 1)) ++rightColumn;
    const float left = std::max(desiredLeft, map->GetPosition(row, leftColumn).x - CHIP_RADIUS);
    const float right = std::min(desiredRight, map->GetPosition(row, rightColumn).x + CHIP_RADIUS);
    m_position = {(left + right) * 0.5f, surface};
    m_width = right - left;
    m_lifetime = m_settings.durationFrames;
    m_pParticles.Reset();
    return true;
}

void C_EnemyPoisonSwampSkill::Draw(const Math::Vector2& cameraPosition, float zoom) const
{
    if (!std::isfinite(zoom) || zoom <= 0.0f) zoom = 1.0f;
    auto& sprite = SHADER.m_spriteShader;
    
    const auto matrixFor = [&](const Math::Vector2& worldPosition)
    {
        const auto position = (worldPosition - cameraPosition) * zoom;
        return Math::Matrix::CreateScale(zoom, zoom, 1.0f)
            * Math::Matrix::CreateTranslation(position.x, position.y, 0.0f);
    };
    if (IsActive())
    {
        const Math::Rectangle source(66, 267, 2041, 260);
        const Math::Color color(1.0f, 1.0f, 1.0f, std::min(1.0f, m_lifetime / 30.0f));
        sprite.SetMatrix(matrixFor(m_position + Math::Vector2(0.0f, -2.0f)));
        sprite.DrawTex(&PoisonSwampTexture(), 0, 0,
            static_cast<int>(std::lround(m_width)), 24, &source, &color, {0.5f, 0.5f});
    }
    m_pParticles.Draw(cameraPosition, PoisonBubbleTexture(), zoom);
    if (m_ball.GetAlive())
    {
        const Math::Rectangle source(560, 342, 416, 390);
        const Math::Color color(1.0f, 1.0f, 1.0f, 1.0f);
        sprite.SetMatrix(matrixFor(m_ball.GetPos()));
        sprite.DrawTex(&PoisonBubbleTexture(), 0, 0, 22, 22, &source, &color, {0.5f, 0.5f});
    }
    sprite.SetMatrix(Math::Matrix::Identity);
}
