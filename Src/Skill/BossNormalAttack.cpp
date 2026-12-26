#include "BossNormalAttack.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"	

void C_BossNormalAttack::Init(C_Hit* a_pHit, C_BossBase* a_pParent, float a_dmg, float a_radius, Math::Vector2 a_offset)
{
	m_pHit = a_pHit;
	m_pParent = a_pParent;
	m_dmg = a_dmg;
	m_radius = a_radius;
	m_offset = a_offset;
	NewCircleObjects({0,0}, m_radius);
	m_hitRange = m_radius;
}

bool C_BossNormalAttack::Update(bool a_bUseAttackRatio, int a_InvincibleTime, Math::Vector2 a_knockBackVec, float a_knockBackPower)
{
	m_bUseAttackRatio = a_bUseAttackRatio;
	m_invincibleTime = a_InvincibleTime;
	m_knockBackVec = a_knockBackVec;
	m_knockBackPower = a_knockBackPower;
	m_pos = m_pParent->GetPos() + m_offset * Math::Vector2{(float)m_pParent->GetLR(), 1.0f};
	m_mat = CalcDrawMatrix();
	
	return m_pHit->PlayerHitCheck(this);
}

void C_BossNormalAttack::Draw()
{
	DrawHitBox();
}

void C_BossNormalAttack::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	if (a_pPlayer == nullptr)return;
	if (!a_pPlayer->GetAFlg())return;
	if (m_pParent == nullptr)return;
	if (!m_pParent->GetAlive())return;
	//ダメージ計算
	float dmg;
	if (m_bUseAttackRatio)dmg = m_pParent->GetAtk();
	else dmg = m_dmg;
	a_pPlayer->TakeDamage(dmg, m_pParent, m_invincibleTime, m_knockBackVec, m_knockBackPower);
}


