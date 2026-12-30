#pragma once
#include"GearBase.h"

//プレイヤーのHPが最大の間、攻撃及びスキルのダメージが50%上昇する

class C_Gear30 : public C_GearBase
{
public:
	C_Gear30() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear30.png") {};
	~C_Gear30() {};

	static const int Number = 30;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	bool PassiveTiming()override;
	void OncePassiveGear()override;
	void WhilePassiveGear()override;
	void EndPassiveGear()override;
private:
	float m_increasedASPBonus = 15.0f;
	float m_skillHasteBonus = 25.0f;

	float m_increasedAtkRatio = 1.2;
	float m_increasedSkillDamageRatio = 1.1;

};