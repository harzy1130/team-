#include "Sword.h"
#include "SE/SE.h"
#include "Player1.h"
#include"Boss/BossBase.h"
#include"Enemy/EnemyBase.h"
#include"UI/UIManager.h"

void C_Sword::Init(C_Player1* a_player, C_Hit* a_pHit, C_Camera* a_pCamera, C_UIManager* a_pUIManager)
{
	m_gap = { 50,0 };
	SetPlayer(a_player);
	SetHitClass(a_pHit);
	SetCamera(a_pCamera);
	SetUIManagerClass(a_pUIManager);
	m_hitRange = 60;
}

void C_Sword::Update()
{
	m_gap.x =70 * m_pPlayer->GetDirection();
	m_pos = m_pPlayer->GetPos();
	m_pos += m_gap;
	m_draw = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
	const bool startedSwing = m_pPlayer->GetAtkFlg() && !m_bAtkHit;
	if (startedSwing)
	{
		// 攻撃時の処理
		SE.PlayAttackSword();
		ResetAlreadyHit();
		m_hitRange = 60;
		NewCircleObjects({0,0}, 50.0f);
		m_bAtkHit = true;
	}
	else if(m_pPlayer->GetAtkFlg() == false)
	{
		DeleteCircleObjects(GetCircleObjectsCount()-1);
		m_bAtkHit = false;
		m_hitRange = 0;
		
	}
	if(m_bAtkHit)
	{
		m_pHit->BossHitCheck(this);
		m_pHit->EnemyHitCheck(this);
		
	}
	// 通常攻撃の開始時に一度だけ通知する。空振りでも発動する。
	if (startedSwing)
	{
		for (int slot = 0; slot < PLAYER_GEAR_NUM; ++slot)
		{
			const auto& gear = *m_pPlayer->GetGear(slot);
			if (gear) gear->OnAttackGear(m_pPlayer, *this);
		}
	}
	if (!m_bossHits.empty()) ResolveBossHits();
	MatrixUpdate();
}

void C_Sword::MatrixUpdate()
{
	m_AtkTransMat = Math::Matrix::CreateTranslation(
		m_draw.x, m_draw.y, 0);
	m_AtkScaleMat = Math::Matrix::CreateScale(m_pPlayer->GetScaleX()*0.8, m_scale.y*2.5, 1);
	m_AtkMat = m_AtkScaleMat * m_AtkTransMat;
}

void C_Sword::Draw(KdTexture* a_pTex)
{
	if (!m_bAtkHit)return;
	DrawHitBox();
	//SHADER.m_spriteShader.SetMatrix(m_AtkMat);
	//SHADER.m_spriteShader.DrawTex(
	//	a_pTex, Math::Rectangle(0, 0, 64, 64), 1.0f);
}

C_Sword::BossHit& C_Sword::HitFor(C_BossBase* boss)
{
	for (auto& hit : m_bossHits)
		if (hit.boss == boss) return hit;

	m_bossHits.push_back({ boss });
	return m_bossHits.back();
}

void C_Sword::IfHitBoss(C_BossBase* boss)
{
	auto& hit = HitFor(boss);
	hit.critical = m_pPlayer->isCritical();
	hit.swordDamage = static_cast<int>(m_pPlayer->DmageCalc(hit.critical));
}

void C_Sword::AddGearBossHit(C_BossBase* boss, int damage, Math::Vector2 origin)
{
	auto& hit = HitFor(boss);
	hit.gearDamage += damage;
	hit.gearOrigin = origin;
}

void C_Sword::ResolveBossHits()
{
	for (const auto& hit : m_bossHits)
	{
		auto* boss = hit.boss;
		const auto pos = boss->GetPos();
		// 無敵判定とHP更新は一度だけ行い、ダメージ表示は分ける。
		if (!boss->TakeDamage(hit.swordDamage + hit.gearDamage, hit.critical, hit.gearDamage > 0)) continue;

		if (hit.swordDamage > 0)
		{
			const auto playerPos = m_pPlayer->GetPos();
			//m_pUIManager->CreateDamageUI(static_cast<float>(hit.swordDamage),
			//	(pos + playerPos) * 0.5f, pos.x > playerPos.x, hit.critical);
			m_pPlayer->GearOnHitBoss(boss);
			m_pPlayer->LifeSteal(hit.swordDamage);
		}
		if (hit.gearDamage > 0)
		{
			auto uiPos = (pos + hit.gearOrigin) * 0.5f;
			if (hit.swordDamage > 0) uiPos.y += 48.0f;
			//m_pUIManager->CreateGearDamageUI(static_cast<float>(hit.gearDamage),
			//	uiPos, pos.x > hit.gearOrigin.x, false);
		}
	}
	m_bossHits.clear();
}

void C_Sword::IfHitEnemy(EnemyBase* a_pEnemy)
{
	const Math::Vector2 playerPos = m_pPlayer->GetPos();
	const Math::Vector2 enemyPos = a_pEnemy->GetPos();
	const bool backstab = a_pEnemy->IsBehind(playerPos.x);
	const bool isCritical = !backstab && m_pPlayer->isCritical();
	const int damage = backstab ? a_pEnemy->GetHp() : static_cast<int>(m_pPlayer->DmageCalc(isCritical));

	if (!a_pEnemy->TakeDamage( damage, playerPos.x, isCritical, false)) return;

	//m_pUIManager->CreateDamageUI(damage, (enemyPos + playerPos) * 0.5f, enemyPos.x > playerPos.x, isCritical ,backstab);
	m_pPlayer->GearOnHitEnemy(a_pEnemy);
	m_pPlayer->LifeSteal(damage);
}
