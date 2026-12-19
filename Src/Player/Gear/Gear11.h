#pragma once
#include "GearBase.h"

class C_Gear11 : public C_GearBase
{
public:
	C_Gear11() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear11.png") {};
	~C_Gear11() {};
	static constexpr int Number = 11;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager) override;
	void WhilePassiveGear() override;
public:
	
};