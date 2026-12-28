#pragma once
#include "GearBase.h"

class C_Gear22 : public C_GearBase
{
public:
	C_Gear22() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear22.png") {};
	~C_Gear22() {};
	static const int Number = 22;
	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	virtual void WhilePassiveGear()override;
	virtual bool PassiveTiming()override;
private:
	static constexpr float m_atkStatus = 10;
	static constexpr float m_skillHasteStatus = 25;
	bool m_bJumpOnce = false;
};