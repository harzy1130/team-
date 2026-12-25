#pragma once
#include "Camera/Camera.h"

class C_Camera;
class C_EarthEdgeParticle
{
public:
	void Init(KdTexture* pTex, C_Camera* a_pCamera, Math::Vector2 a_pos, int a_direction);
	bool Update();
	void Draw(bool a_bIsPlayer = false);
	void Release() { m_pTex = nullptr; m_render.Release(); }
private:
	KdTexture* m_pTex;
	KdTexture m_render;
	C_Camera* m_pCamera;
	Math::Vector2 m_pos;
	Math::Vector2 m_edgePos;
	int m_direction;
	int m_lifeSpan;
	float m_range;
	float m_acc;
	float m_alpha;
	float m_angle;
};
