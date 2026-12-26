#pragma once
#include "BossBase.h"
#include <memory>
#include "Enemy/EnemyManager.h"
#include "SE/SE.h"
#include "Skill/BossNormalAttack.h"
#include "Projectile/Wool.h"

struct BossSummonGroup {};

class C_Wool;
class C_Boss7 : public C_BossBase
{
public:
	C_Boss7() {};
	C_Boss7(EnemyManager* a_pEnemyManager);
	~C_Boss7() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, Math::Vector2 a_spawnPos);
	void Release() override;
	void Update()override;
	void Move()override;
	void Draw()override;
	float TakeDamage(int a_damage, bool m_bIsCritical, bool m_bIsGearDamage)override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	EnemyManager* GetEnemyManager() { return m_pEnemyManager; }

private:
	// €–S‚Í©•ª‚ª¢Š«‚µ‚½—r‚¾‚¯‚ğ“|‚µA’Êí‚Ì‘Şê‚Í’ÇÕ‚¾‚¯‚ğ‰ğœ‚·‚éB
	std::shared_ptr<BossSummonGroup> m_summonGroup;
	void OnDeath() override;

	void StartWalk();
	void Walk();

	void StartSpawnEnemy();
	void SpawnEnemy();

	void StartBounceAttack();
	void BounceAttack();

	void StartNormalAttack();
	void NormalAttack();
	
	void WoolUpdate();
	void SpawnWool(float a_deg);

	const float m_attackRange = CHIP_SIZE * 3.5;
	
	int m_moveCnt = 0;
	int m_spawnEnemyCnt = 0;
	int m_spawnCD = 300;
	int m_bounceAttackCnt = 0;
	int m_bounceAttackCD = 0;
	int m_bounceDeray = 0;
	float m_bounceXSpeed = 0;
	float m_baseAtk = 20;

	float m_defaultGapY;
	enum State {
		walk,
		normalAttack,
		spawnEnemy,
		bounceAttack,
	};
	int m_handle;
	C_BossNormalAttack m_normalAttack;
	EnemyManager* m_pEnemyManager = nullptr;

	vector<std::unique_ptr<C_Wool>> m_wools;
};