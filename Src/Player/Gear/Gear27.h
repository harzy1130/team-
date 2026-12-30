#pragma once
#include "GearBase.h"

// ギア27: 受けるダメージを減少させるとげの鎧
// 殴られると５ダメージを与える。
// 殴られると次の５秒間受けるダメージを減少させる。
// 受けるダメージの６０％を軽減（最大１０）。パッシブスキルのみ。

class C_Gear27 : public C_GearBase
{
public:
	C_Gear27() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear27.png") {};
	~C_Gear27() {};
	static  constexpr int Number = 27;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	bool PassiveTiming()override { return false; };
	float OnHurtEnemyGear(EnemyBase* a_pEnemy, float a_damage)override;
	float OnHurtBossGear(C_BossBase* a_pBoss, float a_damage)override;

private:
	static constexpr float m_defStatus = 20;
	static constexpr float m_skillHasteStatus = 10;
	static constexpr float m_skillDamageIncreasePStatus = 10;

	static constexpr float m_reductionRatio = 0.6f;
	static constexpr float m_maxReduction = 10.0f;
};