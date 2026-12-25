#include "BossManager.h"
#include "Boss9.h"
#include "System/SaveData/GameProgress.h"

void C_BossManager::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager,EnemyManager* a_pEnemyManager, int a_bossNum)
{
	m_pHit = a_pHit;
	m_pCamera = a_pCamera;
	m_pPlayer = a_pPlayer;
	m_pUIManager = a_pUIManager;
	m_pEnemyManager = a_pEnemyManager;

    RecordDefeat();
	if (m_pBoss.size() > 0) for(auto& boss : m_pBoss) boss->Release();
	m_pBoss.clear();
    m_bossId = a_bossNum; m_clearRecorded = false;
	unique_ptr<C_BossBase> boss;
	AddBoss(a_bossNum);
}

void C_BossManager::AddBoss(int a_bossNum, Math::Vector2 a_spawnPos)
{
    RecordDefeat();
    m_bossId = a_bossNum; m_clearRecorded = false;
	unique_ptr<C_BossBase> boss;
	switch (a_bossNum)
	{
	case 1:
		boss = std::make_unique<C_Boss>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 2:
		boss = std::make_unique<C_Boss2>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 4:
		boss = std::make_unique<C_Boss4>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 5:
		boss = std::make_unique<C_Boss5>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 6:
		boss = std::make_unique<C_Boss6>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 7:
		boss = std::make_unique<C_Boss7>(m_pEnemyManager);
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case 8:
		boss = std::make_unique<C_Boss8>();
		boss->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		m_pBoss.push_back(std::move(boss));
		break;
	case C_Boss9::Number:
	{
		// ï–ï˚ÇÃâÊëúÇ™ì«Ç›çûÇﬂÇ»Ç¢èÍçáÇÕÉyÉAÇìoò^ÇµÇ»Ç¢ÅB
		auto knight = std::make_unique<C_Boss9>(C_Boss9::Role::Knight);
		auto mage = std::make_unique<C_Boss9>(C_Boss9::Role::Mage);
		knight->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		mage->Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager, a_spawnPos);
		if (!knight->GetAlive() || !mage->GetAlive()) break;
		knight->SetPartner(mage.get());
		mage->SetPartner(knight.get());
		m_pBoss.push_back(std::move(knight));
		m_pBoss.push_back(std::move(mage));
		break;
	}
	default:
		break;
	}
}


void C_BossManager::Draw()
{
	if (m_pBoss.size() == 0) return;
	for (auto& boss : m_pBoss) boss->Draw();
}

void C_BossManager::RecordDefeat()
{
	for (auto& boss : m_pBoss)
	{
		if (boss != nullptr && !m_clearRecorded && !boss->GetAlive() && boss->GetHp() <= 0)
		{
			int id;
			C_BossBase* bossPtr = boss.get();
			if (dynamic_cast<C_Boss*>(bossPtr))id = 1;
			else if (dynamic_cast<C_Boss2*>(bossPtr))id = 2;
			else if (dynamic_cast<C_Boss4*>(bossPtr))id = 4;
			else if (dynamic_cast<C_Boss5*>(bossPtr))id = 5;
			else if (dynamic_cast<C_Boss6*>(bossPtr))id = 6;
			else if (dynamic_cast<C_Boss8*>(bossPtr))id = 8;
			else if (dynamic_cast<C_Boss9*>(bossPtr))
			{
				if (!boss->IsMainBoss()) continue;
				id = C_Boss9::Number;
			}
			else return;
			GameProgress::GetInstance().RecordBossDefeat(id);
			if(boss->IsMainBoss()) m_clearRecorded = true;
		}
	}
}

void C_BossManager::Update()
{
    RecordDefeat();
    if (m_pBoss.empty()) return;
    for (auto& boss : m_pBoss)
	{
		boss->Update();
	}
    RecordDefeat();
}

void C_BossManager::Release()
{
    RecordDefeat();
	for(auto& boss : m_pBoss) boss->Release();
    m_pBoss.clear(); m_bossId=0; m_clearRecorded=false;
}
