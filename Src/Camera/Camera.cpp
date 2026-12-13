#include"Camera.h"
#include"Constants/Constants.h"
#include"Pch.h"

void C_Camera::Update()
{
	ZoomUpdate();
	// 範囲・位置・描画で同じズーム値を使うため、最初にズームを更新する
	Math::Vector2 maxChipPos = m_pMap->GetPosition(0, m_pMap->GetWidth() - 2);
	Math::Vector2 minChipPos = m_pMap->GetPosition(m_pMap->GetHeight() - 1, 0);
	m_range = {
			{ maxChipPos.x - RIGHT_EDGE * (1.0f/m_zoomSize), maxChipPos.y - TOP_EDGE * (1.0f / m_zoomSize) },	//最大
			{ minChipPos.x - LEFT_EDGE * (1.0f/m_zoomSize), minChipPos.y - BOTTOM_EDGE * (1.0f / m_zoomSize) }	//最少
	};
	// 画面より小さい地図では、逆転した範囲を中央の一点にそろえる。
	if (m_range.second.x > m_range.first.x)
		m_range.first.x = m_range.second.x = (m_range.first.x + m_range.second.x) * 0.5f;
	if (m_range.second.y > m_range.first.y)
		m_range.first.y = m_range.second.y = (m_range.first.y + m_range.second.y) * 0.5f;
	if (m_pTarget != nullptr)
	{
		if (fabsf((*m_pTarget - m_pos).x) <= 0.001f)m_pos.x = (*m_pTarget).x;
		if (fabsf((*m_pTarget - m_pos).y) <= 0.001f)m_pos.y = (*m_pTarget).y;
		m_pos.x += int(((*m_pTarget - m_pos) * CAMERA_SPEED).x);
		m_pos.y += int(((*m_pTarget - m_pos) * CAMERA_SPEED).y);
		m_pos.x = m_range.first.x == m_range.second.x ? m_range.first.x
			: Clamp(m_pos.x, m_range.first.x, m_range.second.x);
		m_pos.y = m_range.first.y == m_range.second.y ? m_range.first.y
			: Clamp(m_pos.y, m_range.first.y, m_range.second.y);
	}
	ShakeUpdate();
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
	Math::Vector2 maxChipPos = m_pMap->GetPosition(0, m_pMap->GetWidth() - 2);
	Math::Vector2 minChipPos = m_pMap->GetPosition(m_pMap->GetHeight() - 1, 0);
	m_range = {
			{ maxChipPos.x - RIGHT_EDGE * (1.0f / m_zoomSize), maxChipPos.y - TOP_EDGE * (1.0f / m_zoomSize) },		//最大
			{ minChipPos.x - LEFT_EDGE * (1.0f / m_zoomSize), minChipPos.y - BOTTOM_EDGE * (1.0f / m_zoomSize) }	//最少
	};
}

void C_Camera::ShakeUpdate()
{
	// 終了した強い揺れを残さず、このフレームの有効な最大値を求め直す。
	m_shakePower = 0;
	if (!m_shakeDatas.empty())
	{
		for(auto itr = m_shakeDatas.begin(); itr != m_shakeDatas.end(); )
		{
			S_ShakeData& shakeData = *itr;
			shakeData.time--;
			m_shakePower = std::max(shakeData.power, m_shakePower);
			if (shakeData.time <= 0 )
			{
				itr = m_shakeDatas.erase(itr);
			}
			else
			{
				++itr;
			}
		}
	}
	else m_shakePower = 0;

	m_pos.x += (rand() % int(m_shakePower * 2 + 1)) - m_shakePower;
	m_pos.y += (rand() % int(m_shakePower * 2 + 1)) - m_shakePower;
}

void C_Camera::ZoomUpdate()
{
	//if (fabsf(m_destZoomSize - m_zoomSize) <= 0.001f && fabsf(m_zoomVelocity) <= 0.001f)
	//{
	//	m_zoomSize = m_destZoomSize;
	//	m_zoomVelocity = 0.0f;
	//	return;
	//}
	//// 速度0から滑らかに加速させる(臨界減衰)。指数補間だと開始1フレーム目の速度が最大になり、
	//// マップ端では可動範囲に押されてカメラが横に飛んで見える。
	//const float omega = 2.0f / ZOOM_SMOOTH_FRAMES;
	//const float decay = 1.0f / (1.0f + omega + 0.48f * omega * omega + 0.235f * omega * omega * omega);
	//const float change = m_zoomSize - m_destZoomSize;
	//const float temp = (m_zoomVelocity + omega * change);
	//m_zoomVelocity = (m_zoomVelocity - omega * temp) * decay;
	//m_zoomSize = m_destZoomSize + (change + temp) * decay;

	if (fabsf(m_destZoomSize - m_zoomSize) <= 0.001f)m_zoomSize = m_destZoomSize;
	m_zoomSize += (m_destZoomSize - m_zoomSize) * 0.1f;
}
