#include "Gear8.h"

void C_Gear8::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 8;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.maxHp = -50;
	m_status.atk = -10;
	m_status.def = -20;
	m_status.increasedASP = -100;
	m_status.msUP = -50;
}
