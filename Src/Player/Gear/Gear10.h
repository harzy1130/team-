#pragma once
#include "GearBase.h"
#include "Skill/SunFireAura.h"

class C_Gear10 : public C_GearBase
{
public:
	C_Gear10() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear10.png") {};
	~C_Gear10() {};

	static constexpr int Number = 10;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager) override;
	void ResetStage()override;
	void DrawBackLayer() override {m_sunFireAura.Draw();}
	void WhilePassiveGear() override;

private:
	C_SunFireAura m_sunFireAura;
	float m_radius = 0;
	float m_damage = 0;
	float m_tick = 60;
	int m_resetTimer = 0;
	int m_decreaseTimer = 0;
	static constexpr int m_defaultDecreaseTime = 2;
	const float m_baseTick = 60;
	const float m_bounusHp = 70;
	const float m_bounusDef = 20;
	const float m_bounusHpRegene = 0.3f;
	const float m_baseDamage = 1;
	const float m_baseRadius = 100;
};