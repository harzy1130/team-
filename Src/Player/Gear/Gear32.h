#pragma once
#include "GearBase.h"

class C_Gear32 : public C_GearBase
{
public:

	C_Gear32() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear32.png") {};
	~C_Gear32() {};

	static const int Number = 32;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	void OnSkillDamageGear(HitBase* hit, float a_damage)override;
	
	bool PassiveTiming()override;
	void WhilePassiveGear()override;
	
	void ResetStage()override{ m_gearCnt = 0; }
private:


};