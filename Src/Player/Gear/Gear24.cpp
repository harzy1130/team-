#include "Gear24.h"
#include "Player/PlayerBase.h"
#include "Boss/BossBase.h"
#include "Enemy/EnemyBase.h"
#include "Effect/Effect.h"

void C_Gear24::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.skillDamageIncreaseP = m_skillDamageIncreasePStatus;
	m_status.increasedASP = m_increasedASPStatus;
	m_status.skillHaste = m_skillHasteStatus;
	m_passiveCDMax = m_basePassiveCDMax;
	m_activeCDMax = 60 * 20;
	m_activeTimerMax = 60 * 3;
	m_bWaitActiveTimer = true;
	m_bHavePassiveCD = true;
	m_bPassiveOnly = false;
	m_pHit = a_pPlayer->GetHitClass();
	m_calcPassiveCDMax = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	m_rayDamage = 5;
	TEXTURE_LOADER.LoadTexture(m_pTailTex, "Gear24Tail", "Src/Player/Gear/ArmoryTexture/gear24Tail.png");
	TEXTURE_LOADER.LoadTexture(m_pNeedleTex, "Gear24Needle", "Src/Player/Gear/ArmoryTexture/gear24Needle.png");
}

void C_Gear24::DrawBackPlayer()
{
	const float zoom = m_pPlayer->GetCameraClass()->GetZoomSize();
	DrawTexFromTex(m_pTailTex, m_pPlayer->GetDrawPos() + m_pPlayer->GetGap() * zoom,
		{ (float)m_pPlayer->GetDirection() * zoom, zoom });
}

void C_Gear24::Draw()
{
	const float zoom = m_pPlayer->GetCameraClass()->GetZoomSize();
	float angle = 0;
	if (m_pPlayer->GetDirection() < 0)angle = 180;
	bool facingLeft = m_pPlayer->GetDirection() < 0;
	Math::Vector2 drawGap = { -15 * (float)m_pPlayer->GetDirection(), 5 };
	Math::Vector2 needlePos = m_pPlayer->GetPos() + m_pPlayer->GetGap() + drawGap;
	Math::Vector2 needleDrawPos = m_pPlayer->GetDrawPos() + (m_pPlayer->GetGap() + drawGap) * zoom;
	if (m_pHit->CheckHitBaseExist(m_pTarget))
	{
		Math::Vector2 targetPos = m_pTarget->GetPos();
		Math::Vector2 diff = targetPos - needlePos;
		angle = ToDegrees(atan2f(diff.y, diff.x));
		facingLeft = diff.x < 0;
	}
	const float verticalScale = facingLeft ? - zoom : zoom;
	DrawTexFromTex(m_pNeedleTex, needleDrawPos, { zoom, verticalScale }, angle);
	for (auto& particle : m_rayParticles)
	{
		particle.Draw();
	}
}

bool C_Gear24::PassiveTiming()
{
	return true;
}

void C_Gear24::OncePassiveGear()
{
	Math::Vector2 drawGap = { -15 * (float)m_pPlayer->GetDirection(), 5 };
	Math::Vector2 needlePos = m_pPlayer->GetPos() + m_pPlayer->GetGap() + drawGap;
	if(m_passiveCD > 0)return;
	bool bFound = m_pHit->SearchNearestHitBase(m_pPlayer->GetPos(), 600, &m_pTarget);
	bool bExist = m_pHit->CheckHitBaseExist(m_pTarget);
	if (bFound && bExist)
	{
		Math::Vector2 targetPos = m_pTarget->GetPos();
		Math::Vector2 diff = targetPos - needlePos;
		float angle = ToDegrees(atan2f(diff.y, diff.x));
		m_needleHeadPos = needlePos + Math::Vector2(cosf(ToRadians(angle)), sinf(ToRadians(angle))) * 15;
		float dmg = m_rayDamage + m_pPlayer->GetTotalStatus().skillDamageIncreaseP * 0.1f;
		if (C_BossBase* pBoss = dynamic_cast<C_BossBase*>(m_pTarget))
		{
			pBoss->TakeDamage(dmg, false, true);

			C_Effect* effect = &pBoss->GetEffect();
			if(m_bWhileActive)effect->SetPoison(5);
			EmitRayParticle(m_needleHeadPos, pBoss->GetPos(), 30);
			m_pUIManager->AddPlayerStatusChip("Gear24PassiveCD", m_gearIconTex, &m_calcPassiveCDMax, &m_passiveCD);
		}
		else if (EnemyBase* pEnemy = dynamic_cast<EnemyBase*>(m_pTarget))
		{
			pEnemy->TakeDamage(dmg, m_pPlayer->GetPos().x, false, true);

			C_Effect* effect = &pEnemy->GetEffect();
			if(m_bWhileActive)effect->SetPoison(5);
			EmitRayParticle(m_needleHeadPos, pEnemy->GetPos(), 30);
			m_pUIManager->AddPlayerStatusChip("Gear24PassiveCD", m_gearIconTex, &m_calcPassiveCDMax, &m_passiveCD);
		}
	}
	m_passiveCD = m_calcPassiveCDMax;
}

void C_Gear24::WhilePassiveGear()
{
	for (auto itr = m_rayParticles.begin(); itr != m_rayParticles.end();)
	{
		if (!(*itr).Update()) itr = m_rayParticles.erase(itr);
		else ++itr;
	}
	m_passiveCDMax = (m_basePassiveCDMax) * (100 / (100 + m_pPlayer->GetTotalStatus().increasedASP * 0.4));
	m_calcPassiveCDMax = m_pPlayer->CalcSkillHaste(m_passiveCDMax);

}

void C_Gear24::OnceActiveGear()
{
	m_basePassiveCDMax = 60 * 0.3;
	m_passiveCD = 1;
	m_bWhileActive = true;
}

void C_Gear24::WhileActiveGear()
{
	if(!m_bWhileActive)return;
	m_activeTimer--;
	if (m_activeTimer < 0)
	{
		m_activeTimer = 0;
		EndActiveGear();
	}
}

void C_Gear24::EndActiveGear()
{
	m_basePassiveCDMax = 60 * 2;
	C_GearBase::EndActiveGear();
}

void C_Gear24::EmitRayParticle(Math::Vector2 a_pos, Math::Vector2 a_dest, float a_lifeTime)
{
	Math::Color color = { 1.0f, 0.5f, 0.0f, 1.0f };
	if (m_bWhileActive)color = { 0.5f, 1.0f, 0.0f, 1.0f };
	m_rayParticles.emplace_back(a_pos, a_dest, a_lifeTime, color, m_pPlayer->GetCameraClass());
}
