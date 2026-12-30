#pragma once
#include "Camera/Camera.h"

class C_RayParticle
{
public:
	C_RayParticle() {};
	C_RayParticle(C_Camera* a_pCamera)
	{
		m_pCamera = a_pCamera;
	};
	C_RayParticle(Math::Vector2 a_pos, Math::Vector2 a_dest, float a_lifeTime, Math::Color a_color, C_Camera* a_pCamera)
	{
		Init(a_pos, a_dest, a_lifeTime, a_color);
		m_pCamera = a_pCamera;
	};
	~C_RayParticle() {};

	void Init(Math::Vector2 a_pos, Math::Vector2 a_dest, float a_lifeTime, Math::Color a_color);
	bool Update();
	void Draw();

private:
	KdTexture* m_pRayTex;
	int m_lifeTime;
	int m_maxLifeTime;
	float  m_deg;
	Math::Vector2 m_pos;
	Math::Vector2 m_dest;
	Math::Color m_color;
	C_Camera* m_pCamera;
};