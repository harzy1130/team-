#include "Gear32.h"

void C_Gear32::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 32;
	m_bHavePassiveCD = false;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
	m_bUseGearCnt = true;
	//装備のステータスを設定
	m_status.skillDamageIncreaseP = 10;
}

void C_Gear32::OnSkillDamageGear(HitBase* hit, float a_damage)
{
	m_gearCnt++;
}

bool C_Gear32::PassiveTiming()
{
	return false;
}


void C_Gear32::WhilePassiveGear()
{
	m_bWhilePassive = true;
	m_bounusStatus.skillDamageIncreaseP = m_gearCnt;
}
