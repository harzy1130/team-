#pragma once
#include "Hit/HitBase.h"

enum class BottleOwner { Boss, Player };
static const float m_knockBack = 15.0f;
class C_Hit;
class C_PlayerBase;
class C_BossBase;
class C_EarthEdgeParticle;
class C_ParticleManager;
class C_Bottle :public HitBase
{
public:
	C_Bottle();
	~C_Bottle() {};

	void Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_gravity, float a_speed, float a_throwAngle, BottleOwner a_owner = BottleOwner::Boss);
	bool Update();
	void CheckRealtimePlayerHits(C_PlayerBase* player);
	void Draw();
	void Release();

	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	void IfHitBoss(C_BossBase* a_pBoss)override;
	void IfHitEnemy(EnemyBase* a_pEnemy)override;
private:
	bool HitBoxUpdate();

	C_ParticleManager& m_particle;
	int m_handle;

	KdTexture m_bottleTex;

	BottleOwner m_owner = BottleOwner::Boss;
	Math::Color m_particleColor = { 1,1,1,1 };

	int m_lifeTimer;
	float m_speed;
	float m_gravity;
	Math::Vector2 landingPos;
	float m_throwAngle;
	float m_maxRange;
	Math::Vector2 m_startPos;
	Math::Vector2 m_vector;
	Math::Matrix m_drawMatrix;
	int m_wallCnt = 0;
	int m_fallCnt = 0;
	int m_hitResetTimer = 0;
	int m_shakeTimer = 0;
	float m_emitCnt = 0;
	bool m_bActive = true;
	bool m_dbg = false;
	bool landing = false;

	//éQè∆ÉNÉâÉX
	HitBase* m_pColler;
	C_PlayerBase* m_pPlayer;
};