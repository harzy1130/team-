#include"EarthEdgeParticle.h"

void C_EarthEdgeParticle::Init(KdTexture* pTex, C_Camera* a_pCamera, Math::Vector2 a_pos, int a_direction)
{
	m_pTex = pTex;
	m_pCamera = a_pCamera;
	m_pos = a_pos;
	m_edgePos = {0,-32};
	m_direction = a_direction;
	m_angle = 60;
	m_range = 0;
	m_acc = 10;
	m_alpha = 2.0f;
	m_lifeSpan = 1;
	m_render.CreateRenderTarget(1280, 720);
	m_render.ClearRenerTarget({0,0,0,0});
}

bool C_EarthEdgeParticle::Update()
{
	if(m_range < 64)m_range += m_acc += 1;
	if (m_range >= 64) m_lifeSpan--;
	if(m_lifeSpan <= 0)
	{
		m_angle -= 1;
		if (m_angle <= 0) return false;
	}
	m_range = std::min(m_range, 64.0f);
	m_edgePos.x = -32 * m_direction + cosf(ToRadians(m_angle * m_direction)) * (m_range * m_direction);
	m_edgePos.y = -32 + sinf(ToRadians(m_angle * m_direction)) * (m_range * m_direction);
	return true;
}

void C_EarthEdgeParticle::Draw(bool a_bIsPlayer)
{
	m_render.ClearRenerTarget({ 0,0,0,0 });
	m_render.SetRenderTarget();
	Math::Color color = { 1.0f, 1.0f, 1.0f, 1.0f};
	float dir = m_direction < 0 ? -1 : 1;
	if (a_bIsPlayer)color = { 2.0f, 0.5f, 0.1f, 1.0f }, m_alpha = 0.7f;
	DrawTexFromTex(m_pTex, m_edgePos, {dir, 1}, m_angle * m_direction, color);
	D3D.SetBackBuffer();
	Math::Vector2 drawPos = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
	drawPos.y += 180 * m_pCamera->GetZoomSize();
	Math::Vector2 zoomSize = {m_pCamera->GetZoomSize(), m_pCamera->GetZoomSize()};
	SHADER.m_spriteShader.SetMatrix(CreateMat(drawPos, zoomSize));
	SHADER.m_spriteShader.DrawTex(&m_render, Math::Rectangle(0, 0, 1280, 360) , m_alpha);
}
