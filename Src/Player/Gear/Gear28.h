#pragma once 
#include "GearBase.h"
#include "Player/PlayerAttack.h"

// ギア28　
// 受けたダメージが100を超えると爆発して周囲にダメージを与える。パッシブギア

class C_Gear28 : public C_GearBase
{
public:
	C_Gear28() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear28.png") {};
	~C_Gear28() {};
	static  constexpr int Number = 28;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Draw()override;

	bool PassiveTiming()override { return false; }
	void OncePassiveGear()override;
	void WhilePassiveGear()override;
	void EndPassiveGear()override;

private:
	static constexpr float m_defStatus = 20;
	static constexpr float m_atkStats = 5;
	static constexpr float m_skillDamageIncreasePStatus = 15;
	float m_hurtDamage = 0;
	float m_hurtCnt = 0;
	C_PlayerAttack m_playerAttack;
};