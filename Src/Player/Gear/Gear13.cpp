#include "Gear10.h"
#include "Player/PlayerBase.h"
#include "Gear13.h"
void C_Gear13::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_status.def = 50;
	m_status.maxHp = 30;
	m_gearNumber = Number;
	m_radius = a_pPlayer->GetRadius() * 2;
	m_barrier.Init(a_pPlayer, a_pPlayer->GetHitClass(), a_pUIManager, m_radius, 3, BarrierOwner::Player);
	m_activeCDMax = 90 * 8;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
}

void C_Gear13::ResetStage()
{
	m_barrier.Release();
}

void C_Gear13::Draw()
{
	m_barrier.Draw();
}

void C_Gear13::OnceActiveGear()
{
	if (!m_barrier.IsActive())m_barrier.Active();
}

void C_Gear13::WhilePassiveGear()
{
	m_barrier.Update();
}

bool C_Gear13::TryBlockIncomingHit()
{
	return m_barrier.TryBlockHit();
}
