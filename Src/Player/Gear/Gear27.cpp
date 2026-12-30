#include "Gear27.h"
#include "Player/PlayerBase.h"
#include "Enemy/EnemyBase.h"
#include "Boss/BossBase.h"
#include "UI/UIManager.h"

void C_Gear27::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.def = m_defStatus;
	m_status.skillHaste = m_skillHasteStatus;
	m_status.skillDamageIncreaseP = m_skillDamageIncreasePStatus;
	m_passiveCDMax = 60 * 10;
	m_passiveTimerMax = 60 * 5;
	m_bHavePassiveCD = true;
	m_bWaitPassiveTimer = true;
	m_bPassiveOnly = true;
}

float C_Gear27::OnHurtEnemyGear(EnemyBase* a_pEnemy, float a_damage)
{
	float damage = a_damage;
	if(!m_bWhilePassive && m_passiveCD <= 0)OncePassiveGear();
	a_pEnemy->TakeDamage(5, m_pPlayer->GetPos().x, false, true);
	if (m_bWhilePassive)damage -= std::min(damage * m_reductionRatio, m_maxReduction);
	return damage;
}

float C_Gear27::OnHurtBossGear(C_BossBase* a_pBoss, float a_damage)
{
	float damage = a_damage;
	if (!m_bWhilePassive && m_passiveCD <= 0)OncePassiveGear();
	a_pBoss->TakeDamage(5, false, true);
	if (m_bWhilePassive)damage -= std::min(damage * m_reductionRatio, m_maxReduction);
	return damage;
}
