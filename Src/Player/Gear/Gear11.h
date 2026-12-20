#pragma once
#include "GearBase.h"

class C_Gear11 : public C_GearBase
{
public:
	C_Gear11() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear11.png") {};
	~C_Gear11() {};
	static constexpr int Number = 11;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager) override;
	bool  PassiveTiming() override {return false;}
	void WhilePassiveGear() override;
	float OnBossHitGear(C_BossBase* a_pBoss) override;
	float OnEnemyHitGear(EnemyBase* a_pEnemy) override;

public:
	int m_resetTimer;
	int m_decreaseTimer;
	const float m_maxGearCnt = 15;
	const float m_atkStatus = 50;
	static const int m_resetTimerMax = 60 * 3;
	static const int m_decreaseTimerMax = 30;
};