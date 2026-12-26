#pragma once
#include "GearBase.h"

class C_Gear19 : public C_GearBase
{
public:
	C_Gear19() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear19.png") {};
	~C_Gear19() {};
	static const int Number = 19;
	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	virtual void WhilePassiveGear()override;
private:
	static constexpr float m_atkStatus = 10;
	static constexpr float m_skillHasteStatus = 25;
};