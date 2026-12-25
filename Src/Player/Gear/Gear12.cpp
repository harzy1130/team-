#include "Gear12.h"
#include"Player/PlayerBase.h"
#include"Effect/Effect.h"
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"
#include"Cursor/Cursor.h"

C_Gear12::C_Gear12() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear12.png"),
m_pCursor(C_Cursor::GetInstance()) {
}

void C_Gear12::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 12;
	m_activeCDMax = 60 * 8;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.hpRegene = 10;
	m_status.increasedASP = 10;
	m_status.maxHp = 50;
}

void C_Gear12::ResetStage()
{
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); )
	{
		(*itr)->Release();

		if (itr == m_bottle.end())
		{
			break;
		}
		++itr;
	}
	m_bottle.clear();
}

void C_Gear12::Draw()
{
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); ++itr)
	{
		(*itr)->Draw();
	}
}

void C_Gear12::OpeningActiveGear()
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

void C_Gear12::OnceActiveGear()
{
	//ボトルを投げる
	for (int i = 0;i < 3;i++)
	{
		CauseThrowBottle(CHIP_SIZE * 30, 300, BOTTLE_GRAVITY, BOTTLE_SPEED, CalcThrowAngle(m_throwDestPosX + (200 * i), GetDir()));
	}
}

void C_Gear12::WhileActiveGear()
{
	ThrowBottleUpdate();
	C_GearBase::WhileActiveGear();
}

void C_Gear12::EndActiveGear()
{
	C_GearBase::EndActiveGear();
}

//装備アクション地震
void C_Gear12::ThrowBottleUpdate()
{
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); )
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_bottle.erase(itr);
			if (itr == m_bottle.end())break;
		}
		++itr;
	}
}

float C_Gear12::CalcThrowAngle(float a_destPosX, float dir) const
{
	float angle = 0;

	angle = asin(((a_destPosX * BOTTLE_GRAVITY) / pow(BOTTLE_SPEED, 2))) / 2;
	return (ToRadians(90.0f) - angle) * dir;
}


void C_Gear12::CauseThrowBottle(float a_range, float a_time, float a_gravity, float a_speed, float a_throwAngle)
{
	unique_ptr<C_Bottle> bottle = std::make_unique<C_Bottle>();
	bottle->Init(m_pPlayer->GetCameraClass(), m_pPlayer, m_pPlayer->GetHitClass(), { m_pPlayer->GetPos().x + (m_pPlayer->GetRect().right * GetDir()), m_pPlayer->GetPos().y }, a_range, a_time, a_gravity, a_speed * GetDir(), a_throwAngle, BottleOwner::Player);
	m_bottle.push_back(std::move(bottle));
}

float C_Gear12::GetDir()
{
	Math::Vector2 destPos = MouseWorldPosition() - m_pPlayer->GetPos();
	float destDir = atan2(destPos.y, destPos.x);
	float dir = cosf(destDir) > 0 ? 1 : -1;
	return dir;
}

