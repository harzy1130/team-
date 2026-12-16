#include "Gear6.h"

void C_Gear6::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 6;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.increasedASP = 80;
	m_status.crtRate = 30;
}

void C_Gear6::Draw()
{
}

void C_Gear6::OnceActiveGear()
{
}

void C_Gear6::WhileActiveGear()
{
}

void C_Gear6::EndActiveGear()
{
}
