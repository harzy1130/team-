#include"Gear25.h"
#include"Player/PlayerBase.h"
#include"Effect/Effect.h"
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"

C_Gear25::~C_Gear25()
{
	if (m_pUIManager) m_pUIManager->RemovePlayerStatusChip("CrtUp");
}

void C_Gear25::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 25;
	m_activeCDMax = 60 * 8;
	m_activeTimerMax = 60 * 4;
	m_bHavePassiveCD = true;
	m_bWaitActiveTimer = true;
	m_pEffect = a_pPlayer->GetEffect();

	m_status.msUP = m_msBonus;
	m_status.atk = 100;
}

void C_Gear25::OnceActiveGear()
{
	m_pEffect->SetAtkUp(m_activeTimerMax / 60, 75);
	m_pEffect->SetDefDown(m_activeTimerMax / 60, 100);
}

void C_Gear25::WhileActiveGear()
{
	C_GearBase::WhileActiveGear();
}

void C_Gear25::EndActiveGear()
{
	C_GearBase::EndActiveGear();
}