#include "Gear18.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"

C_Gear18::~C_Gear18()
{
	if (m_pUIManager) m_pUIManager->RemovePlayerStatusChip("DefUp");
}

void C_Gear18::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.maxHp = m_maxHpStatus;
	m_status.atk = m_atkStatus;
	m_status.msUP = m_msUPStatus;
	m_passiveCDMax = 60 * 40;
	m_passiveTimerMax = 60 * 7;
	m_bHavePassiveCD = true;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
}

void C_Gear18::WhilePassiveGear()
{
	float hpRatio = m_pPlayer->GetHP() / m_pPlayer->GetMAXHP();
	m_bounusStatus.atk = (m_pPlayer->GetBaseStatus().atk * 0.35f) * min((1.0f - hpRatio) / 0.3f, 1.0f);
	float chip = 1;
	float chipMax = 1;
	m_atkUpCnt = (int)m_bounusStatus.atk;
	m_pUIManager->AddPlayerStatusChip("Gear18AtkUp", &m_gearIconTex, &chipMax, &chip, &m_atkUpCnt);
	C_GearBase::WhilePassiveGear();
}

bool C_Gear18::PassiveTiming()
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

void C_Gear18::OncePassiveGear()
{
	if (m_bWhilePassive || m_passiveCD > 0)return;
	m_bounusStatus.increasedASP = m_pPlayer->GetBaseStatus().increasedASP * 0.5f;
	m_bounusStatus.msUP = m_pPlayer->GetBaseStatus().msUP * 0.5f + 50;
	m_bounusStatus.lifStl = 5 + m_pPlayer->GetBaseStatus().lifStl * 0.3f;
	C_GearBase::OncePassiveGear();
}

void C_Gear18::EndPassiveGear()
{
	m_bounusStatus = { 0,0,0,0,0,0,0,0 };
	C_GearBase::EndPassiveGear();
}
