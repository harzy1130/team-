#include "Gear17.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"

C_Gear17::~C_Gear17()
{
	if (m_pUIManager) m_pUIManager->RemovePlayerStatusChip("DefUp");
}

void C_Gear17::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.def = m_defStatus;
	m_status.atk = m_atkStatus;
	m_passiveCDMax = 60 * 30;
	m_passiveTimerMax = 60 * 6;
	m_bHavePassiveCD = true;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
}

void C_Gear17::WhilePassiveGear()
{
	float hpRatio = m_pPlayer->GetHP() / m_pPlayer->GetMAXHP();
	m_bounusStatus.def = (m_pPlayer->GetBaseStatus().def * 0.5f) * min((1.0f - hpRatio) / 0.3f, 1.0f);
	float chip = 1;
	float chipMax = 1;
	m_defUpCnt = (int)m_bounusStatus.def;
	m_pUIManager->AddPlayerStatusChip("Gear17DefUp", &m_gearIconTex, &chipMax, &chip, &m_defUpCnt);
	C_GearBase::WhilePassiveGear();
}

bool C_Gear17::PassiveTiming()
{
	float hpRatio = m_pPlayer->GetHP() / m_pPlayer->GetMAXHP();
	if (!m_bWhilePassive || m_passiveCD > 0)
	{
		if ((m_pPlayer->GetHP() / m_pPlayer->GetMAXHP()) <= 0.3f)
		{
			return true;
		}
	}
	return false;
}

void C_Gear17::OncePassiveGear()
{
	if(m_bWhilePassive || m_passiveCD > 0)return;
	m_bounusStatus.hpRegene = m_pPlayer->GetBaseStatus().maxHp * 0.1f;
	C_GearBase::OncePassiveGear();
}

void C_Gear17::EndPassiveGear()
{
	m_bounusStatus.hpRegene = 0;
	C_GearBase::EndPassiveGear();
}
