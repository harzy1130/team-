#include "Gear28.h"
#include "Player/PlayerBase.h"

void C_Gear28::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = Number;
	m_status.def = m_defStatus;
	m_status.atk = m_atkStats;
	m_status.skillDamageIncreaseP = m_skillDamageIncreasePStatus;
	m_passiveCDMax = 60 * 10;
	m_passiveTimerMax = 60 * 1;
	m_bUseGearCnt = true;
	m_bHavePassiveCD = true;
	m_bPassiveOnly = true;
	m_playerAttack.Init(a_pPlayer, a_pPlayer->GetHitClass(), a_pPlayer->GetCameraClass(), a_pUIManager, "", {0, 0});
	m_playerAttack.NewCircleObjects({0,0}, 200);
	m_playerAttack.SetHitRange(210);
}

void C_Gear28::Draw()
{
	m_playerAttack.CalcDrawMatrix();
	m_playerAttack.DrawHitBox();
}

void C_Gear28::OncePassiveGear()
{
	if (m_passiveCD > 0)return;

	m_hurtCnt -= 100;
	C_GearBase::OncePassiveGear();
}

void C_Gear28::WhilePassiveGear()
{
	if(m_pPlayer->GetHurtDamage() - m_hurtDamage >= 0)
	{
		m_hurtCnt += m_pPlayer->GetHurtDamage() - m_hurtDamage;
		m_hurtDamage = m_pPlayer->GetHurtDamage();
		if (m_hurtCnt >= 100)
		{
			OncePassiveGear();
		}
	}
	else m_hurtDamage = m_hurtCnt = 0;
	m_gearCnt = m_hurtCnt;

	if (!m_bWhilePassive)return;
	m_passiveTimer--;

	if (m_passiveTimer < 0)
	{
		m_passiveTimer = 0;
		EndPassiveGear();
	}
	
}

void C_Gear28::EndPassiveGear()
{
	if (!m_bWhilePassive)return;
	m_bWhilePassive = false;
	m_playerAttack.HitCheck(100);
	m_pPlayer->GetCameraClass()->Shake(10, 10);
	if (m_bWaitPassiveTimer)
	{
		m_passiveCD = m_pPlayer->CalcSkillHaste(m_passiveCDMax);
	}
}
