#include "Gear11.h"
#include "Player/PlayerBase.h"

void C_Gear11::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.atk = m_atkStatus;
	m_passiveCDMax = 30;
	m_passiveTimerMax = m_resetTimerMax;
	m_bHavePassiveCD = true;
	m_bWaitPassiveTimer = false;
	m_bUseGearCnt = true;
	m_bPassiveOnly = true;
}

void C_Gear11::WhilePassiveGear()
{
	m_bWhilePassive = true;
	m_passiveTimer--;
	if(m_passiveTimer <= 0)	m_passiveTimer = 0;
	m_resetTimer--;
	if(m_resetTimer <= 0)
	{
		m_resetTimer = 0;
		m_decreaseTimer--;
		if(m_decreaseTimer <= 0 && m_gearCnt > 0)
		{
			m_decreaseTimer = m_decreaseTimerMax;
			m_passiveTimerMax = m_decreaseTimerMax;
			m_passiveTimer = m_passiveTimerMax;
			m_gearCnt--;
			m_gearCnt = std::max(m_gearCnt, 0);
		}
	}
	S_Status playerBaseStatus = m_pPlayer->GetBaseStatus();
	float percent = m_gearCnt >= m_maxGearCnt ? 0.02 : 0.01;
	float conqueror = playerBaseStatus.atk * percent;
	m_bounusStatus.atk = conqueror * m_gearCnt;
	if (m_gearCnt >= m_maxGearCnt)m_bounusStatus.lifStl = 10.0f;
	else m_bounusStatus.lifStl = 0.0f;
	return;
}

float C_Gear11::OnBossHitGear(C_BossBase* a_pBoss)
{
	if (m_passiveCD > 0)return 0.0f;
	m_gearCnt++;
	m_gearCnt = std::min((float)m_gearCnt, m_maxGearCnt);
	m_passiveCD = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	m_resetTimer = m_resetTimerMax;
	m_passiveTimerMax = m_resetTimerMax;
	m_passiveTimer = m_passiveTimerMax;
	m_decreaseTimer = 0;
	return 0.0f;
}

float C_Gear11::OnEnemyHitGear(EnemyBase* a_pEnemy)
{
	if (m_passiveCD > 0)return 0.0f;
	m_gearCnt++;
	m_gearCnt = std::min((float)m_gearCnt, m_maxGearCnt);
	m_passiveCD = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	m_resetTimer = m_resetTimerMax;
	m_passiveTimerMax = m_resetTimerMax;
	m_passiveTimer = m_passiveTimerMax;
	m_decreaseTimer = 0;
	return 0.0f;
}
