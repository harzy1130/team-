#include "Gear14.h"
#include "Player/PlayerBase.h"

void C_Gear14::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_status.def = m_defStatus;
	m_status.atk = m_atkStatus;
	m_status.skillHaste = m_skillHaste;
	m_gearNumber = Number;
	m_activeCDMax = 90 * 6;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	m_wools.clear();
}

void C_Gear14::ResetStage()
{
	Init(m_pPlayer, m_pUIManager);
}

void C_Gear14::Draw()
{
	for(auto &wool : m_wools)
	{
		wool->Draw();
	}
}

void C_Gear14::OnceActiveGear()
{
	unique_ptr<C_Wool> wool = make_unique<C_Wool>();
	wool->Init(m_pPlayer->GetHitClass(), m_pPlayer->GetCameraClass(), m_pPlayer, m_pUIManager, m_pPlayer->GetPos().x, m_pPlayer->GetPos().y, 60 * 15, CalcAngle(m_pPlayer->GetDrawPos(), m_pCursor.GetMousePos()));
	m_wools.push_back(std::move(wool));
}

void C_Gear14::WhilePassiveGear()
{
	for(auto& itr = m_wools.begin(); itr != m_wools.end();)
	{
		if(!(*itr)->Update())
		{
			(*itr)->Release();
			itr = m_wools.erase(itr);
			return;
		}
		++itr;
	}
}
