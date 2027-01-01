#include "Gear33.h"
#include"Player/PlayerBase.h"
#include"Effect/Effect.h"
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"


void C_Gear33::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_gearNumber = 33;
	m_activeCDMax = 60 * 12;
	m_activeTimerMax = 0;
	m_bHavePassiveCD = false;
	m_bWaitActiveTimer = false;
	//装備のステータスを設定
	m_status.maxHp = 10;
	m_status.skillHaste = 10;
	m_status.skillDamageIncreaseP = 10;
}

void C_Gear33::ResetStage()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->ResetStage();
	}	
}

void C_Gear33::Draw()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->Draw();
	}
}

void C_Gear33::Update()
{
	if (!m_pCopyGear) {
		if (m_pPlayer->GetGear(0)->get()->GetGearNumber() != 33)
		{
			m_pCopyGear.reset();
			m_pCopyGear = nullptr;
			m_pCopyGear = m_gearManager.CreateGear(m_pPlayer->GetGear(0)->get()->GetGearNumber());
			m_pCopyGear->Init(m_pPlayer, m_pUIManager);
		}
		if (m_pPlayer->GetGear(1)->get()->GetGearNumber() != 33)
		{
			m_pCopyGear.reset();
			m_pCopyGear = nullptr;
			m_pCopyGear = m_gearManager.CreateGear(m_pPlayer->GetGear(1)->get()->GetGearNumber());
			m_pCopyGear->Init(m_pPlayer, m_pUIManager);
		}
	}
	if (m_pCopyGear)
	{
		//アクティブ
		//virtual float GetActiveCD()final { return m_activeCD; }
		//virtual float GetActiveCDMax()final { return m_activeCDMax; }
		//virtual float GetCalcActiveCDMax()final;
		//virtual float GetActiveTimer()final { return m_activeTimer; }
		//virtual float GetActiveTimerMax()final { return m_activeTimerMax; }
		//virtual bool GetWhileActive()final { return m_bWhileActive; }
		//virtual bool GetHaveActiveCD()final { return m_bHaveActiveCD; }
		//virtual bool GetWaitActiveTimer()final { return m_bWaitActiveTimer; }
		m_activeTimerMax = m_pCopyGear->GetActiveTimerMax();
		m_activeTimer = m_pCopyGear->GetActiveTimer();
		m_bWaitActiveTimer = m_pCopyGear->GetWaitActiveTimer();
		m_bHaveActiveCD = m_pCopyGear->GetHaveActiveCD();
		m_bWhileActive = m_pCopyGear->GetWhileActive();
		m_pCopyGear->UpdateCD();
		m_pCopyGear->Update();
	}
}

void C_Gear33::OpeningActiveGear()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->OpeningActiveGear();
	}

}

void C_Gear33::OnceActiveGear()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->OnceActiveGear();
	}
}

void C_Gear33::WhileActiveGear()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->WhileActiveGear();
	}
	C_GearBase::WhileActiveGear();
}

void C_Gear33::EndActiveGear()
{
	if(m_pCopyGear)
	{
		m_pCopyGear->EndActiveGear();
	}
	C_GearBase::EndActiveGear();
}
