#include "Gear30.h"
#include"Player/PlayerBase.h"
#include"UI/UIManager.h"

void C_Gear30::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.increasedASP = m_increasedASPBonus;
	m_status.skillHaste = m_skillHasteBonus;
	m_bHavePassiveCD = false;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
}

bool C_Gear30::PassiveTiming()
{
	if(m_pPlayer->GetHP() == m_pPlayer->GetMAXHP())return true;
	else EndPassiveGear();
	return false;
}

void C_Gear30::OncePassiveGear()
{
	C_GearBase::OncePassiveGear();
}

void C_Gear30::WhilePassiveGear()
{
	if (m_bWhilePassive)
	{
		m_bounusStatus.atk = m_pPlayer->GetBaseStatus().atk* m_increasedAtkRatio;
		m_bounusStatus.skillDamageIncreaseP = m_pPlayer->GetBaseStatus().skillDamageIncreaseP * m_increasedSkillDamageRatio;

	}
}

void C_Gear30::EndPassiveGear()
{
	m_bounusStatus.atk = 0;
	m_bounusStatus.skillDamageIncreaseP = 0;
	C_GearBase::EndPassiveGear();
}