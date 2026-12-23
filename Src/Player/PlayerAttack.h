#pragma once
#include "hit/HitBase.h"

class C_Hit;
class C_PlayerBase;
class C_UIManager;
class C_PlayerAttack : public HitBase
{
public:
	C_PlayerAttack() {};
	~C_PlayerAttack() {};

	void Init(C_PlayerBase* a_pPlayer, C_Hit* a_pHit, C_Camera* a_pCamera, C_UIManager* a_pUIManager, string a_hitBoxPath, Math::Vector2 a_offset);
	void HitCheck(float a_damage, bool a_isGearDamage = true);
	void IfHitEnemy(EnemyBase* a_pEnemy) override;
	void IfHitBoss(C_BossBase* a_pBoss) override;

private:
	string m_hitBoxPath;
	Math::Vector2 m_offset;
	C_PlayerBase* m_pPlayer;
	C_UIManager* m_pUIManager;
	float m_damage;
	bool m_bIsGearAttack;
};