#pragma once
#include "Boss/BossBase.h"
#include "UI/BossUI.h"

class C_BossManager;

// ‘oq‚Í‚»‚ê‚¼‚ê“Æ—§‚µ‚½ HP ‚Æ“–‚½‚è”»’è‚ğ‚ÂB
class C_Boss9 final : public C_BossBase
{
public:
    enum class Role { Knight, Mage };
    explicit C_Boss9(Role role = Role::Knight) : m_role(role) {}
    static constexpr int Number = 9;
    void Init(C_Hit* hit, C_Camera* camera, C_PlayerBase* player, C_UIManager* ui) override;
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
    void OnDeath() override;
    const Role m_role;
    C_Boss9* m_partner = nullptr; // Š—LÒ‚Í BossManager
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
};

