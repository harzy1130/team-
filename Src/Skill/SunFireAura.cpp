#include "SunFireAura.h"
#include "Player/PlayerBase.h"
#include"Particle/ParticleManager.h"

C_SunFireAura::C_SunFireAura() :m_particle(C_ParticleManager::GetInstance()) {}

void C_SunFireAura::Init(HitBase* a_pParent, C_Hit* a_pHit, float a_radius, float a_damage, int a_tick)
{
	m_pParent = a_pParent;
	m_pHit = a_pHit;
	m_radius = a_radius;
	m_hitRange = a_radius;
	m_damage = a_damage;
	m_tick = a_tick;
	m_resetCnt = 0;
	m_tex.Load("Src/Skill/Texture/SunFireAura.png");
	NewCircleObjects({ 0,0 }, m_radius);
	m_handle = m_particle.PublishHandle();
}

void C_SunFireAura::Release()
{
	m_particle.UpdateEmitterRequest(ParticleType::sunfireAura, m_handle, false, m_pos, { 0,0 }, 0);
	m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraMiddle, m_handle, false, m_pos, { 0,0 }, 0);
	m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraHigh, m_handle, false, m_pos, { 0,0 }, 0);
}

bool C_SunFireAura::Update()
{
	m_pos = m_pParent->GetPos();

	if (m_tick <= 60 && m_tick >= 41)
	{
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAura, m_handle, true, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraMiddle, m_handle, false, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraHigh, m_handle, false, m_pos, { 0,0 }, 0);
	}
	else if (m_tick <= 40 && m_tick >= 21)
	{
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAura, m_handle, false, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraMiddle, m_handle, true, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraHigh, m_handle, false, m_pos, { 0,0 }, 0);
	}
	else if (m_tick <= 20 && m_tick >= 10)
	{
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAura, m_handle, false, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraMiddle, m_handle, false, m_pos, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(ParticleType::sunfireAuraHigh, m_handle, true, m_pos, { 0,0 }, 0);
	}


	m_angle -= 0.2f + (1 - m_tick / 60.0f);
	if (m_angle < 0) m_angle += 360;
	if (m_angle >= 360) m_angle -= 360;
	if (m_resetCnt <= 0)
	{
		ResetAlreadyHit();
		m_resetCnt = m_tick;
	}
	else m_resetCnt--;
	return m_pHit->PlayerHitCheck(this);
}

void C_SunFireAura::Draw()
{
	m_scale = { m_radius / 225.0f, m_radius / 225.0f };
	m_mat = CalcDrawMatrix();
	D3D.SetBlendState(BlendMode::Add);
	DrawTexFromTex(&m_tex, m_mat, { 0.3, 0.4, 0.8,1.0 });
	D3D.SetBlendState(BlendMode::Alpha);
	//DrawHitBox();
}

void C_SunFireAura::SetSize(float a_radius)
{
	if (a_radius > 0 && a_radius != m_radius)
	{
		m_radius = a_radius;
		m_hitRange = a_radius;
		m_scale = { m_radius / 225.0f, m_radius / 225.0f };
		NewCircleObjects({ 0,0 }, m_radius);
	}
}

void C_SunFireAura::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_damage, this, 0, { 0,0 }, 0, true);
}

void C_SunFireAura::IfHitEnemy(EnemyBase* a_pEnemy)
{
}

void C_SunFireAura::IfHitBoss(C_BossBase* a_pBoss)
{
}
