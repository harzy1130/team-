#pragma once
#include"BossBase.h"
#include"Boss.h"
#include"Boss2.h"
#include"Boss3.h"
#include"Boss4.h"
#include"Boss5.h"
#include"Boss6.h"
#include"Boss7.h"
#include"Boss8.h"

class C_BossBase;
class C_BossManager
{
public:
	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, EnemyManager* a_pEnemyManager, int a_bossNum);
	void Update();
	void Draw();
	void Release();

	void AddBoss(int a_bossNum, Math::Vector2 a_spawnPos = { 1500,0 });
	void ClearBosses() { for (auto& boss : m_pBoss) boss->Release(); m_pBoss.clear(); }

	int GetBossCount() { return m_pBoss.size(); }
	int GetAliveBossCount() { int count = 0; for (auto& boss : m_pBoss) if (boss->GetAlive()) count++; return count; }
	C_BossBase* GetBoss(size_t index) { if (index < m_pBoss.size()) return m_pBoss[index].get(); else return nullptr; }
private:
	void RecordDefeat();
	int m_bossId = 0;
	bool m_clearRecorded = false;
	std::vector<std::unique_ptr<C_BossBase>> m_pBoss;
	C_Hit* m_pHit = nullptr;
	C_Camera* m_pCamera = nullptr;
	C_PlayerBase* m_pPlayer = nullptr;
	C_UIManager* m_pUIManager = nullptr;
	EnemyManager* m_pEnemyManager = nullptr;
};