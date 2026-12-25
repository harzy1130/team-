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

void C_Gear3::ResetStage()
{
	for (auto itr = m_quake.begin(); itr != m_quake.end(); )
	{
		(*itr)->Release();

		if (itr == m_quake.end())
		{
			break;
		}
		++itr;
	}
	m_quake.clear();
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
	if (!m_pPlayer->GetHitRect().bottom) return;
	C_GearBase::OpeningActiveGear();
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

void C_Gear3::CastFrom(const HitBase& caster, const Math::Vector2& target)
{
	const Math::Vector2 origin(caster.GetPos().x, caster.GetHitBottom());
	const int direction = target.x == origin.x ? m_pPlayer->GetDirection() : (target.x > origin.x ? 1 : -1);
	// 発生位置だけを変え、攻撃力やバフは命中時に本体から取得する。
	auto quake = std::make_unique<C_Earthquake>();
	quake->Init(m_pPlayer->GetCameraClass(), m_pPlayer, m_pPlayer->GetHitClass(),
		origin, CHIP_SIZE * 15, 180, 8.0f * direction, 10 + m_pPlayer->GetATK());
	m_quake.push_back(std::move(quake));
}
