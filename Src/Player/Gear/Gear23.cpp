#include "Gear23.h"

void C_Gear23::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.def = 30;
	m_status.skillHaste = 15;
	m_activeCDMax = 60 * 15;
	m_bHaveActiveCD = true;
	m_bWaitActiveTimer = true;
}
