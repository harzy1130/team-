#include "Bottle.h"
#include "Hit/Hit.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"
#include"UI/UIManager.h"
#include"Particle/ParticleManager.h"

C_Bottle::C_Bottle() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Bottle::Init(C_Camera* a_pCamera, HitBase* a_pColler, C_Hit* a_pHit, Math::Vector2 a_startPos, const float a_maxRange, int a_lifeTime, float a_gravity, float a_speed, float a_throwAngle, BottleOwner a_owner)
{
	std::string path = "Src/Projectile/Texture/";
	m_bottleTex.Load(path + "Bottle.png");
	if (LoadHitBox("Bottle"));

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
	m_gravity = a_gravity;
	landingPos = { 0,0 };
	m_throwAngle = a_throwAngle;
	m_vector = { m_speed * cosf(m_throwAngle),m_speed * sinf(m_throwAngle) };
	m_pos.y -= m_rect.bottom;
	m_startPos = m_pos;
	m_emitCnt = 0;
	m_owner = a_owner;
	m_particleColor = a_owner == BottleOwner::Player ? Math::Color{ 1.0f, 0.5f, 0.1f, 1.0f } : Math::Color{ 0.2f, 0.7f, 1.0f, 1.0f };

	m_handle = m_particle.PublishHandle();
}

bool C_Bottle::Update()
{
	if (!HitBoxUpdate()) m_bActive = false;
	if (!m_bActive) return false;
	return true;
}

void C_Bottle::CheckRealtimePlayerHits(C_PlayerBase* player)
{
	// 残っている地刺の絵だけでは判定しない。プレイヤー自身の波も除外する。
	if (!m_bActive || m_lifeTimer <= 0 || player == nullptr || !player->GetAFlg()
		|| m_pColler == player || m_pHit == nullptr) return;
	m_pHit->PlayerHitCheck(this);
}

void C_Bottle::Draw()
{
	DrawHitBox();
	//for (auto& particle : m_earthEdgeParticles)
	//{
	//	particle->Draw();
	//}
	if (landing)return;
	SHADER.m_spriteShader.SetMatrix(m_drawMatrix);
	SHADER.m_spriteShader.DrawTex(&m_bottleTex, Math::Rectangle(0, 0, 20, 40), 1.0f);

}

void C_Bottle::Release()
{
	m_particle.ResetBossParticle(m_handle);
}

void C_Bottle::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	if (!landing)return;
	a_pPlayer->TakeDamage(10, this, 0, { 2.0f * GetSign(m_speed), 0.5f }, 0);
}

void C_Bottle::IfHitBoss(C_BossBase* a_pBoss)
{
	if (!landing)return;
	a_pBoss->TakeDamage(5 + m_pPlayer->GetATK());
	m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(20 + m_pPlayer->GetATK(), { (a_pBoss->GetPos().x + m_pos.x) * 0.5f, (a_pBoss->GetPos().y + m_pos.y) * 0.5f }, a_pBoss->GetLR() > 0, false);
}

void C_Bottle::IfHitEnemy(EnemyBase* a_pEnemy)
{
	if (!landing)return;
	a_pEnemy->TakeDamage(5 + m_pPlayer->GetATK(), a_pEnemy->GetDirection());
	m_pPlayer->GetUIManagerClass()->CreateGearDamageUI(20 + m_pPlayer->GetATK(), { (a_pEnemy->GetPos().x + m_pos.x) * 0.5f, (a_pEnemy->GetPos().y + m_pos.y) * 0.5f }, a_pEnemy->GetDirection() > 0, false);
}

bool C_Bottle::HitBoxUpdate()
{
	if (m_lifeTimer <= 0)
	{
		m_particle.ResetBossParticle(m_handle);
		return false;
	}
	m_lifeTimer--;
	if (GetDist(m_startPos, m_pos) > m_maxRange) return false;

	if (!m_bHitRect.bottom && !landing)
	{
		m_move.y = m_vector.y;
		m_move.x = m_vector.x;
		m_angle += 10 * GetSign(m_speed);
	}
	else
	{

		m_angle = 0;
		landing = true;
		m_pos = { landingPos.x,landingPos.y - 10.0f };
		m_move = { 0,0 };

		m_particle.UpdateEmitterRequest(ParticleType::puddle, m_handle, true, m_pos, { 0,0 }, 0, 0, make_pair(1.0f, 1.0f), &m_particleColor);
	}

	m_vector.y -= m_gravity;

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

	m_drawMatrix = CalcDrawMatrix();
	m_pHit->MapHitCheck(this);
	if (!landing)landingPos = m_pos;
	m_pos += m_move;


	m_hitResetTimer--;
	if (m_hitResetTimer <= 0)
	{
		ResetAlreadyHit();
		m_hitResetTimer = 30;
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
