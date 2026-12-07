#include "Earthquake.h"
#include "Hit/Hit.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"

void C_Earthquake::Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_speed)
{
	m_pos = a_startPos;
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_scale = { 1,1 };
	m_pCamera = a_pCamera;
	m_pColler = a_pColler;
	m_pHit = a_pHit;
	ResetHitRect();
	m_hitResetTimer = 0;
	m_shakeTimer = 0;
	m_maxRange = a_maxRange;
	m_lifeTimer = a_lifeTime;
	m_speed = a_speed;
	m_hitRange = CHIP_RADIUS;
	m_rect = CreateRect(2,CHIP_RADIUS);
	m_pos.y -= m_rect.bottom;
	m_startPos = m_pos;
	NewCircleObjects({ 0,0 }, CHIP_RADIUS);
}

bool C_Earthquake::Update()
{
	if (m_lifeTimer <= 0)return false;
	m_lifeTimer--;
	if (GetDist(m_startPos, m_pos) > m_maxRange) return false; 
	m_move.y = -CHIP_SIZE;
	m_move.x = m_speed;
	bool directionCheck = m_speed >= 0 ? m_bHitRect.right : m_bHitRect.left;
	if (directionCheck)
	{
		m_pos.y += CHIP_SIZE;
		m_move.y = 0;
		m_move.x = GetSign(m_speed);
		m_wallCnt++;
		m_fallCnt = 0;
		if (m_wallCnt > 1)return false;
	}
	else 
	{
		m_wallCnt = 0;
	}
	if (!m_bHitRect.bottom && m_move.y < 0)
	{
		m_fallCnt++;
		if (m_fallCnt > 1)return false;
	}
	else
	{
		m_fallCnt = 0;
	}
	if (m_dbg)
	{
		m_move.x = 0;
		m_move.y = 0;
		if (GetAsyncKeyState('J'))
		{
			m_move.x = -5;
		}
		if (GetAsyncKeyState('L'))
		{
			m_move.x = 5;
		}
		if (GetAsyncKeyState('I'))
		{
			m_move.y = 5;
		}
		if (GetAsyncKeyState('K'))
		{
			m_move.y = -CHIP_SIZE * 2;
		}
		if (GetAsyncKeyState('O'))
		{
			m_dbg = false;
		}
	}
	m_drawMatrix = CalcDrawMatrix();
	m_pHit->MapHitCheck(this);
	m_pos += m_move;
	m_hitResetTimer--;
	if(m_hitResetTimer <= 0)
	{
		ResetAlreadyHit();
		m_hitResetTimer = 60;
	}
	m_shakeTimer--;
	if(m_shakeTimer <= 0 && m_bHitRect.bottom)
	{
		m_pCamera->Shake(3, 5);
		m_shakeTimer = 20;
	}
	if (C_PlayerBase* pPlayer = dynamic_cast<C_PlayerBase*>(m_pColler))
	{
		m_pHit->BossHitCheck(this);
		m_pHit->EnemyHitCheck(this);
	}
	else {
		m_pHit->PlayerHitCheck(this);
	}
	return true;
}

void C_Earthquake::Draw()
{
	DrawHitBox();
}

void C_Earthquake::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(10, this);
	a_pPlayer->KnockBack(Math::Vector2(GetSign(m_speed) * 2, 0.5), 10);
}

void C_Earthquake::IfHitBoss(C_BossBase* a_pBoss)
{
}

void C_Earthquake::IfHitEnemy(EnemyBase* a_pEnemy)
{
}
