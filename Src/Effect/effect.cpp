#include "effect.h"
#include"Player/PlayerBase.h"
#include"Enemy/EnemyBase.h"
#include"UI/UIManager.h"
#include"Hit/HitBase.h"
#include"Boss/BossBase.h"
#include "Application/TextureLoader.h"

void C_Effect::Init(HitBase* a_pHitBase, C_UIManager* a_pUIManager)
{
	if (C_PlayerBase * pPlayer = dynamic_cast<C_PlayerBase*>(a_pHitBase))
	{
		m_pPlayer = pPlayer;
		m_pEnemy = nullptr;
		m_pBoss = nullptr;
	}
	else
	if(EnemyBase* pEnemy = dynamic_cast<EnemyBase*>(a_pHitBase))
	{
		m_pEnemy = pEnemy;
		m_pPlayer = nullptr;
		m_pBoss = nullptr;
	}
	if(C_BossBase* pBoss = dynamic_cast<C_BossBase*>(a_pHitBase))
	{
		m_pBoss = pBoss;
		m_pPlayer = nullptr;
		m_pEnemy = nullptr;
	}
	m_pUIManager = a_pUIManager;
	m_bPoison = false;
	m_bCombustion = false;
	m_bSutan = false;
	m_bSuppress = false;
	m_bAtkUp = false;
	m_bDefUp = false;
	m_bAtkDown = false;
	m_bDefDown = false;
	m_poisonCount = 0;
	m_combustionCount = 0;

	m_poisonTime = 0;
	m_combustionTime = 0;
	m_sutanTime = 0;
	m_suppressTime = 0;
	m_atkUpTime = 0;
	m_defUpTime = 0;
	m_atkDownTime = 0;
	m_defDownTime = 0;
	//m_poisonIconTex.Load("Src/Effect/Texture/PoisonIcon.png");
	TEXTURE_LOADER.LoadTexture(m_poisonIconTex, "", "Src/Effect/Texture/PoisonIcon.png");
}

void C_Effect::Update()
{
	if (m_pPlayer != nullptr)
	{
		UpdatePlayer();
	}
	else if (m_pEnemy != nullptr)
	{
		UpdateEnemy();
	}
	else if (m_pBoss != nullptr)
	{
		UpdateBoss();
	}
}

