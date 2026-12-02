#include "Earthquake.h"
#include "Hit/Hit.h"

void C_Earthquake::Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, const float a_maxRange, int a_lifeTime, float a_speed)
{
	m_pos = a_pColler->GetPos();
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_scale = { 1,1 };
	m_pCamera = a_pCamera;
	m_pColler = a_pColler;
	m_pHit = a_pHit;
	m_startPos = m_pColler->GetPos();
	m_maxRange = a_maxRange;
	m_lifeTimer = a_lifeTime;
	m_speed = a_speed;
	m_rect.bottom = -CHIP_RADIUS;
	m_rect.top = CHIP_RADIUS;
	m_rect.left = -2;
	m_rect.right = 2;
	m_hitRange = CHIP_RADIUS;
	NewCircleObjects({ 0,0 }, CHIP_RADIUS);
}

void C_Earthquake::Update()
{
	if (m_lifeTimer > 0)
	{
		//m_lifeTimer--;
		m_move.y = 0;
		if (!m_dbg)
		{
			m_move.y = -CHIP_SIZE * 2;
			m_move.x = 5;
		}
		else m_move.x = 0;
		if (GetAsyncKeyState('I'))
		{
			m_move.y = 5;
		}
		if (GetAsyncKeyState('K'))
		{
			m_move.y = -CHIP_SIZE * 2;
		}
		if (GetAsyncKeyState('J'))
		{
			m_move.x = -5;
		}
		if (GetAsyncKeyState('L'))
		{
			m_move.x = 5;
		}
		if (GetAsyncKeyState('P'))
		{
			m_dbg = false;
		}
		//m_move.x = m_speed;
		m_drawMatrix = CalcDrawMatrix();
		m_pHit->MapHitCheck(this);
		m_pos += m_move;

	}
}

void C_Earthquake::Draw()
{
	DrawHitBox();
}
