#include "Gear19.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"

void C_Gear19::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.atk = m_atkStatus;
	m_status.skillHaste = m_skillHasteStatus;
	m_bPassiveOnly = true;
	m_bWhilePassive = true;
}

void C_Gear19::WhilePassiveGear()
{
	m_bounusStatus.atk = m_pPlayer->GetBaseStatus().atk * 0.2f;
	m_gearCnt = (int)(m_pPlayer->GetBaseStatus().atk * 0.2f);
}
