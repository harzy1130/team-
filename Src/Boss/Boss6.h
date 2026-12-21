#pragma once
#include "BossBase.h"
#include "SE/SE.h"
#include "Skill/Barrier.h"
#include "Skill/BossNormalAttack.h"

class C_ParticleManager;
class C_Boss6 : public C_BossBase {
public:
	C_Boss6();
	~C_Boss6() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Release() override;
	void Update()override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	bool TryBlockIncomingHit()override;
private:
	void StartWalk();
	void Walk();

	void StartNormalAttack();
	void NormalAttack();

	void startBarrier();
	void Barrier();

	const float m_attackRange = CHIP_SIZE * 4;
	const float m_leaveRange = CHIP_SIZE * 6;
	C_ParticleManager& m_particle;
	int m_moveCnt;
	int m_useCnt;

	float m_backStep;

	float m_baseAtk = 15;
	enum State {
		walk,
		normalAttack,
		barrier
	};
	int m_handle;
	C_BossNormalAttack m_normalAttack;
	C_Barrier m_barrier;
};