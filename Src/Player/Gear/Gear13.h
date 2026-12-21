#pragma once
#include "GearBase.h"
#include "Skill/Barrier.h"

class C_Gear13 : public C_GearBase
{
public:
	C_Gear13() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear13.png") {};
	~C_Gear13() {};

	static constexpr int Number = 13;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager) override;
	void ResetStage()override;
	void Draw()override;
	void OnceActiveGear() override;
	void WhilePassiveGear()override;

	bool TryBlockIncomingHit()override;

private:
	C_Barrier m_barrier;
	float m_radius = 0;
	float m_damage = 0;
	float m_tick = 60;
	int m_resetTimer = 0;
	int m_decreaseTimer = 0;
};