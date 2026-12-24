#include "Gear9.h"
#include "Player/PlayerBase.h"
#include "Map/Map.h"

#include "Enemy/EnemyBase.h"
#include "Player/Sword.h"
#include "UI/UIManager.h"

namespace
{
    constexpr int PulseFrames = 12;
    constexpr float PulseRadius = static_cast<float>(CHIP_SIZE);

    // 判定は発生した瞬間だけ。表示中の再ヒットを防ぐ。
    class ClonePulse final : public HitBase
    {
    public:
        ClonePulse(Math::Vector2 center, C_PlayerBase& player, C_Sword& sword)
            : m_sword(sword), m_damage(static_cast<int>(player.GetATK())), m_ui(player.GetUIManagerClass())
        {
            m_pos = center;
            m_hitRange = PulseRadius;
            NewCircleObjects({ 0, 0 }, PulseRadius);
        }

        void IfHitEnemy(EnemyBase* enemy) override
        {
            if (enemy->TakeDamage(m_damage, m_pos.x, false, true) > 0) ShowDamage(enemy->GetPos());
        }

        void IfHitBoss(C_BossBase* boss) override
        {
            m_sword.AddGearBossHit(boss, m_damage, m_pos);
        }

    private:
        void ShowDamage(Math::Vector2 pos)
        {
            if (m_ui) m_ui->CreateGearDamageUI(static_cast<float>(m_damage), (pos + m_pos) * 0.5f, pos.x > m_pos.x, false);
        }

        C_Sword& m_sword;
        const int m_damage;
        C_UIManager* m_ui;
    };
}

void C_Gear9::OnAttackGear(C_PlayerBase* player, C_Sword& sword)
{
    const auto* clone = GetCloneCaster();
    if (!clone || !player || !player->GetAFlg() || !player->GetHitClass()) return;

    ClonePulse pulse(clone->GetPos(), *player, sword);
    player->GetHitClass()->BossHitCheck(&pulse);
    player->GetHitClass()->EnemyHitCheck(&pulse);
    m_pulseFrames = PulseFrames;
}

void C_Gear9::Init(C_PlayerBase* player, C_UIManager* ui)
{
    C_GearBase::Init(player, ui);
    m_gearNumber = Number;
    m_activeCDMax = 60 * 20;
    m_activeTimerMax = 60 * 10;
    m_bWaitActiveTimer = true;
    m_bHavePassiveCD = false;
    m_clone.Clear();
    m_pulseFrames = 0;
    m_ready = m_flightTexture.Load("Src/Player/Gear/ArmoryTexture/GeminiFlight.png");
}

const HitBase* C_Gear9::GetCloneCaster() const
{
    return m_bWhileActive && m_clone.CanCast() ? &m_clone : nullptr;
}

void C_Gear9::OpeningActiveGear()
{
    if (!m_ready || m_bWhileActive || m_activeCD > 0 || !m_pPlayer || !m_pPlayer->GetAFlg()) return;
    auto* hit = m_pPlayer->GetHitClass();
    auto* camera = m_pPlayer->GetCameraClass();
    if (!hit || !hit->GetMapClass() || hit->GetMapClass()->GetHeight() == 0 ||
        !camera || !m_pPlayer->GetCursorClass() || !m_pPlayer->GetPlayerTexture()) return;

    C_GearBase::OpeningActiveGear();
}

void C_Gear9::OnceActiveGear()
{
    // 召喚自体は複製しない。
    m_clone.Launch(*m_pPlayer, MouseWorldPosition());
}

void C_Gear9::WhileActiveGear()
{
    if (!m_bWhileActive) return;
    if (m_pulseFrames > 0) --m_pulseFrames;
    if (!m_clone.IsPresent() || !m_pPlayer->GetAFlg() || m_activeTimer <= 0)
    {
        EndActiveGear();
        return;
    }
    m_clone.Update(MouseWorldPosition().x);
    --m_activeTimer;
    if (!m_clone.IsPresent() || m_activeTimer <= 0) EndActiveGear();
}

void C_Gear9::EndActiveGear()
{
    m_clone.Clear();
    m_pulseFrames = 0;
    m_activeTimer = 0;
    C_GearBase::EndActiveGear();
}

void C_Gear9::Draw()
{
    if (m_bWhileActive && m_pPlayer->GetPlayerTexture())
        m_clone.Draw(m_flightTexture, *m_pPlayer->GetPlayerTexture());

    if (m_pulseFrames <= 0 || !GetCloneCaster()) return;
    auto* camera = m_pPlayer->GetCameraClass();
    if (!camera) return;
    const float zoom = camera->GetZoomSize();
    const auto center = (m_clone.GetPos() - camera->GetPos()) * zoom;
    const float alpha = static_cast<float>(m_pulseFrames) / PulseFrames;
    const Math::Color fill(0.40f, 0.75f, 1.0f, 0.24f * alpha);
    const Math::Color edge(0.80f, 0.95f, 1.0f, 0.95f * alpha);
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    const int x = static_cast<int>(center.x);
    const int y = static_cast<int>(center.y);
    const int radius = static_cast<int>(PulseRadius * zoom);
    sprite.DrawCircle(x, y, radius, &fill, true);
    sprite.DrawCircle(x, y, radius, &edge, false);
    sprite.DrawCircle(x, y, static_cast<int>(radius * (1.0f - 0.65f * alpha)), &edge, false);
}
