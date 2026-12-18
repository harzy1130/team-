#pragma once
#include "GearBase.h"
#include "Player/PlayerClone.h"

class C_Gear9 : public C_GearBase
{
public:
    static constexpr int Number = 9;
    static constexpr const char* IconPath = "Src/Player/Gear/ArmoryTexture/gear9.png";

    C_Gear9() : C_GearBase(IconPath) {}
    void Init(C_PlayerBase* player, C_UIManager* ui) override;
    void OpeningActiveGear() override;
    void WhileActiveGear() override;
    void EndActiveGear() override;
    void OnAttackGear(C_PlayerBase* player, C_Sword& sword) override;
    void Draw() override;

private:
    void OnceActiveGear() override;
    const HitBase* GetCloneCaster() const override;
    C_PlayerClone m_clone;
    KdTexture m_flightTexture;
    int m_pulseFrames = 0;
    bool m_ready = false;
};
