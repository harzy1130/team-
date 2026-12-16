#include "Gear5.h"

void C_Gear5::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 5;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.atk = 30;
	m_status.increasedASP = 10;
}

void C_Gear5::Draw()
{
}

void C_Gear5::OnceActiveGear()
{
}

void C_Gear5::WhileActiveGear()
{
}

void C_Gear5::EndActiveGear()
{
}
