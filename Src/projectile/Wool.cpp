#include "Wool.h"
#include "Pch.h"
#include "hit/hit.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"
#include "UI/UIManager.h"
#include "Map/Map.h"
#include "Boss/Boss7.h"
#include "Enemy/EnemyManager.h"

void C_Wool::Init(C_Hit* a_pHit, C_Camera* a_pCamera, HitBase* a_parent, C_UIManager* a_pUIManager, float x, float y, int a_lifeTime, float a_deg)
{
	std::string path = "Src/Projectile/Texture/";
	m_sheepTex.Load(path + "Sheep.png");	
	m_pParent = a_parent;
	m_lifeTimer = a_lifeTime;
	m_pUIManager = a_pUIManager;
	m_scale = { 1.0f, 1.0f };
	m_rowMove = {0,0};
	SetPos(x, y);
	SetHitClass(a_pHit);
	SetCameraClass(a_pCamera);
	m_pMap = a_pHit->GetMapClass();
	SetRect(PTEX_RADIUS, PTEX_RADIUS);
	NewCircleObjects({ 0, 0 }, PTEX_RADIUS);
	m_vec = { cosf(ToRadians(a_deg)) * 10.0f, sinf(ToRadians(a_deg)) * 5.0f };
}

bool C_Wool::Update(std::weak_ptr<BossSummonGroup> summonGroup)
{
	WoolUpdate(summonGroup);
	if (!SheepUpdate())return false;

	m_pos += m_move;
	return true;
}

void C_Wool::Draw()
{
	DrawTexFromTex(&m_sheepTex, CalcDrawMatrix());
	DrawHitBox();
}

void C_Wool::Release()
{
	m_sheepTex.Release();
}

void C_Wool::IfHitBoss(C_BossBase* a_pBossBase)
{
	a_pBossBase->TakeDamage(30, false, true);
}

void C_Wool::IfHitEnemy(EnemyBase* a_pEnemyBase)
{
	a_pEnemyBase->TakeDamage(30, m_pos.x, false, true);
}

void C_Wool::WoolUpdate(std::weak_ptr<BossSummonGroup> summonGroup)
{
	if(m_state != wool) return;
	m_move = m_vec;
	m_vec.y -= GRAVITY / 10.0f;
	m_vec.x *= 0.98f;
	m_pHit->MapHitCheck(this);
	if (m_bHitRect.bottom)
	{
		if (C_Boss7* boss = dynamic_cast<C_Boss7*>(m_pParent))boss->GetEnemyManager()->SpawnEnemy3({m_pos.x, m_pos.y, true, summonGroup });
		m_state = sheep;
		m_move = { 0, 0 };
	}
}

bool C_Wool::SheepUpdate()
{
	if(m_state != sheep) return true;
	if (C_PlayerBase* player = dynamic_cast<C_PlayerBase*>(m_pParent));
	else 
	{
		return false;
	}
	m_move.x = 0;
	m_move.y -= GRAVITY;
	m_hitRestTimer = std::max(0, m_hitRestTimer - 1);
	m_lifeTimer = std::max(0, m_lifeTimer - 1);
	if(m_lifeTimer <= 0) return false;
	if (!m_pHit->CheckHitBaseExist(m_pTarget)) 
	{
		m_pHit->SearchNearestHitBase(m_pos, CHIP_SIZE * 7, &m_pTarget);
	}
	if (m_pTarget == nullptr)
	{
		m_direction = GetSign(m_pParent->GetPos().x - m_pos.x);
		m_pHit->SearchNearestHitBase(m_pParent->GetPos(), CHIP_SIZE * 7, &m_pTarget);
		if(fabsf(m_pParent->GetPos().x - m_pos.x) > CHIP_SIZE * 3)
		{
			m_rowMove.x += m_direction * 5.0f / 10;
		}
		else 
		{
			m_rowMove *= 0.9f;
		}

		goto end;
	}
	if (fabsf(m_pTarget->GetPos().x - m_pos.x) > CHIP_SIZE)
	{
		m_direction = GetSign(m_pTarget->GetPos().x - m_pos.x);
		m_rowMove.x += m_direction * 5.0f / 10;
	}
	else if(m_hitRestTimer <= 0)
	{
		ResetAlreadyHit();
		m_hitRestTimer = 30;
	}
end:;
	pair<int, int> index;
	index = m_pMap->GetIndex(m_pos.x + CHIP_SIZE * m_direction, m_pos.y);
	if (m_pMap->GetCollisionFlg(index.second, index.first) && m_bHitRect.bottom)m_move.y = 20;
	m_scale = { 1.0f * m_direction, 1.0f };
	m_rowMove.x = Clamp(m_rowMove.x, 5.0f, -5.0f);
	m_move += m_rowMove;
	m_pHit->MapHitCheck(this);
	m_pHit->EnemyHitCheck(this);
	m_pHit->BossHitCheck(this);
	return true;
}

