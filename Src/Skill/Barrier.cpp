#include "Barrier.h"
#include "Player/PlayerBase.h"
#include "Enemy/EnemyBase.h"
#include "Boss/BossBase.h"
#include "UI/UIManager.h"
#include"Particle/ParticleManager.h"

C_Barrier::C_Barrier() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Barrier::Init(HitBase* a_pParent, C_Hit* a_pHit, C_UIManager* a_pUIManager, float a_radius, float a_barrierNum, BarrierOwner a_owner)
{
	m_pParent = a_pParent;
	m_owner = a_owner;
	m_particleColor = a_owner == BarrierOwner::Player ? Math::Color{ 1.0f, 0.5f, 0.1f, 0.5f } : Math::Color{ 0.2f,0.3f,1.0f,0.5f };
	m_pHit = a_pHit;
	m_pUIManager = a_pUIManager;
	m_radius = a_radius;
	m_barrierNum = a_barrierNum;
	m_barrierCount = 0;
	m_pCamera = a_pParent->GetCameraClass();
	m_tex.Load("Src/Skill/Texture/bubble.png");
	NewCircleObjects({ 0,0 }, m_radius);

	m_handle = m_particle.PublishHandle();
}

void C_Barrier::Release()
{
	m_barrierCount = 0;
	m_particle.ClearByHandle(m_handle);
}

void C_Barrier::Update()
{
	m_pos = m_pParent->GetPos();
}

void C_Barrier::Draw()
{
	if (m_barrierCount == 0)return;
	m_scale = { m_radius / 30.0f, m_radius / 30.0f };
	m_mat = CalcDrawMatrix();
	Math::Color color = { 0.2f,0.3f,1.0f,0.5f };
	if (C_PlayerBase* pPlayer = dynamic_cast<C_PlayerBase*>(m_pParent))
		color = { 1.0f, 0.5f, 0.1f, 0.4f };
	D3D.SetBlendState(BlendMode::Add);
	DrawTexFromTex(&m_tex, m_mat, color);
	D3D.SetBlendState(BlendMode::Alpha);
	DrawHitBox();
}

void C_Barrier::Active()
{
	if (m_barrierCount != 0)return;
	m_particle.UpdateEmitterRequest(ParticleType::bubblePop, m_handle, false, m_pos, { 0,0 }, 0);
	m_barrierCount = m_barrierNum;
}

bool C_Barrier::IsActive()
{
	if (m_barrierCount >= 1)return true;
	return false;
}

bool  C_Barrier::TryBlockHit()
{
	if (m_barrierCount == 0)return false;
	else
	{
		m_barrierCount--;
		if (m_barrierCount == 0)m_particle.UpdateEmitterRequest(ParticleType::bubblePop, m_handle, true, m_pos, { 0,0 }, 0, 0, { m_radius / 30.0f ,m_radius / 30.0f }, &m_particleColor);
		return true;
	}
}
