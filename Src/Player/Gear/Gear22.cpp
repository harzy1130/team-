#include "Gear22.h"
#include "Player/PlayerBase.h"
#include "Application/KeyInput.h"

void C_Gear22::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.atk = m_atkStatus;
	m_status.skillHaste = m_skillHasteStatus;
	m_bHavePassiveCD = false;
	m_bJumpOnce = false;
	m_bWhilePassive = false;
	m_bPassiveOnly = true;
}

void C_Gear22::WhilePassiveGear()
{
	if (KEY.GetKeyPressOnce(VK_SPACE) && m_bWhilePassive)
	{
		m_bWhilePassive = false;
		m_pPlayer->SetMove(m_pPlayer->GetMove().x,15);
	}
	if (m_pPlayer->GetHitRect().bottom)
	{
		m_bWhilePassive = false;
		m_bJumpOnce = false;
	}
}

bool C_Gear22::PassiveTiming()
{
	if (!m_pPlayer->GetBeforeHitRect().bottom && !m_bJumpOnce && !m_bWhilePassive)
	{
		m_bJumpOnce = true;
		m_bWhilePassive = true;
		return true;
	}
	return false;
}
