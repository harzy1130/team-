#pragma once
#include"hit/HitBase.h"
#include "hit/hit.h"

class C_BossNormalAttack : public HitBase
{
public:

	void Init(C_Hit* a_pHit, C_BossBase* a_pParent, float a_dmg, float a_radius, Math::Vector2 a_offset);
	bool Update(bool a_bUseAttackRatio = false, int a_InvincibleTime = 0, Math::Vector2 a_knockBackVec = { 0,0 }, float a_knockBackPower = 0);
	void Draw();

	void IfHitPlayer(C_PlayerBase* a_pPlayer) override;

private:
	float m_radius = 0;
	C_BossBase* m_pParent = nullptr;
	Math::Matrix m_mat;
	Math::Vector2 m_offset = { 0,0 };
	float m_dmg = 0;
	bool m_bUseAttackRatio = false;
	int  m_invincibleTime = 0;
	Math::Vector2 m_knockBackVec = { 0,0 };
	float m_knockBackPower = 0;
	
};