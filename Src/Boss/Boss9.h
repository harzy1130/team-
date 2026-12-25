#pragma once
#include "Boss/BossBase.h"
#include "UI/BossUI.h"
#include "Particle/EnemyDustParticles.h"

class C_BossManager;

// ëoéqÇÕÇªÇÍÇºÇÍì∆óßÇµÇΩ HP Ç∆ìñÇΩÇËîªíËÇéùÇ¬ÅB
class C_Boss9 final : public C_BossBase
{
public:
    enum class Role { Knight, Mage };
    explicit C_Boss9(Role role = Role::Knight) : m_role(role) {}
    static constexpr int Number = 9;
    void Init(C_Hit* hit, C_Camera* camera, C_PlayerBase* player, C_UIManager* ui, Math::Vector2 a_spawnPos) override;
    void Release() override;
    void Update() override;
    void Move() override;
    void Draw() override;
    Role GetRole() const { return m_role; }
    C_Boss9* GetPartner() const { return m_partner; }
    static C_Boss9* FindGaugeOwner(C_BossManager& manager);
    void UpdateTwinGauges();
    void DrawTwinGauges(C_BossUI& ui) const;
    void SetPartner(C_Boss9* partner) { m_partner = partner; }

private:
    bool HasPlayer() const { return m_pPlayer && m_pPlayer->GetAFlg(); }
    bool PartnerAlive() const { return m_partner && m_partner->m_bAlive; }
    bool BothGrounded() const { return m_bHitRect.bottom && m_partner && m_partner->m_bHitRect.bottom; }
    C_Map* GetMap() const { return m_pHit ? m_pHit->GetMapClass() : nullptr; }
    float Zoom() const { return m_pCamera ? m_pCamera->GetZoomSize() : 1.0f; }
    Math::Vector2 CameraPos() const { return m_pCamera ? m_pCamera->GetPos() : Math::Vector2(0, 0); }
    void FaceX(float x);
    bool ComboTestPressed();
    bool CanStartCombo(const Math::Vector2& player) const;
    void UpdateCombo();
    void CancelCombo();
    int ComboFrame() const;
    void DrawCombo(int frame);
    int m_comboFrame = -1;
    int m_comboCooldown = 0;
    bool m_comboTestKeyDown = false;
    Math::Vector2 m_comboPoint{};
    C_EnemyDustParticles m_impactDust;
    bool CanSwap();
    void UpdateSwap();
    int SwapTimer() const;
    void DrawSwap(int timer);
    int m_swapTimer = 0;
    int m_swapCooldown = 0;
    void UpdateAttack();
    void UpdateBolt();
    void DrawBolt();
    int AttackPose(int combo) const;
    KdTexture m_swapCircle;
    KdTexture m_breakHint;
    KdTexture m_comboChain;
    KdTexture m_comboStar;
    KdTexture m_boltTexture;
    KdTexture m_attackTexture;
    int m_attackFrame = -1;
    int m_cooldown = 0;
    int m_boltLife = 0;
    int m_boltBurst = 0;
    Math::Vector2 m_target{}, m_boltPos{}, m_boltVelocity{};
    void OnDeath() override;
    const Role m_role;
    C_Boss9* m_partner = nullptr; // èäóLé“ÇÕ BossManager
    struct Gauge
    {
        int hp = 0;
        int maxHp = 0;
        float m_hpBuf = 0.0f;
        float bufHpRatio = 0.0f;
        void Update(C_BossBase& boss, bool reset);
    };
    void DrawGauge(C_BossUI& ui, const Gauge& gauge, float center, bool mirror, const Math::Color& color) const;
    Gauge m_gauge;
    float m_gaugeY = 280.0f;
    KdTexture m_walkTexture;
    KdTexture m_gaugeIcons;
    bool m_walking = false;

    float m_knightHandle;
    float m_mageHandle;
};

