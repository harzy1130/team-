#include"Camera.h"
#include"Constants/Constants.h"
#include"Pch.h"

void C_Camera::Update()
{
	m_range = {
			{ ((m_pMap->GetWidth() - 2) * PTEX_SIZE - SCREEN_WIDTH) * m_zoomSize, 0 },	//Å‘å
			{ LEFT_EDGE * m_zoomSize - LEFT_EDGE, ((TOP_EDGE - ((m_pMap->GetHeight() - 1) * (PTEX_SIZE)) - (PTEX_RADIUS)) - BOTTOM_EDGE) * m_zoomSize }	//Å­
	};
	if (m_pTarget != nullptr)
	{
		m_pos.x += int(((*m_pTarget - m_pos) * CAMERA_SPEED).x);
		m_pos.y += int(((*m_pTarget - m_pos) * CAMERA_SPEED).y);
		m_pos.x = Clamp(m_pos.x, m_range.first.x, m_range.second.x);
		m_pos.y = Clamp(m_pos.y, m_range.first.y, m_range.second.y);
	}
	ShakeUpdate();
	ZoomUpdate();
	if (GetAsyncKeyState('S'))
	{
		Shake(10, 10);
	}
	if (GetAsyncKeyState('Z'))
	{
		Zoom(1.5f);
	}
	if (GetAsyncKeyState('X'))
	{
		Zoom(1.0f);
	}
}

void C_Camera::Init(C_Map* a_pMap)
{
	m_pMap = a_pMap;

	m_pos = { 0,0 };
	m_target = { 0,0 };
	m_range = {
			{ m_pMap->GetWidth() * PTEX_SIZE * m_zoomSize, 0 },	//Å‘å
			{ -PTEX_RADIUS * m_zoomSize, ((TOP_EDGE - ((m_pMap->GetHeight() - 1) * (PTEX_SIZE)) - (PTEX_RADIUS)) - BOTTOM_EDGE) * m_zoomSize }	//Å­
	};
}

void C_Camera::ShakeUpdate()
{
	if (m_shakeTime > 0)
	{
		m_shakeTime--;
		m_pos.x += (rand() % int(m_shakePower * 2 + 1)) - m_shakePower;
		m_pos.y += (rand() % int(m_shakePower * 2 + 1)) - m_shakePower;
	}
}

void C_Camera::ZoomUpdate()
{
	m_zoomSize += (m_destZoomSize - m_zoomSize) * 0.1f;
}
