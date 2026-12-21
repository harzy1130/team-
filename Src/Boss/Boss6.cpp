#include "Boss6.h"
#include"Particle/ParticleManager.h"

C_Boss6::C_Boss6() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Boss6::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager);
	m_hp = 1000;
	m_maxHp = 1000;
	m_atk = m_baseAtk;
	m_texture.Load(BOSS_TEX_PATH + "Cancer.png");
	m_moveSpeed = 6.5f;
	m_moveCnt = 0;
	m_useCnt = 0;
	m_size = 1.0f;
	m_backStep = 1;
	m_scale = { m_size, m_size };
	m_normalAttack.Init(m_pHit, this, m_atk, 100, { CHIP_SIZE * 3,0 });
	m_normalAttack.SetCameraClass(m_pCamera);
	m_barrier.Init(this, m_pHit, m_pUIManager, 150.0f, 3);
	m_barrier.SetCameraClass(m_pCamera);
	if (LoadHitBox("Cancer"));
	MatrixUpdate();
	StartWalk();
}

void C_Boss6::Release()
{
	C_BossBase::Release();
}

void C_Boss6::Update()
{
	m_moveCnt--;
	if (m_moveCnt <= 0)m_moveCnt = 0;
	if (!m_bAlive)
	{
		m_particle.ResetBossParticle(m_handle);
		return;
	}
	if (m_invincibleFrames > 0) --m_invincibleFrames;
	Move();
	Gravity();
	//デバッグ用
	//m_pos = { 400, 0 };
	//m_move = { 0, 0 };
	if (GetAsyncKeyState('J'))
	{
		m_move.x = -5;
	}
	if (GetAsyncKeyState('I'))
	{
		m_move.y = 5;
	}
	if (GetAsyncKeyState('L'))
	{
		m_move.x = 5;
	}
	if (GetAsyncKeyState('K'))
	{
		m_move.y = -5;
	}
	if (GetAsyncKeyState('U'))
	{
		m_angle += 1;
	}
	if (GetAsyncKeyState('O'))
	{
		m_angle -= 1;
	}

	if (m_angle > 360)m_angle -= 360;
	m_barrier.Update();
	MapCollision();
}

void C_Boss6::Move()
{
	Walk();
	NormalAttack();
	Barrier();
}

void C_Boss6::StartWalk()
{
	m_moveState = State::walk;
	m_moveCnt = 60;
}

void C_Boss6::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr, m_size };

	bool attackDist = m_attackRange > GetDist(m_pos, m_pPlayer->GetPos());

	if (m_leaveRange * 0.65 > GetDist(m_pos, m_pPlayer->GetPos()) && m_backStep >= 1)
	{
		m_backStep = -1;
	}

	if (m_leaveRange * 1.5 < GetDist(m_pos, m_pPlayer->GetPos()) && m_backStep < 1)
	{
		if (!m_barrier.IsActive())m_useCnt++;
		if (m_useCnt >= 3)startBarrier();
		m_backStep = 1;
	}

	if (m_moveCnt <= 0 && attackDist)StartNormalAttack();

	m_rawMove.x += m_moveSpeed * (m_lr * m_backStep);
	m_rawMove.x = Clamp(m_rawMove.x, m_moveSpeed * fabsf(m_backStep), -m_moveSpeed * fabsf(m_backStep));

	m_move += m_rawMove;
}

void C_Boss6::StartNormalAttack()
{
	m_moveState = State::normalAttack;
	m_moveCnt = 20;
	m_normalAttack.ResetAlreadyHit();
	ResetAlreadyHit();
}

void C_Boss6::NormalAttack()
{
	if (m_moveState != State::normalAttack)return;
	bool normalAttackHit = m_normalAttack.Update(true, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);
	if (m_moveCnt <= 0) StartWalk();
}

void C_Boss6::startBarrier()
{
	if (m_barrier.IsActive())
	{
		m_useCnt = 0;
		StartWalk();
		return;
	}
	m_moveState = State::barrier;
	m_barrier.Active();
	m_moveCnt = 30;
	m_useCnt = 0;
}

void C_Boss6::Barrier()
{
	if (m_moveState != State::barrier)return;
	if (m_moveCnt <= 0)StartWalk();
}

void C_Boss6::Draw()
{
	if (!m_bAlive)return;
	m_barrier.Draw();
	C_BossBase::Draw();
	DrawHitBox();
	if (m_moveState == State::normalAttack)m_normalAttack.Draw();
}

void C_Boss6::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, { static_cast<float>(GetSign(m_pPlayer->GetPos().x - m_pos.x)), 0.25f }, 10);
}

bool C_Boss6::TryBlockIncomingHit()
{
	return m_barrier.TryBlockHit();
}
