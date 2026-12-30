#include "GearBase.h"
#include "Cursor/Cursor.h"
#include <cmath>
#include"Player/PlayerBase.h"
#include "UI/UIManager.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"

void C_GearBase::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	m_status = { 0,0,0,0,0,0,0,0 };
	m_bounusStatus = { 0,0,0,0,0,0,0,0 };
	m_pPlayer = a_pPlayer;
	m_pUIManager = a_pUIManager;
	m_activeCDMax = 0;
	m_activeCD = 0;
	m_activeTimerMax = 0;
	m_activeTimer = 0;
	m_bHaveActiveCD = true;
	m_bWhileActive = false;

	m_passiveCDMax = 0;
	m_passiveCD = 0;
	m_passiveTimerMax = 0;
	m_passiveTimer = 0;
	m_bHavePassiveCD = true;
	m_bWhilePassive = false;
}

void C_GearBase::OpeningActiveGear()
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

Math::Vector2 C_GearBase::MouseWorldPosition() const
{
	auto* camera = m_pPlayer->GetCameraClass();
	auto* cursor = m_pPlayer->GetCursorClass();
	if (camera && cursor && std::isfinite(camera->GetZoomSize()) && camera->GetZoomSize() > 0)
	{
		const auto target = camera->GetPos() + cursor->GetMousePos() * (1.0f / camera->GetZoomSize());
		if (std::isfinite(target.x) && std::isfinite(target.y)) return target;
	}
	return m_pPlayer->GetPos() + Math::Vector2(static_cast<float>(m_pPlayer->GetDirection()), 0);
}

void C_GearBase::OnceActiveGear()
{
	// 入力とクールダウンは本体だけ。両方の発射位置から同じワールド座標を狙う。
	const auto target = MouseWorldPosition();
	CastFrom(*m_pPlayer, target);
	for (int slot = 0; slot < 2; ++slot)
	{
		const auto& gear = *m_pPlayer->GetGear(slot);
		if (!gear || gear.get() == this) continue;
		if (const auto* clone = gear->GetCloneCaster())
			CastFrom(*clone, target);
	}
}

void C_GearBase::WhileActiveGear()
{
	m_activeTimer--;
	if(m_activeTimer < 0)
	{
		m_activeTimer = 0;
		EndActiveGear();
	}
}

void C_GearBase::EndActiveGear()
{
	if (!m_bWhileActive)return;
	m_bWhileActive = false;
	if (m_bWaitActiveTimer)
	{
		m_activeCD = m_pPlayer->CalcSkillHaste(m_activeCDMax);
	}
}

float C_GearBase::OnHurtEnemyGear(EnemyBase* a_pEnemy,float a_damage)
{
	return a_damage;
}

float C_GearBase::OnHurtBossGear(C_BossBase* a_pBoss,float a_damage)
{
	return a_damage;
}

bool C_GearBase::PassiveTiming()
{
	if (m_bWhilePassive || m_passiveCD > 0)
	{
		return true;
	}
	return false;
}

void C_GearBase::OncePassiveGear()
{
	m_bWhilePassive = true;
	m_passiveTimer = m_passiveTimerMax;
	if(!m_bWaitPassiveTimer)
	{
		m_passiveCD = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	}
}

void C_GearBase::WhilePassiveGear()
{
	m_passiveTimer--;
	if(m_passiveTimer < 0)
	{
		m_passiveTimer = 0;
		EndPassiveGear();
	}
}

void C_GearBase::EndPassiveGear()
{
	if (!m_bWhilePassive)return;
	m_bWhilePassive = false;
	if(m_bWaitPassiveTimer)
	{
		m_passiveCD = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	}
}


void C_GearBase::UpdateCD()
{
	if (!m_bHaveActiveCD)goto ActiveCDSkip;
	m_activeCD--;
	if(m_activeCD < 0)
	{
		m_activeCD = 0;
	}
ActiveCDSkip:;

	if(!m_bHavePassiveCD)goto PassiveCDSkip;
	m_passiveCD--;
	if(m_passiveCD < 0)
	{
		m_passiveCD = 0;
	}
PassiveCDSkip:;
}

float C_GearBase::GetCalcActiveCDMax()
{
	return m_pPlayer->CalcSkillHaste(m_activeCDMax);	
}

float C_GearBase::GetCalcPassiveCDMax()
{
	return m_pPlayer->CalcSkillHaste(m_passiveCDMax); 
}

float C_GearBase::OnBossHitGear(C_BossBase* a_pBoss)
{
	return 0.0f;
}

float C_GearBase::OnEnemyHitGear(EnemyBase* a_pEnemy)
{
	return 0.0f;
}

