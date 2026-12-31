#include "Gear23.h"
#include "Cursor/Cursor.h"
#include "Hit/Hit.h"

void C_Gear23::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.def = 30;
	m_status.skillHaste = 15;
	m_activeCDMax = 60 * 1;
	m_bHaveActiveCD = true;
	m_bWaitActiveTimer = true;
	m_dealt = 0;
	m_dealtCnt = 0;
}

void C_Gear23::OnceActiveGear()
{
	HitBase* target = nullptr;
	m_pPlayer->GetHitClass()->SearchNearestHitBase((CURSOR.GetMousePos() + m_pPlayer->GetCameraClass()->GetPos()) / m_pPlayer->GetCameraClass()->GetZoomSize(), 1000, &target);
	if (!m_pPlayer->GetHitClass()->CheckHitBaseExist(target)) return;
	for (auto& fly : m_flies)
	{
		fly->SetTarget(target);
	}
}

void C_Gear23::WhilePassiveGear()
{
	if (m_pPlayer->GetDealtDamage() - m_dealt>= 0)
	{
		m_dealtCnt += m_pPlayer->GetDealtDamage() - m_dealt;
		m_dealt = m_pPlayer->GetDealtDamage();
		if(m_dealtCnt >= 100)
		{
			m_dealtCnt = 0;
			unique_ptr<C_Fly> fly = std::make_unique<C_Fly>(m_flies.size());
			fly->Init(m_pPlayer);
			m_flies.push_back(std::move(fly));
		}
	}
	else m_dealt = 0;
	for (auto itr = m_flies.begin(); itr != m_flies.end();)
	{
		FlyResult result = (*itr)->Update();
		if (result == FlyResult::End)
		{
			itr = m_flies.erase(itr);
		}
		else
		{
			++itr;
		}
	}
}

void C_Gear23::Draw()
{
	for (auto& fly : m_flies)
	{
		fly->Draw();
	}
}
