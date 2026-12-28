#include "Gear20.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"

void C_Gear20::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.skillDamageIncreaseP = m_skillDamageIncreaseP_Status;
	m_status.skillHaste = m_skillHaste_Status;
	m_status.msUP = m_msUP_Status;
	m_passiveTimerMax = 60 * 0.3;
	m_bJumpOnce = false;
	m_bHavePassiveCD = true;
	m_bPassiveOnly = true;
}

void C_Gear20::WhilePassiveGear()
{
	float m_gravity = GRAVITY * 0.2f;
	if (m_bWhilePassive)m_gravity = GRAVITY * 0.9f;
	m_pPlayer->SetMoveY(m_pPlayer->GetMove().y + m_gravity);
	if (!m_pPlayer->GetJumpFlg() || m_pPlayer->GetMove().y >= 0)
	{
		m_passiveCD = 0;
		m_bWhilePassive = false;
		m_passiveTimer = 0;
		m_bJumpOnce = false;
	}
	C_GearBase::WhilePassiveGear();
}

bool C_Gear20::PassiveTiming()
{
	if (m_pPlayer->GetJumpingFlg() && m_pPlayer->GetMove().y < 0 && !m_bWhilePassive && m_passiveCD <= 0 && !m_bJumpOnce) return  true;
	return false;
}

void C_Gear20::OncePassiveGear()
{
	m_bJumpOnce = true;
	C_GearBase::OncePassiveGear();
}

