#include "Fly.h"

void C_Fly::Init(C_PlayerBase* a_pPlayer)
{
	m_pPlayer = a_pPlayer;
	SetCameraClass(m_pPlayer->GetCameraClass());
	SetHitClass(m_pPlayer->GetHitClass());
	TEXTURE_LOADER.LoadTexture(m_pFlyTex, "Fly", "Src/Player/Gear/ArmoryTexture/gear23.png");
	m_state = FlyState::Idle;
}

FlyResult C_Fly::Update()
{
	m_move = { 0, 0};
	Idle();
	Attack();
	m_pos += m_move;
	return FlyResult::None;
}

void C_Fly::Draw()
{
	CalcDrawMatrix();
	DrawTexFromTex(m_pFlyTex, m_draw, 0.5f);
}

void C_Fly::SetTarget(HitBase* a_pTarget)
{
	if(a_pTarget == nullptr)return;
	m_pTarget = a_pTarget;
	m_state = FlyState::Attack; 
}

void C_Fly::Idle()
{
	if (m_state != FlyState::Idle)return;
	m_pos = m_pPlayer->GetPos() + Math::Vector2(0, 50);
}

void C_Fly::Attack()
{
	if(m_state != FlyState::Attack)return;
	if (m_pTarget == nullptr || !m_pHit->CheckHitBaseExist(m_pTarget))
	{
		m_state = FlyState::Idle;
		return;
	}
	Math::Vector2 vec = (m_pTarget->GetPos() - m_pos);
	vec.Normalize();
	m_move = vec * 10;
}
