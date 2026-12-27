#include "Gear16.h"
#include"Player/PlayerBase.h"
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"

C_Gear16::C_Gear16() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear16.png"){}

void C_Gear16::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 16;
	m_activeCDMax = 60 * 2;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;

	m_status.atk = m_bounusAtk;
	m_status.skillDamageIncreaseP = m_bounusSkillDamageIncreaseP;

}

void C_Gear16::ResetStage()
{
	m_ray.clear();
}

void C_Gear16::Draw()
{
	for (auto itr = m_ray.begin(); itr != m_ray.end(); ++itr)
	{
		(*itr)->Draw();
	}
}

void C_Gear16::OpeningActiveGear()
{
	if (m_bPassiveOnly)return;
	if (m_activeCD > 0)return;
	if (m_bWhileActive)return;
	m_bWhileActive = true;
	m_activeTimer = m_activeTimerMax;
	if (!m_bWaitActiveTimer)
	{
		m_activeCD = m_pPlayer->CalcSkillHaste(m_activeCDMax);
	}
	OnceActiveGear();
}

void C_Gear16::OnceActiveGear()
{
	CauseRay(MouseWorldPosition(), 1000, 80, 30, 2);
}

void C_Gear16::WhileActiveGear()
{
	RayUpdate();
	C_GearBase::WhileActiveGear();
}

void C_Gear16::EndActiveGear()
{
	C_GearBase::EndActiveGear();
}

void C_Gear16::RayUpdate()
{
	for (auto itr = m_ray.begin();itr != m_ray.end();)
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_ray.erase(itr);
			if (itr == m_ray.end())break;
		}
		++itr;
	}
}

void C_Gear16::CauseRay(Math::Vector2 a_mousePos, float a_range, float a_thickness, float a_time, float a_speed)
{
	int direction = GetSign(a_speed);
	unique_ptr<C_Ray> ray = std::make_unique<C_Ray>();
	ray->Init(m_pPlayer->GetCameraClass(), m_pPlayer, m_pPlayer->GetHitClass(), { m_pPlayer->GetPos().x + m_pPlayer->GetDirection() * direction * m_pPlayer->GetRect().right, m_pPlayer->GetPos().y}, a_mousePos, a_range, a_thickness, a_time, a_speed,RayOwner::Player);
	m_ray.push_back(std::move(ray));
}
