#include "Gear10.h"
#include "Player/PlayerBase.h"
void C_Gear10::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_status.def = m_bounusDef;
	m_status.maxHp = m_bounusHp;
	m_status.hpRegene = m_bounusHpRegene;
	m_gearNumber = Number;
	m_radius = a_pPlayer->GetMAXHP() / 3.0f + m_baseRadius;
	m_damage = a_pPlayer->GetHPRegene() * 2 + m_baseDamage;
	m_tick = m_baseTick;
	m_sunFireAura.Init(a_pPlayer, a_pPlayer->GetHitClass(), a_pUIManager, m_radius, m_damage, m_tick, SunFireAuraOwner::Player);
	m_bHavePassiveCD = false;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
	m_bUseGearCnt = true;
}

void C_Gear10::ResetStage()
{
	m_sunFireAura.Release();
}

void C_Gear10::WhilePassiveGear()
{
	m_bWhilePassive = true;
	m_radius = m_pPlayer->GetMAXHP() / 3.0f + m_baseRadius;
	m_sunFireAura.SetSize(m_radius);
	m_damage = m_pPlayer->GetHPRegene() * 2 + m_baseDamage;
	m_sunFireAura.SetDamage(m_damage);
	if (m_sunFireAura.Update())
	{
		m_gearCnt++;
		m_gearCnt = std::min(50, m_gearCnt);
		m_resetTimer = m_baseTick - m_gearCnt + m_defaultDecreaseTime;
		m_decreaseTimer = m_defaultDecreaseTime;
	}
	else
	{
		m_resetTimer--;
		if (m_resetTimer <= 0)
		{
			m_decreaseTimer--;
			if (m_decreaseTimer <= 0)
			{
				m_gearCnt--;
				m_gearCnt = std::max(0, m_gearCnt);
				m_decreaseTimer = m_defaultDecreaseTime;
			}
		}
	}
	m_tick = m_baseTick - m_gearCnt;
	m_sunFireAura.SetTick(m_tick);
}
