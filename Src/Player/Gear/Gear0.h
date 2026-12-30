#pragma once
#include"GearBase.h"

class C_Gear0 : public C_GearBase
{
public:
	C_Gear0() : C_GearBase("Texture/gearNull.png") {};
	~C_Gear0() {};

	static const int Number = 0;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	void OnceActiveGear()override {};
	void WhileActiveGear()override {};
	void EndActiveGear()override {};

	float OnBossHitGear(C_BossBase* a_pBoss)override { return 0.0f; };
	float OnEnemyHitGear(EnemyBase* a_pEnemy)override { return 0.0f; };

	float OnHurtEnemyGear(EnemyBase* a_pEnemy, float a_damage)override { return a_damage; };
	float OnHurtBossGear(C_BossBase* a_pBoss, float a_damage)override { return a_damage; };

private:

};