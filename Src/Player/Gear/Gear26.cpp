#include "Gear26.h"
#include"Player/PlayerBase.h"
#include"UI/UIManager.h"

void C_Gear26::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 26;
	m_status.maxHp = m_maxHpBonus;
	m_status.def = m_defBonus;
	m_hurtDamage = 0;
	m_activeCDMax = 60 * 5;
	m_activeTimerMax = 60 * 30;
	m_bHavePassiveCD = true;
	m_bWaitActiveTimer = true;
}

void C_Gear26::OnceActiveGear()
{
	m_hurtDamage = m_pPlayer->GetHurtDamage();
}

void C_Gear26::WhileActiveGear()
{
	if (m_bWhileActive)
	{
		float hurtDamage = m_pPlayer->GetHurtDamage() - m_hurtDamage;
		if (hurtDamage > 0)
		{
			float heal = hurtDamage * m_healRatio;
			m_pPlayer->Heal(heal);
			m_hurtDamage = m_pPlayer->GetHurtDamage();
		}
	}
	C_GearBase::WhileActiveGear();
}

void C_Gear26::EndActiveGear()
{
	m_hurtDamage = 0;
	C_GearBase::EndActiveGear();
}
