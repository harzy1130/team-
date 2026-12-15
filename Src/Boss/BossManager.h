#pragma once
#include"BossBase.h"
#include"Boss.h"
#include"Boss2.h"
#include"Boss3.h"

class C_BossBase;
class C_BossManager
{
public:
	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, int a_bossNum);
	void Update();
	void Draw();
	void Release();
	
	void SetBoss(int a_bossNum);
	
	C_BossBase* GetBoss() { return m_pBoss.get(); }
private:
    void RecordDefeat();
    int m_bossId = 0;
    bool m_clearRecorded = false;
	std::unique_ptr<C_BossBase> m_pBoss = nullptr;
	C_Hit* m_pHit = nullptr;
	C_Camera* m_pCamera = nullptr;
	C_PlayerBase* m_pPlayer = nullptr;
	C_UIManager* m_pUIManager = nullptr;
};