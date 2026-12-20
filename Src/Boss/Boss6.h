#pragma once
#include "BossBase.h"
#include "SE/SE.h"
#include "Skill/SunFireAura.h"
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

private:
	void StartWalk();
	void Walk();

	void StartNormalAttack();
	void NormalAttack();

	const float m_attackRange = CHIP_SIZE * 3.5;
	C_ParticleManager& m_particle;
	int m_moveCnt = 0;

	float m_baseAtk = 10;
	float m_baseTickRate = 60;
	enum State {
		walk,
		normalAttack,
	};
	int m_handle;
	C_BossNormalAttack m_normalAttack;
};