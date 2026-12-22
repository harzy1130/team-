#include "Gear7.h"

void C_Gear7::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 7;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.lifStl = 30;
	m_status.crtRate = 25;
	m_status.atk = 30;
	m_status.msUP = 50;
}

void C_Gear7::Draw()
{
}

void C_Gear7::OnceActiveGear()
{
}

void C_Gear7::WhileActiveGear()
{
}

void C_Gear7::EndActiveGear()
{
}