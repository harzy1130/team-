#pragma once
#include "GearBase.h"

class C_Gear20 : public C_GearBase
{
public:
	C_Gear20() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear20.png") {};
	~C_Gear20() {};
	static const int Number = 20;
	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	virtual void WhilePassiveGear()override;
	virtual bool PassiveTiming()override;
	virtual void OncePassiveGear()override;

private:
	bool m_bJumpOnce = false;
	static constexpr float m_skillDamageIncreaseP_Status = 10.0f;
	static constexpr float m_skillHaste_Status = 25;
	static constexpr float m_msUP_Status = 10;

};