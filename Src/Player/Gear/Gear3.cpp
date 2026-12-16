#include "Gear3.h"
#include"Player/PlayerBase.h"
#include"Effect/Effect.h"
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"


void C_Gear3::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 3;
	m_activeCDMax = 60 * 8;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.maxHp = 100;
	m_status.def = 30;
	m_status.hpRegene = 0.5;
}

void C_Gear3::Draw()
{
	for (auto itr = m_quake.begin(); itr != m_quake.end(); ++itr)
	{
		(*itr)->Draw();
	}
}

void C_Gear3::OpeningActiveGear()
{
	if (m_bPassiveOnly)return;
	if (m_activeCD > 0)return;
	if (m_bWhileActive)return;
	if (!m_pPlayer->GetHitRect().bottom)return;
	m_bWhileActive = true;
	m_activeTimer = m_activeTimerMax;
	if (!m_bWaitActiveTimer)
	{
		m_activeCD = m_pPlayer->CalcSkillHaste(m_activeCDMax);
	}
	OnceActiveGear();	
}

void C_Gear3::OnceActiveGear()
{
	//地震を発生させる
	CauseEarthquake(CHIP_SIZE * 15, 180, 8);
}

void C_Gear3::WhileActiveGear()
{
	EarthquakeUpdate();
	C_GearBase::WhileActiveGear();
}

void C_Gear3::EndActiveGear()
{
	C_GearBase::EndActiveGear();
}

//装備アクション地震
void C_Gear3::EarthquakeUpdate()
{
	for (auto itr = m_quake.begin(); itr != m_quake.end(); )
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_quake.erase(itr);
			C_GearBase::EndActiveGear();
			if (itr == m_quake.end())break;
		}
		else
		{
			++itr;
		}
	}
}

void C_Gear3::CauseEarthquake(float a_range, float a_time, float a_speed)
{
	unique_ptr<C_Earthquake> quake = std::make_unique<C_Earthquake>();
	quake->Init(m_pPlayer->GetCameraClass(), m_pPlayer, m_pPlayer->GetHitClass(), { m_pPlayer->GetPos().x , m_pPlayer->GetPos().y+m_pPlayer->GetRect().bottom}, a_range, a_time, a_speed*m_pPlayer->GetDirection());
	m_quake.push_back(std::move(quake));
}
