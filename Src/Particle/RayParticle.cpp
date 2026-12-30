#include "RayParticle.h"
#include "Application/TextureLoader.h"
#include "pch.h"

void C_RayParticle::Init(Math::Vector2 a_pos, Math::Vector2 a_dest, float a_lifeTime, Math::Color a_color)
{
	TEXTURE_LOADER.LoadTexture(m_pRayTex, "Gear24Ray", "Src/Player/Gear/ArmoryTexture/gear24Ray.png");
	m_pos = a_pos;
	m_dest = a_dest;
	m_lifeTime = a_lifeTime;
	m_maxLifeTime = a_lifeTime;
	m_color = a_color;
}

bool C_RayParticle::Update()
{
	m_lifeTime--;
	if(m_lifeTime <= 0)	return false;
	return true;
}

void C_RayParticle::Draw()
{
	const float zoom = m_pCamera->GetZoomSize();
	const Math::Vector2 center = (m_pos + m_dest) * 0.5f;
	const Math::Vector2 drawPos = (center - m_pCamera->GetPos()) * zoom;
	const float len = Math::Vector2::Distance(m_pos, m_dest) / 100.0f;
	D3D.SetBlendState(BlendMode::Add);
	DrawTexFromTex(m_pRayTex, drawPos, { len * zoom, zoom }, CalcAngle(m_pos, m_dest), {m_color.R(), m_color.G(), m_color.B(), ((float)m_lifeTime / (float)m_maxLifeTime)});
	D3D.SetBlendState(BlendMode::Alpha);
}

