#include "Earthquake.h"
#include "Hit/Hit.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"
#include"UI/UIManager.h"
#include"Particle/ParticleManager.h"

C_Earthquake::C_Earthquake() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Earthquake::Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_speed)
{
	std::string path = "Src/Projectile/Texture/";
	m_earthEdgeTex.Load(path + "EarthEdge.png");
	m_pos = a_startPos;
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_scale = { 1,1 };
	m_pCamera = a_pCamera;
	m_pColler = a_pColler;
	m_pHit = a_pHit;
	ResetHitRect();
	m_hitResetTimer = 0;
	m_shakeTimer = 0;
	m_maxRange = a_maxRange;
	m_lifeTimer = a_lifeTime;
	m_speed = a_speed;
	m_hitRange = CHIP_RADIUS;
	m_rect = CreateRect(2, CHIP_RADIUS);
	m_pos.y -= m_rect.bottom;
	m_startPos = m_pos;
	m_emitCnt = 0;
	NewCircleObjects({ 0,0 }, CHIP_RADIUS);

	m_handle = m_particle.PublishHandle();
}

bool C_Earthquake::HitBoxUpdate()
{
	if (m_lifeTimer <= 0)return false;
	m_lifeTimer--;
	if (GetDist(m_startPos, m_pos) > m_maxRange) return false;
	m_move.y = -CHIP_SIZE;
	m_move.x = m_speed;
	bool directionCheck = m_speed >= 0 ? m_bHitRect.right : m_bHitRect.left;
	if (directionCheck)
	{
		m_pos.y += CHIP_SIZE;
		m_move.y = 0;
		m_move.x = GetSign(m_speed);
		m_wallCnt++;
		m_fallCnt = 0;
		if (m_wallCnt > 1)return false;
	}
	else
	{
		m_wallCnt = 0;
	}
	if (!m_bHitRect.bottom && m_move.y < 0)
	{
		m_fallCnt++;
		if (m_fallCnt > 1)return false;
	}
	else
	{
		m_fallCnt = 0;
	}
	if (m_dbg)
	{
		m_move.x = 0;
		m_move.y = 0;
		if (GetAsyncKeyState('J'))
		{
			m_move.x = -5;
		}
		if (GetAsyncKeyState('L'))
		{
			m_move.x = 5;
		}
		if (GetAsyncKeyState('I'))
		{
			m_move.y = 5;
		}
		if (GetAsyncKeyState('K'))
		{
			m_move.y = -CHIP_SIZE * 2;
		}
		if (GetAsyncKeyState('O'))
		{
			m_dbg = false;
		}
	}

	float startX = m_pos.x;
	m_drawMatrix = CalcDrawMatrix();
	m_pHit->MapHitCheck(this);
	m_pos += m_move;

	m_emitCnt += fabsf(m_pos.x - startX);


	if (m_emitCnt >= m_emitInterval)
	{
		m_emitCnt -= m_emitInterval;
		float gap = fabsf(m_pos.x - startX) - m_emitCnt;
		m_particle.UpdateEmitterRequest(ParticleType::earthquakeRock, m_handle, false, { 0,0 }, { 0,0 }, 0.0f);
		EmitParticle({ m_pos.x + gap * GetSign(m_speed), m_pos.y + m_rect.bottom });
		m_pCamera->Shake(3, 5);
	}


	m_hitResetTimer--;
	if (m_hitResetTimer <= 0)
	{
		ResetAlreadyHit();
		m_hitResetTimer = 60;
	}

	m_shakeTimer--;
	if (m_shakeTimer <= 0 && m_bHitRect.bottom)
	{

		m_shakeTimer = 20;
	}

	if (C_PlayerBase* pPlayer = dynamic_cast<C_PlayerBase*>(m_pColler))
	{
		m_pPlayer = pPlayer;
		m_pHit->BossHitCheck(this);
		m_pHit->EnemyHitCheck(this);
	}
	else {
		m_pHit->PlayerHitCheck(this);
	}
	return true;
}

void C_Earthquake::EmitParticle(Math::Vector2 a_pos)
{
	unique_ptr<C_EarthEdgeParticle> particle = std::make_unique<C_EarthEdgeParticle>();
	particle->Init(&m_earthEdgeTex, m_pCamera, a_pos, GetSign(m_speed));
	float dir = 45.0f;
	if (GetSign(m_speed) == -1)dir = 135.0f;
	m_particle.UpdateEmitterRequest(ParticleType::earthquakeRock, m_handle, true, { a_pos.x,a_pos.y + 30.0f }, { 0,0 }, dir);
	m_earthEdgeParticles.push_back(std::move(particle));
}

bool C_Earthquake::Update()
{
	if (!HitBoxUpdate()) m_bActive = false;
	for (auto itr = m_earthEdgeParticles.begin(); itr != m_earthEdgeParticles.end();)
	{
		if (!(*itr)->Update())
		{
			itr = m_earthEdgeParticles.erase(itr);
		}
		else
		{
			itr++;
		}
	}
	if (!m_bActive && m_earthEdgeParticles.empty()) return false;
	return true;
}

void C_Earthquake::Draw()
{
	for (auto& particle : m_earthEdgeParticles)
	{
		particle->Draw();
	}
}

void C_Earthquake::Release()
{
	for (auto& particle : m_earthEdgeParticles)
	{
		particle->Release();
	}
	m_earthEdgeParticles.clear();
}

void C_Earthquake::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(10, this, 0, { 2.0f * GetSign(m_speed), 0.5f }, m_knockBackPower);
}

void C_Earthquake::IfHitBoss(C_BossBase* a_pBoss)
{
	a_pBoss->TakeDamage(10 + m_pPlayer->GetATK());
	m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(10 + m_pPlayer->GetATK(), { (a_pBoss->GetPos().x + m_pos.x) * 0.5f, (a_pBoss->GetPos().y + m_pos.y) * 0.5f }, a_pBoss->GetLR() > 0, false);
}

void C_Earthquake::IfHitEnemy(EnemyBase* a_pEnemy)
{
	a_pEnemy->TakeDamage(10 + m_pPlayer->GetATK(), a_pEnemy->GetDirection());
	m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(10 + m_pPlayer->GetATK(), { (a_pEnemy->GetPos().x + m_pos.x) * 0.5f, (a_pEnemy->GetPos().y + m_pos.y) * 0.5f }, a_pEnemy->GetDirection() > 0, false);
}

void C_Earthquake::CheckRealtimePlayerHits(C_PlayerBase* player)
{
	// 残っている地刺の絵だけでは判定しない。プレイヤー自身の波も除外する。
	if (!m_bActive || m_lifeTimer <= 0 || player == nullptr || !player->GetAFlg()
		|| m_pColler == player || m_pHit == nullptr) return;
	m_pHit->PlayerHitCheck(this);
}
