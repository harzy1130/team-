#pragma once
#include "hit/HitBase.h"

enum class SunFireAuraOwner { Boss, Player };
class C_ParticleManager;
class C_UIManager;
class C_SunFireAura : public HitBase
{
public:
	C_SunFireAura();
	~C_SunFireAura() {};

	void Init(HitBase* a_pParent, C_Hit* a_pHit, C_UIManager* a_pUIManager, float a_radius, float a_damage, int a_tick, SunFireAuraOwner a_owner = SunFireAuraOwner::Boss);
	void Release();
	bool Update();
	void Draw();

	void SetSize(float a_radius);
	void  SetDamage(float a_damage) { m_damage = a_damage; }
	void  SetTick(int a_tick) { m_tick = a_tick; }
	void SetResetCnt(int a_resetCnt) { m_resetCnt = a_resetCnt; }

	int GetTick() { return m_tick; }
	int GetResetCnt() { return m_resetCnt; }
	bool IsHitTiming() { return m_resetCnt == 0; }

	void IfHitPlayer(C_PlayerBase* a_pPlayer) override;
	void IfHitEnemy(EnemyBase* a_pEnemy) override;
	void IfHitBoss(C_BossBase* a_pBoss) override;

private:
	C_ParticleManager& m_particle;
	int m_handle = 0;
	SunFireAuraOwner m_owner = SunFireAuraOwner::Boss;
	Math::Color m_particleColor = { 1,0,0,1 };

	KdTexture m_tex;
	HitBase* m_pParent = nullptr;
	Math::Matrix m_mat;
	int m_tick = 0;
	int m_resetCnt = 0;
	float m_radius = 0;
	float m_damage = 0;
	C_UIManager* m_pUIManager = nullptr;
};