#pragma once
#include "GearBase.h"

class C_Gear8 :public C_GearBase
{
public:
	C_Gear8() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear8.png") {};
	~C_Gear8() {};

	static const int Number = 8;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	//bool PassiveTiming()override;
	//void OncePassiveGear()override;
	//void WhilePassiveGear()override;
	//void EndPassiveGear()override;
public:
	const float m_hpRegeneStatus = 0.5f;
	const float m_heal = 3;
	const float m_defBonus = 20;
};