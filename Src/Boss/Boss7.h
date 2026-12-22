#pragma once
#include "BossBase.h"
#include "Enemy/EnemyManager.h"
#include "SE/SE.h"
#include "Skill/BossNormalAttack.h"

class C_ParticleManager;
class C_Boss7 : public C_BossBase
{
public:
	C_Boss7();
	C_Boss7(EnemyManager* a_pEnemyManager);
	~C_Boss7() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager);
	void Release() override;
	void Update()override;
	void Move()override;
	void Draw()override;
	bool TakeDamage(int a_damage)override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;

private:
	void StartWalk();
	void Walk();

	void StartSpawnEnemy();
	void SpawnEnemy();

	void StartBounceAttack();
	void BounceAttack();

	void StartNormalAttack();
	void NormalAttack();
	
	const float m_attackRange = CHIP_SIZE * 3.5;
	C_ParticleManager& m_particle;
	int m_moveCnt = 0;
	int m_spawnEnemyCnt = 0;
	int m_spawnCD = 300;
	int m_bounceAttackCnt = 0;
	int m_bounceAttackCD = 0;
	int m_bounceDeray = 0;
	float m_bounceXSpeed = 0;
	float m_baseAtk = 10;

	float m_defaultGapY;
	enum State {
		walk,
		normalAttack,
		spawnEnemy,
		bounceAttack,
	};
	int m_handle;
	C_BossNormalAttack m_normalAttack;
	EnemyManager* m_pEnemyManager;
};