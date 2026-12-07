#pragma once
#include "Hit/HitBase.h"

class C_Hit;
class C_PlayerBase;
class C_BossBase;
class C_Earthquake : public HitBase
{
public:
	C_Earthquake() {};
	~C_Earthquake() {};
	void Init(C_Camera* a_pCamera,HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_speed);
	bool Update();
	void Draw();

	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	void IfHitBoss(C_BossBase* a_pBoss)override;
	void IfHitEnemy(EnemyBase* a_pEnemy)override;
private:
	int m_lifeTimer;
	float m_speed;
	Math::Vector2 m_startPos;
	Math::Matrix m_drawMatrix;
	int m_wallCnt = 0;
	int m_fallCnt = 0;
	int m_hitResetTimer = 0;
	int m_shakeTimer = 0;
	float m_maxRange;
	bool m_dbg = false;

	//éQè∆ÉNÉâÉX
	HitBase* m_pColler;
};