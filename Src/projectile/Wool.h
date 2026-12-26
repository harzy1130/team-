#pragma once
#include "hit/HitBase.h"

struct BossSummonGroup;
class EnemyManager;
class C_UIManager;
class C_Map;
class C_Wool : public HitBase
{
public:
	C_Wool() {};
	~C_Wool() { Release(); }
	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, HitBase* a_parent, C_UIManager* a_pUIManager, float x, float y, int a_lifeTime, float a_deg);
	bool Update(std::weak_ptr<BossSummonGroup> summonGroup = {});
	void Draw();
	void Release();
	void IfHitBoss(C_BossBase* a_pBossBase)override;
	void IfHitEnemy(EnemyBase* a_pEnemyBase)override;

private:
	void WoolUpdate(std::weak_ptr<BossSummonGroup> summonGroup);
	bool SheepUpdate();
	enum state
	{
		wool,
		sheep,
	};	
	state m_state = wool;
	KdTexture m_sheepTex;
	int m_lifeTimer;
	int m_fallTimer;
	int m_hitRestTimer = 0;
	int m_direction = 1;
	Math::Vector2 m_vec;
	Math::Vector2 m_rowMove;
	HitBase* m_pParent;
	HitBase* m_pTarget;
	C_UIManager* m_pUIManager;
	C_Map* m_pMap;
};