#include "Gear4.h"

void C_Gear4::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 4;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.maxHp = 50;
	m_status.def = 20;
}

void C_Gear4::Draw()
{
}

void C_Gear4::OnceActiveGear()
{
}

void C_Gear4::WhileActiveGear()
{
}

void C_Gear4::EndActiveGear()
{
}
