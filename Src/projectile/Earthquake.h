#pragma once
#include "Hit/HitBase.h"
#include "Particle/EarthEdgeParticle.h"

static const float m_emitInterval = 64.0f;
static const float m_knockBackPower = 10.0f;
class C_Hit;
class C_PlayerBase;
class C_BossBase;
class C_EarthEdgeParticle;
class C_ParticleManager;
class C_Earthquake : public HitBase
{
public:
	C_Earthquake();
	~C_Earthquake() {};
	void Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_speed);
	bool Update();
	void CheckRealtimePlayerHits(C_PlayerBase* player);
	void Draw();
	void Release();

	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	void IfHitBoss(C_BossBase* a_pBoss)override;
	void IfHitEnemy(EnemyBase* a_pEnemy)override;
private:
	bool HitBoxUpdate();
	void EmitParticle(Math::Vector2 a_pos);
	KdTexture m_earthEdgeTex;
	std::vector <unique_ptr<C_EarthEdgeParticle>> m_earthEdgeParticles;

	C_ParticleManager& m_particle;
	int m_handle;

	int m_lifeTimer;
	float m_speed;
	float m_maxRange;
	Math::Vector2 m_startPos;
	Math::Matrix m_drawMatrix;
	int m_wallCnt = 0;
	int m_fallCnt = 0;
	int m_hitResetTimer = 0;
	int m_shakeTimer = 0;
	float m_emitCnt = 0;
	bool m_bActive = true;
	bool m_dbg = false;

	//éQè∆ÉNÉâÉX
	HitBase* m_pColler;
	C_PlayerBase* m_pPlayer;
};