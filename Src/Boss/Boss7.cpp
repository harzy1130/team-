#include "Boss7.h"
#include "Enemy/EnemyManager.h"
#include"Particle/ParticleManager.h"

C_Boss7::C_Boss7(EnemyManager* a_pEnemyManager)
{
	m_pEnemyManager = a_pEnemyManager;
}

void C_Boss7::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, Math::Vector2 a_spawnPos)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager,a_spawnPos);
	m_summonGroup = std::make_shared<BossSummonGroup>();
	m_hp = 1000;
	m_maxHp = 1000;
	m_atk = m_baseAtk;
	m_texture.Load(BOSS_TEX_PATH + "Aries.png");
	m_size = 1.0f;
	m_scale = { m_size, m_size };
	m_normalAttack.Init(m_pHit, this, m_atk, CHIP_SIZE, { CHIP_SIZE * 2, -CHIP_SIZE });
	m_normalAttack.SetCameraClass(m_pCamera);
	if (LoadHitBox("Aries"));
	MatrixUpdate();
	StartWalk();
	m_defaultGapY = m_gap.y;
}

void C_Boss7::OnDeath()
{
	if (m_pEnemyManager && m_summonGroup)
		m_pEnemyManager->KillSummonedSheep(*m_summonGroup);
	m_summonGroup.reset();
}

void C_Boss7::Release()
{
	m_summonGroup.reset();
	C_BossBase::Release();
	for (auto& wool : m_wools)
	{
		if (wool) wool->Release();
		wool.reset();
	}
	m_wools.clear();
}

void C_Boss7::Update()
{
	m_moveCnt--;
	if (m_moveCnt <= 0)m_moveCnt = 0;
	if (!m_bAlive)
	{
		PARTICLE.ResetBossParticle(m_handle);
		return;
	}

	C_BossBase::Update();
	if (m_invincibleFrames > 0) --m_invincibleFrames;
	Move();
	Gravity();
	//デバッグ用
	//m_pos = { 400, 0 };
	//m_move = { 0, 0 };
	//if (GetAsyncKeyState('J')) 
	//{
	//	m_move.x = -5;
	//}
	//if (GetAsyncKeyState('I'))
	//{
	//	m_move.y = 5;
	//}
	//if(GetAsyncKeyState('L'))
	//{
	//	m_move.x = 5;
	//}
	//if(GetAsyncKeyState('K'))
	//{
	//	m_move.y = -5;
	//}
	//if(GetAsyncKeyState('U'))
	//{
	//	m_angle += 1;
	//}
	//if(GetAsyncKeyState('O'))
	//{
	//	m_angle -= 1;
	//}
	//
	if (m_angle > 360)m_angle -= 360;
	WoolUpdate();
	MapCollision();
	
}

void C_Boss7::Move()
{
	Walk();
	NormalAttack();
	BounceAttack();
	SpawnEnemy();
}

void C_Boss7::StartWalk()
{
	m_moveState = State::walk;
	m_moveCnt = 60;
}

void C_Boss7::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr, m_size };
	if (m_moveCnt <= 0 && m_bounceAttackCD <= 0) { StartBounceAttack();return; }
	if (m_moveCnt <= 0 && m_spawnCD <= 0) { StartSpawnEnemy();return; }
	if (m_attackRange >= Math::Vector2::Distance(m_pPlayer->GetPos(), m_pos))
	{
		if (m_moveCnt <= 0)StartNormalAttack();
		return;
	}
	m_move.x = m_moveSpeed / 2 * m_lr;
}

void C_Boss7::StartSpawnEnemy()
{
	m_moveState = State::spawnEnemy;
	m_moveCnt = 120;
	m_spawnEnemyCnt = rand() % 2 + 2;
}

