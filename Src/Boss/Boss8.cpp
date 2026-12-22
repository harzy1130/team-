#include "Boss8.h"

void C_Boss8::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager);
	m_texture.Load(BOSS_TEX_PATH + "Taurus.png");
	m_size = 1.0f;
	m_scale = { m_size,m_size };
	if (LoadHitBox("Taurus"));
	m_maxHp = 1200;
	m_hp = m_maxHp;
	m_atk = 35;
	m_moveSpeed = 2.0f;
	m_moveState = State::walk;
	m_moveCnt = 0;
	m_useCnt = 0;
	m_chargeCD = 0;
	m_rayCD = 0;
	MatrixUpdate();
	StartWalk();
}

void C_Boss8::Release()
{
	C_BossBase::Release();
}

void C_Boss8::Update()
{
	if (!m_bAlive)return;
	if (m_invincibleFrames > 0)--m_invincibleFrames;
	Move();
	Gravity();

	MapCollision();
}

void C_Boss8::Move()
{
	Walk();
	Charge();
	//Ray();
	Tired();
	m_move.x += m_skillMove.x * m_lr;
}

void C_Boss8::Draw()
{
	DrawHitBox();
	C_BossBase::Draw();
}

void C_Boss8::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, { 5.0f * m_lr, 0.5f }, 10);
}

void C_Boss8::RayUpdate()
{
}

void C_Boss8::CauseRay()
{
}

void C_Boss8::StartWalk()
{
	m_moveState = State::walk;
	m_moveCnt = 60;
}

void C_Boss8::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr,m_size };
	m_moveCnt--;
	if (m_moveCnt < 0)m_moveCnt = 0;

	bool chargeDist = m_chargeRange > GetDist(m_pos, m_pPlayer->GetPos());

	if (m_moveCnt <= 0 && m_useCnt >= 5)StartRay();
	if (m_moveCnt <= 0 && chargeDist)StartCharge();

	m_move.x = m_moveSpeed / 2 * m_lr;
}

void C_Boss8::StartCharge()
{
	m_moveState = State::charge;
	ResetAlreadyHit();
	m_moveCnt = 10;
	m_skillMove.x = 30;
}

void C_Boss8::Charge()
{
	if (m_moveState != State::charge)return;
	m_pHit->PlayerHitCheck(this);
	m_skillMove.x *= 0.99f;
	m_moveCnt--;
	if (m_moveCnt < 0)
	{
		m_skillMove = { 0,0 };
		m_useCnt++;
		StartTired();
	}
}

void C_Boss8::StartRay()
{
	if (m_rayCD > 0)return;
	m_moveState = State::ray;
	m_moveCnt = 60;
	m_rayCD = 600;
}

void C_Boss8::Ray()
{
	m_rayCD--;
	if (m_rayCD < 0)m_rayCD = 0;
	if (m_moveState != State::ray)return;
	m_moveCnt--;

	if (m_moveCnt < 0)
	{
		StartTired();
	}
}

void C_Boss8::StartTired(int a_tiredTime)
{
	m_moveState = State::tired;
	m_skillMove = { 0,0 };
	m_moveCnt = a_tiredTime;
}

void C_Boss8::Tired()
{
	if (m_moveState != State::tired)return;
	m_moveCnt--;
	if (m_moveCnt < 0)
	{
		StartWalk();
	}
}
