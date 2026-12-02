#pragma once
#include "Hit/HitBase.h"

class C_Hit;
class C_Earthquake : public HitBase
{
public:
	C_Earthquake() {};
	~C_Earthquake() {};
	void Init(C_Camera* a_pCamera,HitBase* a_pColler, C_Hit* a_pHit, const float a_maxRange, int a_lifeTime, float a_speed);
	void Update();
	void Draw();

private:
	int m_lifeTimer;
	float m_speed;
	Math::Vector2 m_startPos;
	Math::Matrix m_drawMatrix;
	float m_maxRange;
	bool m_dbg = true;

	//éQè∆ÉNÉâÉX
	HitBase* m_pColler;
};