void C_Boss7::SpawnEnemy()
{
	m_spawnCD--;
	if(m_spawnCD <= 0) m_spawnCD = 0;

	if (m_moveState != State::spawnEnemy)return;
	if (m_moveCnt == 60)
	{
		if(m_spawnEnemyCnt > 0)
		{
			SpawnWool(rand() % 60 + (m_lr < 0 ? 30 : 90));
			m_spawnEnemyCnt--;
			m_moveCnt += 20;
		}
	}
	if (m_moveCnt <= 0) 
	{
		StartWalk();
		m_spawnCD = 300;
	}
	
}

void C_Boss7::StartBounceAttack()
{
	m_moveState = State::bounceAttack;
	m_bounceAttackCnt = rand() % 2 + 3;
	m_moveCnt = 30;
	m_bounceDeray = 10;
}

void C_Boss7::BounceAttack()
{
	m_bounceAttackCD--;
	if(m_bounceAttackCD <= 0)m_bounceAttackCD = 0;
	if(m_moveState != State::bounceAttack)return;
	if(m_moveCnt <= 0)
	{
		if (m_bHitRect.bottom)
		{
			m_bounceDeray--;
			float sinCurve = fabsf(cosf(ToRadians(m_bounceDeray * (180 / 20)))) * 0.4f;
			m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
			m_scale = { m_size * m_lr, 0.6f + sinCurve };
			m_gap.y = m_defaultGapY + (m_texture.GetInfo().Height * (0.6f + sinCurve) / 2) - (m_texture.GetInfo().Height / 2);
			if(m_bounceDeray <= 0)
			{
				m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
				m_move.y = 16 + 2 * m_bounceAttackCnt;
				m_bounceXSpeed = m_moveSpeed * m_lr * 2;
				m_bounceAttackCnt--;
				SpawnWool(rand() % 60 + (m_lr < 0 ? 30 : 90));
				m_bounceDeray = 20;
				ResetAlreadyHit();
			}
		}
		else
		{
			m_move.y += 0.5f;
			m_move.x = m_bounceXSpeed;
		}
	}
	if(m_bounceAttackCnt <= 0)
	{
		StartWalk();
		m_bounceAttackCD = 480;
	}
	m_pHit->PlayerHitCheck(this);
}

void C_Boss7::StartNormalAttack()
{
	m_moveState = State::normalAttack;
	m_moveCnt = 20;
	m_normalAttack.ResetAlreadyHit();
	SpawnWool(rand() % 60 + (m_lr < 0 ? 30 : 90));
	ResetAlreadyHit();
}

void C_Boss7::NormalAttack()
{
	if (m_moveState != State::normalAttack)return;
	m_normalAttack.Update(false, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);
	m_pHit->PlayerHitCheck(this);
	if (m_moveCnt <= 0) StartWalk();
}

void C_Boss7::WoolUpdate()
{
	for (auto itr = m_wools.begin(); itr != m_wools.end();)
	{
		if (*itr == nullptr || !(*itr)->Update(m_summonGroup))
		{
			itr = m_wools.erase(itr);
		}
		else
		{
			++itr;
		}
	}
}

void C_Boss7::SpawnWool(float a_deg)
{
	unique_ptr<C_Wool> wool = std::make_unique<C_Wool>();
	wool->Init(m_pHit, m_pCamera, this, m_pUIManager, m_pos.x, m_pos.y, 3000, a_deg);
	m_wools.push_back(std::move(wool));
}

void C_Boss7::Draw()
{
	if (!m_bAlive)return;
	C_BossBase::Draw();
	DrawHitBox();
	if (m_moveState == State::normalAttack)m_normalAttack.Draw();
	for (auto& wool : m_wools)
	{
		if (wool) wool->Draw();
	}
}

float C_Boss7::TakeDamage(int a_damage, bool m_bIsCritical, bool m_bIsGearDamage)
{
	int damage = min(a_damage, 50);
	//m_pUIManager->CreateDamageUI(damage - a_damage, { m_pos.x, m_pos.y - 100 }, m_lr > 0, false);
	return C_BossBase::TakeDamage(damage, m_bIsCritical, m_bIsGearDamage);
}

void C_Boss7::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);

}



