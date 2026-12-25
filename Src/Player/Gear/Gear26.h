#pragma once
#include"GearBase.h"

//‚­‚ç‚Á‚½ƒ_ƒ[ƒW‚Ì50“•ª‰ñ•œ

class C_Gear26 :public C_GearBase
{
public:
	C_Gear26() :C_GearBase("Src/Player/Gear/ArmoryTexture/gear26.png") {};
	~C_Gear26() {};

	static const int Number = 26;

	void Init(C_PlayerBase* a_pPlayer,C_UIManager*a_pUIManager)override;
	
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;
private:
	const float m_maxHpBonus = 50;
	const float m_defBonus= 10;

	const float m_healRatio = 0.50f;
	float m_hurtDamage = 0;
};