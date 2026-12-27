#include "PlayerAttack.h"
#include "hit/Hit.h"
#include "Enemy/EnemyBase.h"
#include "Boss/BossBase.h"

void C_PlayerAttack::Init(C_PlayerBase* a_pPlayer, C_Hit* a_pHit, C_Camera* a_pCamera, C_UIManager* a_pUIManager, string a_hitBoxPath, Math::Vector2 a_offset)
{
	m_hitBoxPath = a_hitBoxPath;
	if (!LoadHitBox(m_hitBoxPath));
	m_pPlayer = a_pPlayer;
	m_pHit = a_pHit;
	m_pUIManager = a_pUIManager;
	m_pCamera = a_pCamera;
	m_offset = a_offset;
}

void C_PlayerAttack::HitCheck(float a_damage, bool a_isGearDamage)
{
	m_offset.x = fabsf(m_offset.x) * m_pPlayer->GetDirection();
	m_scale = {1, 1.0f * m_pPlayer->GetDirection()};
	m_damage = a_damage;
	m_bIsGearAttack = a_isGearDamage;
	m_pos = m_pPlayer->GetPos() + m_offset;
	m_pHit->BossHitCheck(this);
	m_pHit->EnemyHitCheck(this);
}

void C_PlayerAttack::IfHitEnemy(EnemyBase* a_pEnemy)
{
	a_pEnemy->TakeDamage( m_damage, m_pPlayer->GetPos().x, m_pPlayer->isCritical(), m_bIsGearAttack);
	//if (m_bIsGearAttack)m_pUIManager->CreateGearDamageUI(m_damage, (m_pos + a_pEnemy->GetPos()) * 0.5f, m_pos.x > a_pEnemy->GetPos().x, false);
	//else m_pUIManager->CreateDamageUI(m_damage, (m_pos + a_pEnemy->GetPos()) * 0.5f, m_pos.x > a_pEnemy->GetPos().x, m_pPlayer->isCritical());
}

void C_PlayerAttack::IfHitBoss(C_BossBase* a_pBoss)
{
	a_pBoss->TakeDamage(m_damage, false, m_bIsGearAttack);
	//if(m_bIsGearAttack)m_pUIManager->CreateGearDamageUI(m_damage, (m_pos + a_pBoss->GetPos()) * 0.5f, m_pos.x > a_pBoss->GetPos().x, false);
	//else m_pUIManager->CreateDamageUI(m_damage, (m_pos + a_pBoss->GetPos()) * 0.5f, m_pos.x > a_pBoss->GetPos().x, m_pPlayer->isCritical());
}
