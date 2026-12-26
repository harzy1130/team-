#include "Ray.h"
#include "Hit/Hit.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"
#include"UI/UIManager.h"
#include"particle/particleManager.h"

void C_Ray::Init(C_Camera* a_pCamera, HitBase* a_pCollor, C_Hit* a_pHit, Math::Vector2 a_startPos, Math::Vector2 a_targetPos, const float a_maxRange, const float a_thickness, int a_lifeTime, float a_speed, RayOwner a_owner)
{
	std::string path = "Src/Projectile/Texture/";
	rayTex.Load(path + "EarthEdge.png");

	m_pos = a_startPos;
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_pCamera = a_pCamera;
	m_pColler = a_pCollor;
	m_pHit = a_pHit;
	ResetAlreadyHit();
	m_hitResetTimer = 0;
	m_maxRange = a_maxRange;
	m_thickness = a_thickness;
	m_lifeTimer = a_lifeTime;
	m_speed = a_speed;
	destDir = CalcDir(a_targetPos, a_startPos);
	m_hitRange = sqrt(m_maxRange * m_maxRange + (m_thickness / 2) * (m_thickness / 2));
	NewObbObjects({ cosf(destDir) * m_maxRange / 2,sinf(destDir) * m_maxRange / 2 }, m_maxRange / 2, m_thickness / 2, ToDegrees(destDir));

	m_owner = a_owner;
	m_particleColor = a_owner == RayOwner::Player ? Math::Color{ 1.0f, 0.5f, 0.0f, 1.0f } : Math::Color{ 0.2f, 0.7f, 1.0f, 1.0f };

	m_handle = PARTICLE.PublishHandle();
}

bool C_Ray::Update()
{
	if (!HitBoxUpdate()) m_bActive = false;
	if (!m_bActive) return false;
	return true;
}

bool C_Ray::HitBoxUpdate()
{
	if (m_lifeTimer <= 0)
	{
		PARTICLE.UpdateEmitterRequest(ParticleType::ray, m_handle, false, { 0,0 }, { 0,0 }, 0);
		return false;
	}
	m_lifeTimer--;
	m_drawMat = CalcDrawMatrix();
	PARTICLE.UpdateEmitterRequest(ParticleType::ray, m_handle, true, Math::Vector2{ (m_pos.x + cosf(destDir) * m_maxRange / 2),m_pos.y + sinf(destDir) * m_maxRange / 2 }, { 0,0 }, 0, ToDegrees(destDir), make_pair(m_maxRange / 1500, m_thickness / 200), &m_particleColor);
	m_hitResetTimer--;
	if (m_hitResetTimer <= 0)
	{
		ResetAlreadyHit();
		m_hitResetTimer = 30;
	}

	if (C_PlayerBase* pPlayer = dynamic_cast<C_PlayerBase*>(m_pColler))
	{
		m_pPlayer = pPlayer;
		m_pHit->BossHitCheck(this);
		m_pHit->EnemyHitCheck(this);
	}
	else
	{
		m_pHit->PlayerHitCheck(this);
	}
	return true;
}

void C_Ray::CheckRealtimePlayerHits(C_PlayerBase* player)
{
	if (!m_bActive || m_lifeTimer <= 0 || player == nullptr || !player->GetAFlg()
		|| m_pColler == player || m_pHit == nullptr) return;
	m_pHit->PlayerHitCheck(this);
}

void C_Ray::Draw()
{
	//DrawHitBox();
}

void C_Ray::Release()
{
	PARTICLE.UpdateEmitterRequest(ParticleType::ray, m_handle, false, { 0,0 }, { 0,0 }, 0);
}

void C_Ray::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(30, this, 0, { 2.0f * GetSign(m_speed), 0 }, 0, true);
}

void C_Ray::IfHitBoss(C_BossBase* a_pBoss)
{
	a_pBoss->TakeDamage(m_pPlayer->GetATK() * 0.35f, false, true);
	//m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(m_pPlayer->GetATK() * 0.35f, { (a_pBoss->GetPos().x + m_pos.x) * 0.5f, (a_pBoss->GetPos().y + m_pos.y) * 0.5f }, a_pBoss->GetLR() > 0, false);
}

void C_Ray::IfHitEnemy(EnemyBase* a_pEnemy)
{
	a_pEnemy->TakeDamage( m_pPlayer->GetATK() * 0.35f, a_pEnemy->GetDirection(),false, true);
	//m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(m_pPlayer->GetATK() * 0.35f, { (a_pEnemy->GetPos().x + m_pos.x) * 0.5f, (a_pEnemy->GetPos().y + m_pos.y) * 0.5f }, a_pEnemy->GetDirection() > 0, false);
}


float C_Ray::CalcDir(Math::Vector2 a_targetPos, Math::Vector2 a_startPos)
{
	Math::Vector2 diffVec = a_targetPos - a_startPos;
	diffVec.Normalize();
	float direction = atan2(diffVec.y, diffVec.x);
	return direction;
}
