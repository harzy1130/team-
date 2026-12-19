#include "Gear10.h"
#include "Player/PlayerBase.h"
void C_Gear10::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_status.def = m_bounusDef;
	m_status.maxHp = m_bounusHp;
	m_status.hpRegene = m_bounusHpRegene;
	m_gearNumber = Number;
	m_radius = a_pPlayer->GetMAXHP();
	m_damage = a_pPlayer->GetHPRegene() * 2 + 1;
	m_tick = m_baseTick;
	m_sunFireAura.Init(a_pPlayer, a_pPlayer->GetHitClass(), a_pUIManager, m_radius, m_damage, m_tick, SunFireAuraOwner::Player);
	m_bHavePassiveCD = false;
	m_bWaitPassiveTimer = false;
	m_bPassiveOnly = true;
}

void C_Gear10::WhilePassiveGear()
{
	m_bWhilePassive = true;
	m_radius = m_pPlayer->GetMAXHP();
	m_sunFireAura.SetSize(m_radius);
	m_damage = m_pPlayer->GetHPRegene() * 2 + 1;
	m_sunFireAura.SetDamage(m_damage);
	m_tick = m_baseTick;
	m_sunFireAura.SetRadius(m_radius);
	m_sunFireAura.Update();
}
