#include "Boss5.h"
#include"Particle/ParticleManager.h"

C_Boss5::C_Boss5() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Boss5::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager);
	m_hp = 1000;
	m_maxHp = 1000;
	m_atk = m_baseAtk;
	m_texture.Load(BOSS_TEX_PATH + "Leo.png");
	m_size = 1.0f;
	m_scale = { m_size, m_size };
	m_sunFireAuraTick = m_baseTickRate;
	m_sunFireAura.Init(this, m_pHit, m_pUIManager, 300.0f, 1, m_sunFireAuraTick);
	m_sunFireAura.SetCameraClass(m_pCamera);
	m_normalAttack.Init(m_pHit, this, m_atk, CHIP_SIZE, { CHIP_SIZE * 3,0 });
	m_normalAttack.SetCameraClass(m_pCamera);
	if (LoadHitBox("Leo"));
	MatrixUpdate();
	StartWalk();
}

void C_Boss5::Release()
{
	C_BossBase::Release();
}

void C_Boss5::Update()
{
	m_moveCnt--;
	if (m_moveCnt <= 0)m_moveCnt = 0;
	if (!m_bAlive)
	{
		m_particle.ResetBossParticle(m_handle);
		m_sunFireAura.Release();
		return;
	}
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
	MapCollision();
	SunFireAuraUpdate();
	ConquerorUpdate();
}

void C_Boss5::Move()
{
	Walk();
	NormalAttack();
}

void C_Boss5::StartWalk()
{
	m_moveState = State::walk;
	m_moveCnt = 60;
}

void C_Boss5::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr, m_size };
	if(m_attackRange >= Math::Vector2::Distance(m_pPlayer->GetPos(), m_pos))
	{
		if(m_moveCnt <= 0)StartNormalAttack();
		return;
	}
	m_move.x = m_moveSpeed / 2 * m_lr;
}

void C_Boss5::StartNormalAttack()
{
	m_moveState = State::normalAttack;
	m_moveCnt = 30;
	m_normalAttack.ResetAlreadyHit();
	ResetAlreadyHit();
}

void C_Boss5::NormalAttack()
{
	if (m_moveState != State::normalAttack)return;
	if (m_moveCnt >= 20)return;
	bool normalAttackHit = m_normalAttack.Update(true, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);
	if (m_pHit->PlayerHitCheck(this)||normalAttackHit){m_conqueror++; m_conquerorTimer = 180;}
	if(m_moveCnt <= 0) StartWalk();
}

void C_Boss5::ConquerorUpdate()
{
	if(m_conqueror > 0)
	{
		m_conquerorTimer--;
		if(m_conquerorTimer <= 0)
		{
			m_conqueror--;
			m_conquerorTimer = 30;
		}
	}
	if (m_conqueror > 12)m_conqueror = 12;
	m_atk = m_conqueror >= 12 ? m_baseAtk * (m_conqueror * 0.1f + 2) : m_baseAtk * (m_conqueror * 0.1f + 1);
}

void C_Boss5::SunFireAuraUpdate()
{
	bool timing = m_sunFireAura.IsHitTiming();
	if ( m_sunFireAura.Update())
	{
		m_sunFireAuraTick--;
		m_sunFireAuraTick = std::max(m_sunFireAuraTick, 10);
		m_sunFireAura.SetResetCnt(m_sunFireAuraTick);
		m_tickResetTimer = 180;
	}
	else
	{
		m_tickResetTimer--;
		if(m_tickResetTimer <= 0)
		{
			m_sunFireAuraTick++;
			m_sunFireAuraTick = std::min((float)m_sunFireAuraTick, m_baseTickRate);
		}
	}
	m_sunFireAura.SetTick(m_sunFireAuraTick);
}

void C_Boss5::Draw()
{
	if (!m_bAlive)return;
	m_sunFireAura.Draw();
	C_BossBase::Draw();
	DrawHitBox();
	if(m_moveState == State::normalAttack)m_normalAttack.Draw();
}

void C_Boss5::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);

}



