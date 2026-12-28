#include "Gear15.h"
#include "Player/PlayerBase.h"
#include "UI/UIManager.h"
#include "Map/Map.h"
#include "Projectile/Earthquake.h"
#include"Particle/ParticleManager.h"
#include "Application/KeyInput.h"

void C_Gear15::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_GearBase::Init(a_pPlayer, a_pUIManager);
	m_status.def = 50;
	m_status.msUP = 20;
	m_status.maxHp = 30;
	m_gearNumber = Number;
	m_activeCDMax = 60 * 8;
	m_activeTimerMax = 60 * 5;
	m_bWaitActiveTimer = true;
	m_bHaveActiveCD = true;
	m_pCamera = a_pPlayer->GetCameraClass();
	m_pMap = a_pPlayer->GetHitClass()->GetMapClass();
	m_bodyCopy.SetHitClass(a_pPlayer->GetHitClass());
	m_bodyCopy.SetCameraClass(a_pPlayer->GetCameraClass());
	m_bodyCopy.SetRect(a_pPlayer->GetRect().right, a_pPlayer->GetRect().top);
	m_slamAttack.Init(a_pPlayer, a_pPlayer->GetHitClass(), a_pPlayer->GetCameraClass(), a_pUIManager, "", { 0, (float)m_pPlayer->GetRect().bottom });
	m_slamAttack.NewObbObjects({ 0, 0 }, 250, 30);
	m_slamAttack.SetHitRange(250);

	m_handle = PARTICLE.PublishHandle();
}

void C_Gear15::ResetStage()
{
	PARTICLE.ClearByHandle(m_handle);
}

void C_Gear15::OpeningActiveGear()
{
	if (m_bPassiveOnly)return;
	if (m_bWhileActive)
	{
		if (m_moveCnt <= 0)
		{
			m_state = State::Slam;
			m_pPlayer->SetMove(0, -200);
			m_pPlayer->SetDrawFlg(true);
		}
		return;
	}
	if (m_activeCD > 0)return;
	m_bWhileActive = true;
	m_activeTimer = m_activeTimerMax;
	if (!m_bWaitActiveTimer)
	{
		m_activeCD = m_pPlayer->CalcSkillHaste(m_activeCDMax);
	}
	OnceActiveGear();
}

void C_Gear15::OnceActiveGear()
{
	m_state = State::Jump;
	m_moveCnt = 30;
	m_aoeSize = 0;
	m_pPlayer->SetCanInputFlg(false);
	m_bodyCopy.SetPos(m_pPlayer->GetPos().x, m_pPlayer->GetPos().y);
	m_bodyCopy.SelectCameraTarget();
	m_pPlayer->SetMove(0, 10);
	m_pPlayer->SetCanGearActiveFlg(false);
	m_pPlayer->SetAnotherGear(this);
	m_pPlayer->SetMapHitFlg(false);
	m_pPlayer->SetJumpFlg(false);
}

void C_Gear15::WhileActiveGear()
{
	for (auto& itr = m_earthquakes.begin(); itr != m_earthquakes.end();)
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_earthquakes.erase(itr);
			if (itr == m_earthquakes.end())break;
			continue;
		}
		itr++;
	}
	if (!m_bWhileActive)return;
	C_GearBase::WhileActiveGear();
	m_moveCnt--;
	if (m_moveCnt <= 0)m_moveCnt = 0;
	m_aoeSize = 500 * (1.0f - static_cast<float>(m_moveCnt) / 30.0f);
	JumpUpdate();
	SlamPointUpdate();
	SlamUpdate();
}

void C_Gear15::EndActiveGear()
{
	C_GearBase::EndActiveGear();
	m_aoeSize = 0;
	m_pPlayer->SetCanInputFlg(true);
	m_pPlayer->SetMapHitFlg(true);
	m_pPlayer->SetInvincibleFlg(false);
	m_pPlayer->SetCanGearActiveFlg(true);
	m_pPlayer->SetAnotherGear(nullptr);
	m_pPlayer->SelectCameraTarget();
	GearEnd();
}

void C_Gear15::Draw()
{
	m_slamAttack.CalcDrawMatrix();
	m_slamAttack.DrawHitBox();
	for (auto& earthquake : m_earthquakes)earthquake->Draw();
	if (!m_bWhileActive)return;
	m_bodyCopy.DrawHitBox();

}

void C_Gear15::Climb()
{
	int climbMoveY = 0;
	pair<int, int> index;
	for (int i = 1; i < 3; i++)
	{
		climbMoveY = CHIP_SIZE * i;
		index = m_pMap->GetIndex(m_bodyCopy.GetPos().x + GetSign(m_bodyCopy.GetMove().x) * CHIP_SIZE, m_bodyCopy.GetPos().y + climbMoveY);
		if (!m_pMap->GetCollisionFlg(index.second, index.first))
		{
			m_bodyCopy.SetPos(m_bodyCopy.GetPos().x, m_bodyCopy.GetPos().y + climbMoveY);
			m_bodyCopy.SetMove(m_bodyCopy.GetMove().x, 0);
			break;
		}
	}
}

void C_Gear15::JumpUpdate()
{
	if (m_state != State::Jump)return;
	m_pPlayer->SetMove(0, m_pPlayer->GetMove().y + GRAVITY);
	PARTICLE.UpdateEmitterRequest(meteorStrikeTrail, m_handle, true, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, 270);
	if (m_pPlayer->GetDrawPos().y >= TOP_EDGE)
	{
		m_state = State::Select;
		m_pPlayer->SetMove(0, 0);
		m_pPlayer->SetDrawFlg(false);
		m_pPlayer->SetInvincibleFlg(true);
		int id = reinterpret_cast<int>(&m_bodyCopy);
		m_pUIManager->CreateAoE(id, m_bodyCopy.GetPos() + Math::Vector2{ 0, (float)m_bodyCopy.GetRect().bottom }, Math::Vector2{ 0,0 }, AoEType::Circle);
	}
}

