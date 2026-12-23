#pragma once
#include "Hit/HitBase.h"

enum class RayOwner { Boss, Player };
class C_Hit;
class C_PlayerBase;
class C_BossBase;
class C_ParticleManager;
class C_Ray : HitBase
{
public:
	C_Ray();
	~C_Ray() {};

	void Init(C_Camera* a_pCamera, HitBase* a_pCollor, C_Hit* a_pHit, Math::Vector2 a_startPos, Math::Vector2 a_playerPos, const float a_maxRange, const float a_thickness, int a_lifeTime, float a_speed, RayOwner a_owner = RayOwner::Boss);
	bool Update();
	void CheckRealtimePlayerHits(C_PlayerBase* player);
	void Draw();
	void Release();

	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	void IfHitBoss(C_BossBase* a_pBoss)override;
	void IfHitEnemy(EnemyBase* a_pEnemy)override;
private:
	C_ParticleManager& m_pParticle;
	int m_handle;

	RayOwner m_owner = RayOwner::Boss;
	Math::Color m_particleColor = { 1,1,1,1 };

	bool HitBoxUpdate();
	float CalcDir(Math::Vector2 a_targetPos, Math::Vector2 a_startPos);

	float m_maxRange;
	float m_thickness;
	float m_speed;
	float m_lifeTimer;
	KdTexture rayTex;
	float destDir;
	Math::Matrix m_drawMat;
	int m_hitResetTimer = 0;
	bool m_bActive = true;

	HitBase* m_pColler;
	C_PlayerBase* m_pPlayer;
};