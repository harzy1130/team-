#include "PlayerClone.h"
#include "Player/PlayerBase.h"
#include "Map/Map.h"
#include <cmath>

namespace
{
    constexpr float FlightSpeed = 16.0f;
    constexpr float MaxHorizontal = CHIP_SIZE * 8.0f;
    // 1マスの隙間は通さず、足元には斜め下に飛ばせる余裕を残す。
    constexpr long FlightHalfHeight = CHIP_RADIUS + 1;
}

void C_PlayerClone::Launch(C_PlayerBase& player, const Math::Vector2& target)
{
    m_pCamera = player.GetCameraClass();
    m_pHit = player.GetHitClass();
    m_map = m_pHit->GetMapClass();
    m_mapRevision = m_map->GetRevision();
    m_pos = player.GetPos();
    m_body = player.GetRect();
    m_rect = m_body;
    m_rect.top = FlightHalfHeight;
    m_rect.bottom = -FlightHalfHeight;
    m_move = { 0, 0 };
    ResetHitRect();
    m_fallVelocity = 0;
    m_idleTick = 0;
    m_state = State::Flying;

    // 水平距離だけを制限し、真上・真下の場合も目標の高さまで飛ばす。
    const auto delta = target - m_pos;
    const float dx = std::fabs(delta.x);
    m_target = dx > MaxHorizontal ? m_pos + delta * (MaxHorizontal / dx) : target;
    m_direction = dx < 0.01f ? player.GetDirection() : (delta.x > 0 ? 1 : -1);
}

bool C_PlayerClone::IsPresent() const
{
    return m_state != State::Inactive && m_map && m_mapRevision == m_map->GetRevision();
}

void C_PlayerClone::Clear()
{
    m_state = State::Inactive;
    m_map = nullptr;
}

bool C_PlayerClone::MoveAxis(float x, float y)
{
    SetMove(x, y);
    m_pHit->MapHitCheck(this);
    ApplyMove();
    return (x > 0 && m_bHitRect.right) || (x < 0 && m_bHitRect.left)
        || (y > 0 && m_bHitRect.top) || (y < 0 && m_bHitRect.bottom);
}

void C_PlayerClone::Fly()
{
    const auto delta = m_target - m_pos;
    const float distance = delta.Length();
    const bool arrived = distance <= FlightSpeed;
    const auto step = arrived ? delta : delta * (FlightSpeed / distance);

    // 斜めに角を抜けないよう、短い区間ごとに軸を分けて判定する。
    const int steps = std::max(1, static_cast<int>(std::ceil(std::min(distance, FlightSpeed) / 4.0f)));
    const auto start = m_pos;
    for (int i = 1; i <= steps; ++i)
    {
        const auto next = start + step * (static_cast<float>(i) / steps);
        if ((next.x != m_pos.x && MoveAxis(next.x - m_pos.x, 0)) ||
            (next.y != m_pos.y && MoveAxis(0, next.y - m_pos.y)))
        {
            Materialize();
            return;
        }
    }
    if (arrived) Materialize();
}

void C_PlayerClone::Materialize()
{
    // 小さい飛行判定を上下に動かし、床や天井を突き抜けずに本体の高さに戻す。
    const float center = m_pos.y;
    const float extraBelow = static_cast<float>(m_rect.bottom - m_body.bottom);
    const float extraAbove = static_cast<float>(m_body.top - m_rect.top);
    const bool grounded = MoveAxis(0, -extraBelow);
    if (grounded)
        m_pos.y += extraBelow;
    else
    {
        m_pos.y = center;
        MoveAxis(0, extraAbove);
        m_pos.y -= extraAbove;
    }
    m_rect = m_body;
    m_state = grounded ? State::Idle : State::Falling;
}

void C_PlayerClone::Update(float mouseWorldX)
{
    if (!IsPresent()) return;
    if (m_state == State::Flying)
        Fly();
    else
    {
        if (std::fabs(mouseWorldX - m_pos.x) >= 1.0f)
            m_direction = mouseWorldX > m_pos.x ? 1 : -1;
        if (m_state == State::Falling)
        {
            m_fallVelocity = std::max(m_fallVelocity - GRAVITY, -32.0f);
            if (MoveAxis(0, m_fallVelocity)) m_state = State::Idle;
        }
        else
            m_idleTick = (m_idleTick + 1) % 15;
    }

    const float bottom = TOP_EDGE - (m_map->GetHeight() - 1) * CHIP_SIZE - CHIP_RADIUS;
    if (GetHitTop() < bottom) Clear();
}

void C_PlayerClone::Draw(KdTexture& flight, KdTexture& playerTexture)
{
    if (!IsPresent()) return;
    auto& sprite = SHADER.m_spriteShader;
    if (m_state == State::Flying)
    {
        m_scale = { static_cast<float>(m_direction), 1.0f };
        sprite.SetMatrix(CalcDrawMatrix());
        sprite.DrawTex(&flight, Math::Rectangle(0, 0, 90, 80), 0.85f);
        return;
    }

    // 主人公と同じ待機モーション。足元は固定し、色は変えずに半透明にする。
    m_scale = { m_direction * 0.2f, 0.2f };
    sprite.SetMatrix(CalcDrawMatrix());
    const Math::Rectangle frame(600 * (m_idleTick / 5), 600 * E_MoveMode::stand, 600, 600);
    sprite.DrawTex(&playerTexture, frame, 0.55f);
}
