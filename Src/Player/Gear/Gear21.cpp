#include "Gear21.h"
#include"Player/PlayerBase.h"
#include"UI/UIManager.h"

void C_Gear21::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 21;
	m_activeCDMax = 60 * 4;
	m_activeTimerMax = 60 * 8;
	m_bWaitActiveTimer = true;
	
	m_status.atk = m_atkBonus;
}

void C_Gear21::OpeningActiveGear()
{
	if (m_pPlayer->GetATK() <= atkLowerLimit) return;
	C_GearBase::OpeningActiveGear();
}

void C_Gear21::OnceActiveGear()
{
	if (m_pPlayer->GetATK() > atkLowerLimit)
	{
		decreaseAtk = m_pPlayer->GetATK() * atkDownRatio;
		if (decreaseAtk > m_pPlayer->GetATK() - atkLowerLimit)
		{
			decreaseAtk = m_pPlayer->GetATK() - atkLowerLimit;
		}
		m_bounusStatus.atk -= decreaseAtk;

		increaseAtkSpeed = decreaseAtk * conversionFactor;
		m_bounusStatus.increasedASP += increaseAtkSpeed;
	}
}

void C_Gear21::WhileActiveGear()
{
	if (m_bWhileActive)
	{
		m_pUIManager->AddPlayerStatusChip("AtkUp", &m_gearIconTex, &m_activeTimerMax, &m_activeTimer);
	}
	C_GearBase::WhileActiveGear();
}

void C_Gear21::EndActiveGear()
{
	m_bounusStatus.atk = 0;
	m_bounusStatus.increasedASP = 0;

	C_GearBase::EndActiveGear();
}
