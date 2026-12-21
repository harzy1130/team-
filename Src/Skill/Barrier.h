#pragma once
#include "hit/HitBase.h"

enum class BarrierOwner{Boss,Player};
class C_UIManager;
class C_ParticleManager;
class C_Barrier :public HitBase
{
public:
	C_Barrier();
	~C_Barrier() {};

	void Init(HitBase* a_pParent, C_Hit* a_pHit, C_UIManager* a_pUIManager, float a_radius, float a_barrierNum, BarrierOwner = BarrierOwner::Boss);
	void Release();
	void Update();
	void Draw();

	void Active();
	bool IsActive();
	bool TryBlockHit();
private:
	C_ParticleManager& m_particle;
	int m_handle = 0;

	BarrierOwner m_owner = BarrierOwner::Boss;
	Math::Color m_particleColor = { 0.2f,0.4f,1.0f,1.0f };

	KdTexture m_tex;
	Math::Matrix m_mat;
	HitBase* m_pParent = nullptr;
	float m_radius = 0;
	int m_barrierNum = 0;
	int m_barrierCount = 0;
	C_UIManager* m_pUIManager = nullptr;
};