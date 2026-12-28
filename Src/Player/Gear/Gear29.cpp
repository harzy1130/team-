#include "Gear29.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"

void C_Gear29::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);

	m_gearNumber = 29;
	m_passiveCDMax = 60 * 15;
	m_passiveTimerMax = 60 * 10;
	m_bHavePassiveCD = true;
	m_bWaitPassiveTimer = true;
	m_bPassiveOnly = true;

	m_status.maxHp = m_maxHpBonus;
	m_status.hpRegene = m_hpRegeneBonus;
}

bool C_Gear29::PassiveTiming()
{
	if (m_pPlayer->GetHP() <= m_pPlayer->GetMAXHP() * 0.25f && m_pPlayer->GetHP() > 0 && !m_bWhilePassive && m_passiveCD <= 0)return true;
	return false;
}

void C_Gear29::OncePassiveGear()
{
	C_GearBase::OncePassiveGear();
}

void C_Gear29::WhilePassiveGear()
{
	if (m_healFrame <= 0 && m_bWhilePassive)
	{
		m_pPlayer->Heal(m_pPlayer->GetMAXHP() * m_healRatio);
		m_healFrame = m_healInterval;
	}
	m_healFrame--;
	C_GearBase::WhilePassiveGear();
}

void C_Gear29::EndPassiveGear()
{
	C_GearBase::EndPassiveGear();
}