void C_Gear15::SlamPointUpdate()
{
	if (m_state != State::Select)return;
	PARTICLE.UpdateEmitterRequest(meteorStrikeTrail, m_handle, false, { 0,0 }, { 0,0 }, 270, 0, make_pair(1.0f, 1.0f), &Math::Color{ 1.0f,0.5f,0.0f,1.0f });
	m_bodyCopy.SetMove(0, m_bodyCopy.GetMove().y);
	m_bodyCopy.SetMove(m_bodyCopy.GetMove().x, m_bodyCopy.GetMove().y - CHIP_SIZE);
	if (m_bodyCopy.GetHitRect().bottom)
	{
		if (KEY.GetKeyPress('A') || KEY.GetKeyPress(VK_LEFT))
		{
			m_bodyCopy.SetMove(-5, m_bodyCopy.GetMove().y);
			if (m_bodyCopy.GetHitRect().left)Climb();
		}
		if (KEY.GetKeyPress('D') || KEY.GetKeyPress(VK_RIGHT))
		{
			m_bodyCopy.SetMove(5, m_bodyCopy.GetMove().y);
			if (m_bodyCopy.GetHitRect().right) Climb();
		}
	}
	if ((KEY.GetKeyPress(VK_LBUTTON) || m_activeTimer <= 1) && m_moveCnt <= 0)
	{
		m_state = State::Slam;
		m_pPlayer->SetDrawFlg(true);
		m_pPlayer->SetMove(0, -200);
	}
	m_bodyCopy.MapHitCheck();
	m_bodyCopy.AddMove();
	m_bodyCopy.CalcDrawMatrix();
	m_pPlayer->SetPos(m_bodyCopy.GetPos().x, TOP_EDGE * 2 + m_pCamera->GetPos().y);
	Math::Vector2 aoeSize = { 1, 0.05 };
	int id = reinterpret_cast<int>(&m_bodyCopy);
	m_pUIManager->CreateAoE(id, m_bodyCopy.GetPos() + Math::Vector2{ 0, (float)m_bodyCopy.GetRect().bottom }, aoeSize * m_aoeSize, AoEType::Circle);
}

void C_Gear15::SlamUpdate()
{
	if (m_state != State::Slam)return;
	m_pPlayer->SetMove(0, m_pPlayer->GetMove().y - GRAVITY);

	PARTICLE.UpdateEmitterRequest(meteorStrikeFall, m_handle, true, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, 0, 0, make_pair(1.0f, 1.0f), &Math::Color{ 1.0f,0.9f,0.2f,0.7f });
	m_bodyCopy.SetPos(m_pPlayer->GetPos().x, m_bodyCopy.GetPos().y);
	if (fabsf(m_bodyCopy.GetPos().y - m_pPlayer->GetPos().y) <= fabsf(m_pPlayer->GetMove().y))
	{
		PARTICLE.UpdateEmitterRequest(meteorStrikeFall, m_handle, false, { 0,0 }, { 0,0 }, 0);

		m_pPlayer->SetPos(m_bodyCopy.GetPos().x, m_bodyCopy.GetPos().y);
		m_pPlayer->SetMove(0, 0);
		m_pCamera->Shake(10, 20);
		m_slamAttack.ResetAlreadyHit();
		m_slamAttack.HitCheck(m_pPlayer->GetATK());

		PARTICLE.UpdateEmitterRequest(meteorStrikeSmoke, m_handle, true, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y + 60 });
		PARTICLE.UpdateEmitterRequest(meteorStrikeFallShok, m_handle, true, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y + 60 }, { 0,0 }, 0, 0, make_pair(1.0f, 1.0f), &Math::Color{ 1.0f,0.9f,0.2f,0.7f });

		CauseEarthquake(CHIP_SIZE * 12, 150, 20);
		CauseEarthquake(CHIP_SIZE * 12, 150, -20);
		GearEnd();
	}
	else m_activeTimer = std::max(m_activeTimer, 1.0f);
}

void C_Gear15::GearEnd()
{
	m_state = State::End;
	m_activeTimer = 0;
	m_pPlayer->SetDrawFlg(true);
	PARTICLE.UpdateEmitterRequest(meteorStrikeFall, m_handle, false, { 0,0 }, { 0,0 }, 0);
	PARTICLE.UpdateEmitterRequest(meteorStrikeSmoke, m_handle, false, { 0,0 }, { 0,0 }, 0);
	PARTICLE.UpdateEmitterRequest(meteorStrikeFallShok, m_handle, false, { 0,0 }, { 0,0 }, 0);
	int id = reinterpret_cast<int>(&m_bodyCopy);
	m_pUIManager->RemoveAoE(id);
}

void C_Gear15::CauseEarthquake(float a_range, float a_time, float a_speed)
{
	int direction = GetSign(a_speed);
	unique_ptr<C_Earthquake> quake = std::make_unique<C_Earthquake>();
	quake->Init(m_pCamera, m_pPlayer, m_pPlayer->GetHitClass(), m_pPlayer->GetPos() + Math::Vector2{ 0, (float)m_pPlayer->GetRect().bottom }, a_range, a_time, a_speed, 30 + m_pPlayer->GetATK() / 2.0f);
	m_earthquakes.push_back(std::move(quake));
}