void C_Effect::UpdatePlayer()
{
	if(m_pPlayer == nullptr)return;
	if (!m_pPlayer->GetAFlg())return;
	
	//ÉeÉXÉgópÇÃä÷êî
	//EffectTest();

	if (m_bPoison)//ì≈
	{
		if (m_poisonCount < 60)//1ïbÇ…àÍâÒÉ_ÉÅÅ[ÉWÇó^Ç¶ÇÈ
		{
			m_poisonCount++;
		}
		else
		{
			m_pPlayer->SetHP(m_pPlayer->GetHP() - 1);	
			m_pUIManager->CreatePoisonDamageUI(1, m_pPlayer->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_poisonCount = 0;
		}
		m_poisonTime -= 1.0f / 60.0f;
		if (m_poisonTime <= 0)
		{
			m_poisonTime = 0;
			m_poisonCount = 0;
			m_bPoison = false;
		}
	}
	if (m_bCombustion)//âäè„
	{
		if(m_combustionCount<30)
		{
			m_combustionCount++;
		}
		else
		{
			m_pPlayer->SetHP(m_pPlayer->GetHP() - 1);
			m_pUIManager->CreateFlameDamageUI(1, m_pPlayer->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_combustionCount = 0;
		}
		m_combustionTime -= 1.0f / 60.0f;
		if (m_combustionTime <= 0)
		{
			m_combustionTime = 0;
			m_combustionCount = 0;
			m_bCombustion = false;
		}
	}
	if(m_bSutan)//ÉXÉ^Éì
	{
		m_sutanTime -= 1.0f / 60.0f;
		if (m_sutanTime <= 0)
		{
			m_sutanTime = 0;
			m_bSutan = false;
		}
	}
	if (m_bSuppress)//ÉXÉLÉãïïàÛ
	{
		m_suppressTime -= 1.0f / 60.0f;
		if (m_suppressTime <= 0)
		{
			m_suppressTime = 0;
			m_bSuppress = false;
		}
	}
	if (m_bAtkUp)//çUåÇóÕè„è∏
	{
		m_atkUpTime -= 1.0f / 60.0f;
		if (m_atkUpTime <= 0)
		{
			m_atkUpTime = 0;
			m_atkUpP = 0;
			m_bAtkUp = false;
		}
	}
	if (m_bDefUp)//ñhå‰óÕè„è∏
	{
		m_defUpTime -= 1.0f / 60.0f;
		if (m_defUpTime <= 0)
		{
			m_defUpTime = 0;
			m_defUpP = 0;
			m_bDefUp = false;
		}
	}
	if (m_bAtkDown)//çUåÇóÕí·â∫
	{
		m_atkDownTime -= 1.0f / 60.0f;
		if (m_atkDownTime <= 0)
		{
			m_atkDownTime = 0;
			m_atkDownP = 0;
			m_bAtkDown = false;
		}
	}
	if (m_bDefDown)//ñhå‰óÕí·â∫
	{
		m_defDownTime -= 1.0f / 60.0f;
		if (m_defDownTime <= 0)
		{
			m_defDownTime = 0;
			m_defDownP = 0;
			m_bDefDown = false;
		}
	}
}

void C_Effect::UpdateEnemy()
{
	if(m_pEnemy == nullptr)return;
	if (!m_pEnemy->GetAlive())return;

	//ÉeÉXÉgópÇÃä÷êî
	EffectTest();
	if (m_bPoison)//ì≈
	{
		if (m_poisonCount < 60)//1ïbÇ…àÍâÒÉ_ÉÅÅ[ÉWÇó^Ç¶ÇÈ
		{
			m_poisonCount++;
		}
		else
		{
			m_pEnemy->SetHp(m_pEnemy->GetHp() - 5);
			m_pUIManager->CreatePoisonDamageUI(5, m_pEnemy->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_poisonCount = 0;
		}
		m_poisonTime -= 1.0f / 60.0f;
		if (m_poisonTime <= 0)
		{
			m_poisonTime = 0;
			m_poisonCount = 0;
			m_bPoison = false;
		}
	}
	if (m_bCombustion)//âäè„
	{
		if (m_combustionCount < 30)
		{
			m_combustionCount++;
		}
		else
		{
			m_pEnemy->SetHp(m_pEnemy->GetHp() - 5);
			m_pUIManager->CreateFlameDamageUI(5, m_pEnemy->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_combustionCount = 0;
		}
		m_combustionTime -= 1.0f / 60.0f;
		if (m_combustionTime <= 0)
		{
			m_combustionTime = 0;
			m_combustionCount = 0;
			m_bCombustion = false;
		}
	}
	if (m_bSutan)//ÉXÉ^Éì
	{
		m_sutanTime -= 1.0f / 60.0f;
		if (m_sutanTime <= 0)
		{
			m_sutanTime = 0;
			m_bSutan = false;
		}
	}
	if (m_bSuppress)//ÉXÉLÉãïïàÛ
	{
		m_suppressTime -= 1.0f / 60.0f;
		if (m_suppressTime <= 0)
		{
			m_suppressTime = 0;
			m_bSuppress = false;
		}
	}
	if (m_bAtkUp)//çUåÇóÕè„è∏
	{
		m_atkUpTime -= 1.0f / 60.0f;
		if (m_atkUpTime <= 0)
		{
			m_atkUpTime = 0;
			m_atkUpP = 0;
			m_bAtkUp = false;
		}
	}
	if (m_bDefUp)//ñhå‰óÕè„è∏
	{
		m_defUpTime -= 1.0f / 60.0f;
		if (m_defUpTime <= 0)
		{
			m_defUpTime = 0;
			m_defUpP = 0;
			m_bDefUp = false;
		}
	}
	if (m_bAtkDown)//çUåÇóÕí·â∫
	{
		m_atkDownTime -= 1.0f / 60.0f;
		if (m_atkDownTime <= 0)
		{
			m_atkDownTime = 0;
			m_atkDownP = 0;
			m_bAtkDown = false;
		}
	}
	if (m_bDefDown)//ñhå‰óÕí·â∫
	{
		m_defDownTime -= 1.0f / 60.0f;
		if (m_defDownTime <= 0)
		{
			m_defDownTime = 0;
			m_defDownP = 0;
			m_bDefDown = false;
		}
	}
}

void C_Effect::UpdateBoss()
{
	if(m_pBoss == nullptr)return;
	if (!m_pBoss->GetAlive())return;
	//ÉeÉXÉgópÇÃä÷êî
	EffectTest();
	if (m_bPoison)//ì≈
	{
		if (m_poisonCount < 60)//1ïbÇ…àÍâÒÉ_ÉÅÅ[ÉWÇó^Ç¶ÇÈ
		{
			m_poisonCount++;
		}
		else
		{
			m_pBoss->SetHp(m_pBoss->GetHp() - 5);
			m_pUIManager->CreatePoisonDamageUI(5, m_pBoss->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_poisonCount = 0;
		}
		m_poisonTime -= 1.0f / 60.0f;
		if (m_poisonTime <= 0)
		{
			m_poisonTime = 0;
			m_poisonCount = 0;
			m_bPoison = false;
		}
	}
	if (m_bCombustion)//âäè„
	{
		if (m_combustionCount < 30)
		{
			m_combustionCount++;
		}
		else
		{
			m_pBoss->SetHp(m_pBoss->GetHp() - 5);
			m_pUIManager->CreateFlameDamageUI(5, m_pBoss->GetPos() + Math::Vector2(rand() % 60 - 30, 30));
			m_combustionCount = 0;
		}
		m_combustionTime -= 1.0f / 60.0f;
		if (m_combustionTime <= 0)
		{
			m_combustionTime = 0;
			m_combustionCount = 0;
			m_bCombustion = false;
		}
	}
	if (m_bSutan)//ÉXÉ^Éì
	{
		m_sutanTime -= 1.0f / 60.0f;
		if (m_sutanTime <= 0)
		{
			m_sutanTime = 0;
			m_bSutan = false;
		}
	}
	if (m_bSuppress)//ÉXÉLÉãïïàÛ
	{
		m_suppressTime -= 1.0f / 60.0f;
		if (m_suppressTime <= 0)
		{
			m_suppressTime = 0;
			m_bSuppress = false;
		}
	}
	if (m_bAtkUp)//çUåÇóÕè„è∏
	{
		m_atkUpTime -= 1.0f / 60.0f;
		if (m_atkUpTime <= 0)
		{
			m_atkUpTime = 0;
			m_atkUpP = 0;
			m_bAtkUp = false;
		}
	}
	if (m_bDefUp)//ñhå‰óÕè„è∏
	{
		m_defUpTime -= 1.0f / 60.0f;
		if (m_defUpTime <= 0)
		{
			m_defUpTime = 0;
			m_defUpP = 0;
			m_bDefUp = false;
		}
	}
	if (m_bAtkDown)//çUåÇóÕí·â∫
	{
		m_atkDownTime -= 1.0f / 60.0f;
		if (m_atkDownTime <= 0)
		{
			m_atkDownTime = 0;
			m_atkDownP = 0;
			m_bAtkDown = false;
		}
	}
	if (m_bDefDown)//ñhå‰óÕí·â∫
	{
		m_defDownTime -= 1.0f / 60.0f;
		if (m_defDownTime <= 0)
		{
			m_defDownTime = 0;
			m_defDownP = 0;
			m_bDefDown = false;
		}
	}
}

void C_Effect::EffectTest()
{
	if (GetAsyncKeyState('P') & 0x8000) {
		SetPoison(10);
	}
	if (GetAsyncKeyState('C') & 0x8000) {
		SetCombustion(10);
	}
}

void C_Effect::SetPoison(float a_time)
{
	m_bPoison = true; m_poisonTime = a_time; m_poisonMaxTime = a_time;
	if(m_pUIManager == nullptr || m_pPlayer == nullptr)return;
	m_pUIManager->AddPlayerStatusChip("Poison", m_poisonIconTex, &m_poisonMaxTime, &m_poisonTime);
}

void C_Effect::SetAtkUp(float a_time, int a_atkUp)
{
	m_bAtkUp = true;
	m_atkUpTime = a_time;
	m_atkUpP = a_atkUp;
}

void C_Effect::SetDefUp(float a_time, int a_defUp)
{
	m_bDefUp = true;
	m_defUpTime = a_time;
	m_defUpP = a_defUp;
}

void C_Effect::SetAtkDown(float a_time, int a_atkDown)
{
	m_bAtkDown = true;
	m_atkDownTime = a_time;
	m_atkDownP = a_atkDown;
}

void C_Effect::SetDefDown(float a_time, int a_defDown)
{
	m_bDefDown = true;
	m_defDownTime = a_time;
	m_defDownP = a_defDown;
}

