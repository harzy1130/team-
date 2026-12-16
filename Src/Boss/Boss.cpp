#include"Boss.h"
#include "SE/SE.h"
#include"Particle/ParticleManager.h"

void C_Boss::OnDeath()
{
	SE.PlayBoss1Defeat();
	m_particle.UpdateEmitterRequest(ParticleType::deadBoss, m_handle, true, m_pos, { 0,0 }, 0);
}

C_Boss::C_Boss() :m_particle(C_ParticleManager::GetInstance()){}

void C_Boss::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager);
	m_animationMaxFrame = 6;
	m_animationWait = 8;
	m_texture.Load(BOSS_TEX_PATH + "Capricorn.png");
	LoadTextureArray(BOSS_TEX_PATH + "Capricorn/Capricorn");
	m_size = 1.0f;
	m_scale = { m_size, m_size };
	if (LoadHitBox("Capricorn"));
	m_maxHp = 1500;
	m_hp = m_maxHp;
	m_atk = 30;
	m_moveSpeed = 5.0f;
	m_moveState = State::walk;
	m_nextChargeState = State::dashCharge;
	m_angle = 0;
	m_moveCnt = 0;
	m_useCnt = 0;
	m_backStep = 1;
	m_chargeCD = 0;
	m_earthquakeCD = 0;
	m_landShakeCD = 0;
	InitAttackWarnings();
	m_meteorStrikeCD = 0;
	m_bSlam = false;
	MatrixUpdate();
	m_mainBoss = true;
	m_handle = m_particle.PublishHandle();
}

void C_Boss::Update()
{
	BossUpdate();
	EarthquakeUpdate();
	if (GetAsyncKeyState('B'))
	{
		m_particle.ResetBossParticle(m_handle);
		Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager);
	}
}

void C_Boss::BossUpdate()
{
	if (!m_bAlive)
	{
		m_particle.ResetBossParticle(m_handle);
		return;
	}
	if (m_invincibleFrames > 0) --m_invincibleFrames;
	Move();
	Gravity();
	//デバッグ用
	//m_pos = { 400, 0 };
	//m_move = { 0, 0 };
	//if (GetAsyncKeyState('J')) 
	//{
	//	m_move.x = -5;
	//}
	//if (GetAsyncKeyState('I'))
	//{
	//	m_move.y = 5;
	//}
	//if(GetAsyncKeyState('L'))
	//{
	//	m_move.x = 5;
	//}
	//if(GetAsyncKeyState('K'))
	//{
	//	m_move.y = -5;
	//}
	//if(GetAsyncKeyState('U'))
	//{
	//	m_angle += 1;
	//}
	//if(GetAsyncKeyState('O'))
	//{
	//	m_angle -= 1;
	//}
	if (m_angle > 360)m_angle -= 360;
	MapCollision();
}

bool C_Boss::IsBodyAttackActive() const
{
    // 通常更新で接触判定する攻撃と、スロー中の即時判定を一致させる。
    return m_moveState == State::dashCharge || m_moveState == State::jumpCharge
        || (m_moveState == State::meteorStrike && m_bSlam);
}

void C_Boss::CheckRealtimePlayerHits(const Math::Vector2&)
{
    if (!m_bAlive || m_hp <= 0 || m_pHit == nullptr || m_pPlayer == nullptr
        || !m_pPlayer->GetAFlg()) return;
    if (IsBodyAttackActive()) m_pHit->PlayerHitCheck(this);
    // 本体が攻撃中でなくても、既に発生した地震波への接触を確認する。
    for (auto& quake : m_quake) quake->CheckRealtimePlayerHits(m_pPlayer);
}

void C_Boss::EarthquakeUpdate()
{
	for(auto itr = m_quake.begin(); itr != m_quake.end(); )
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_quake.erase(itr);
			if (itr == m_quake.end())break;
		}
		++itr;
	}
}

void C_Boss::CauseEarthquake(float a_range, float a_time, float a_speed)
{
	int direction = GetSign(a_speed);
	unique_ptr<C_Earthquake> quake = std::make_unique<C_Earthquake>();
	quake->Init(m_pCamera, this, m_pHit, { m_pos.x + m_lr * direction * m_rect.right, m_pos.y + m_rect.bottom }, a_range, a_time, a_speed * m_lr);
	m_quake.push_back(std::move(quake));
}

void C_Boss::Move()
{
	ChargeStance();
	Walk();
	JumpCharge();
	DashCharge();
	Earthquake();
	LandShake();
	MeteorStrike();
	Tired();
	m_move.x += m_skillMove.x * m_lr;
}

void C_Boss::Draw()
{
	C_BossBase::Draw();
	for(auto itr = m_quake.begin(); itr != m_quake.end(); ++itr)
	{
		(*itr)->Draw();
	}
	//DrawAttackWarning(GetAttackWarningTexture(), GetAttackWarningType() == BossAttackWarningType::Dash);
	//m_bodyCopy.CalcDrawMatrix();
	//m_bodyCopy.DrawHitBox();
}

void C_Boss::ChangeChargeStance()
{
	if(m_chargeCD > 0)return;
	// 次の攻撃と予告を同時に確定する。左右の向きは既存処理を使う。
	m_nextChargeState = m_pPlayer != nullptr && m_pPlayer->GetPos().y > m_pos.y
		? State::jumpCharge : State::dashCharge;
	m_moveState = State::stance;
	SetAnimationPattern(AnimationPattern::Stance);
	m_chargeCD = 240;
	m_moveCnt = 60;
	m_useCnt++;
}

void C_Boss::ChargeStance()
{
	m_chargeCD--;
	if(m_chargeCD < 0)m_chargeCD = 0;
	if (m_moveState != State::stance)return;
	Math::Vector2 hornRelativePos(134, -102);
	float a = atan2(-102, 134);
	Math::Vector2 b = { hornRelativePos.x * cos(a),hornRelativePos.y * sin(a) };
	if (m_moveState == State::stance && m_nextChargeState == State::dashCharge)m_particle.UpdateEmitterRequest(ParticleType::dushChargeStance, m_handle, true, { (m_pos.x + b.x * m_lr),m_pos.y + 110 }, { 0,0 }, 90);
	if (m_moveState == State::stance && m_nextChargeState == State::jumpCharge)m_particle.UpdateEmitterRequest(ParticleType::dushChargeStance, m_handle, true, { (m_pos.x + b.x * m_lr),m_pos.y + 110 }, { 0,0 }, 90);
	Animation(1.2f, false);
	m_moveCnt--;
	if (m_moveCnt < 0) {
		if (m_nextChargeState == State::jumpCharge)StartJumpCharge();
		else {
			StartDashCharge();
		}

		m_particle.UpdateEmitterRequest(ParticleType::dushChargeStance, m_handle, false, m_pos, { 0,0 }, 0);
		SetAnimationPattern(AnimationPattern::Charge);
	}
}

void C_Boss::StartWalk()
{
	m_moveState = State::walk;
	SetAnimationPattern(AnimationPattern::Walk);
	m_moveCnt = 60;
}


void C_Boss::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr, m_size };
	m_moveCnt--;
	if (m_moveCnt < 0)m_moveCnt = 0;

	bool chargeDist = m_chargeRange > GetDist(m_pos, m_pPlayer->GetPos());
	bool earthquakeDist = m_quakeRange > GetDist(m_pos, m_pPlayer->GetPos());
	bool landShakeDist = m_landShakeRange > GetDist(m_pos, m_pPlayer->GetPos());
	if (GetAsyncKeyState('M'))
	{
		StartMeteorStrike();
	}
	if (m_chargeRange * 0.6 > GetDist(m_pos, m_pPlayer->GetPos()) && m_backStep >= 1)
	{
		m_backStep = -0.6;
	}
	
	if (m_chargeRange < GetDist(m_pos, m_pPlayer->GetPos()) && m_backStep < 1)
	{
		m_backStep = 1;
	}
	if (m_backStep < 0)m_animationPattern = AnimationPattern::Back;
	else m_animationPattern = AnimationPattern::Walk;
	Animation();

	if (m_moveCnt <= 0 && m_useCnt >= 10)StartMeteorStrike();
	if (m_moveCnt <= 0 && chargeDist)ChangeChargeStance();
	if(m_moveCnt <= 0 && landShakeDist) StartLandShake();
	if (m_moveCnt <= 0 && earthquakeDist && !chargeDist) StartEarthquake();
	
	m_rawMove.x += (m_moveSpeed / 15) * (m_lr * m_backStep);
	m_rawMove.x = Clamp(m_rawMove.x, m_moveSpeed * fabsf(m_backStep), -m_moveSpeed * fabsf(m_backStep));
	
	m_move += m_rawMove;
}


void C_Boss::StartDashCharge()
{
	m_moveState = State::dashCharge;
	ResetAlreadyHit();
	m_moveCnt = 30;
	m_skillMove.x = 30;
}

void C_Boss::DashCharge()
{
	if (m_moveState != State::dashCharge)return;
	m_pHit->PlayerHitCheck(this);
	m_skillMove.x *= 0.99;
	Animation(2.0f);
	m_moveCnt--;
	if (m_moveCnt < 0) {
		m_skillMove = { 0,0 };
		StartTired();
	}
}

void C_Boss::StartJumpCharge()
{
	m_moveState = State::jumpCharge;
	ResetAlreadyHit();
	m_move.y = 12;
	m_skillMove.x = 30;
	ResetHitRect();
}

void C_Boss::JumpCharge()
{
	if (m_moveState !=State::jumpCharge)return;
	m_pHit->PlayerHitCheck(this);
	if (m_skillMove.x > 10)m_skillMove.x -= 1;
	Animation(2.0f);
	if (m_bHitRect.bottom) {
		m_skillMove = {0,0};
		StartTired();
	}
}

void C_Boss::StartEarthquake()
{
	if(m_earthquakeCD > 0)return;
	m_moveState = State::earthquake;
	SetAnimationPattern(AnimationPattern::Stomp);
	m_moveCnt = 40;
	m_earthquakeCD = 600;
	m_useCnt++;
}

void C_Boss::Earthquake()
{
	m_earthquakeCD--;
	if(m_earthquakeCD < 0)m_earthquakeCD = 0;
	if(m_moveState != State::earthquake)return;
	Animation(1.0f, false);
	m_moveCnt--;
	if(m_animationFrame == 5)
	{
		CauseEarthquake(CHIP_SIZE * 25, 300, 6);
		StartTired();
	}
}

void C_Boss::StartLandShake()
{
	if (m_landShakeCD > 0)return;
	m_moveState = State::landShake;
	m_landShakeCD = 480;
	m_moveCnt = 60;
	m_useCnt++;
}

void C_Boss::LandShake()
{
	m_landShakeCD--;
	if(m_landShakeCD < 0)m_landShakeCD = 0;
	if(m_moveState != State::landShake)return;
	m_moveCnt--;
	if(m_moveCnt % 10 == 0 && m_moveCnt <= 30)CauseEarthquake(CHIP_SIZE * 8, 120, 10);
	if(m_moveCnt < 0)StartTired();
}

void C_Boss::StartMeteorStrike()
{
	m_moveState = State::meteorStrike;
	ResetAlreadyHit();
	m_moveCnt = 60;
	m_move.y = 200;
	m_bSlam = false;
	m_useCnt = 0;
}

void C_Boss::MeteorStrike()
{
	m_meteorStrikeCD--;
	if(m_meteorStrikeCD < 0)m_meteorStrikeCD = 0;
	if (m_moveState != State::meteorStrike)return;
	m_moveCnt--;
	if (m_draw.y >= TOP_EDGE && !m_bSlam && m_moveCnt <= 0)
	{
		m_particle.UpdateEmitterRequest(meteorStrikeTrail, m_handle, false, m_pos, { 0,0 }, 270);

		m_move.y = 0;
		m_pos.x = m_pPlayer->GetPos().x;
		m_bSlam = true;
		m_bodyCopy = std::make_unique<HitBase>();
		m_bodyCopy->SetCameraClass(m_pCamera);
		m_bodyCopy->SetHitClass(m_pHit);
		m_bodyCopy->SetRect(m_rect.right, m_rect.top);
		m_bodyCopy->ResetHitRect();
		m_bodyCopy->SetPos(m_pos.x,m_pos.y);
		m_bodyCopy->SetMove(0, -5000);
	}
	if (m_bSlam)
	{
		m_particle.UpdateEmitterRequest(meteorStrikeFall, m_handle, true, m_pos, { 0,0 }, 0);

		m_bodyCopy->SetMove(m_bodyCopy->GetMove().x, m_bodyCopy->GetMove().y - 1);
		m_bodyCopy->MapHitCheck();
		if (m_bodyCopy->GetHitRect().bottom)
		{
			int id = reinterpret_cast<int>(this);
			Math::Vector2 pos = { m_bodyCopy->GetPos().x, m_bodyCopy->GetPos().y + m_bodyCopy->GetRect().bottom };
			float sizeRatio = min((max(-Math::Vector2::Distance(m_pos, m_bodyCopy->GetPos()) + 10000, 0.0f) / 8000), 1.0f);
			float width = static_cast<float>(m_bodyCopy->GetRect().right - m_bodyCopy->GetRect().left) * (1.3f * sizeRatio);
			m_pUIManager->CreateAoE(id, pos, { width, 20 * sizeRatio }, AoEType::Circle);
		}
		m_bodyCopy->AddMove();
		m_pHit->PlayerHitCheck(this);

		m_move.x = 0;
		m_skillMove.x = 0;
		if (m_bHitRect.bottom)
		{
			m_particle.UpdateEmitterRequest(meteorStrikeFall, m_handle, false, m_pos, { 0,0 }, 0);
			m_particle.UpdateEmitterRequest(meteorStrikeSmoke, m_handle, true, { m_pos.x,m_pos.y - 60.0f }, { 0,0 }, 0);
			m_particle.UpdateEmitterRequest(meteorStrikeFallShok, m_handle, true, { m_pos.x,m_pos.y - 12.0f }, { 0,0 }, 0);

			StartWalk();
			m_pCamera->Shake(50, 5);
			CauseEarthquake(CHIP_SIZE * 8, 150, 10);
			CauseEarthquake(CHIP_SIZE * 8, 150, -10);
			m_pUIManager->RemoveAoE(reinterpret_cast<int>(this));
			m_bodyCopy.reset();
		}
	}
	else
	{
		m_particle.UpdateEmitterRequest(meteorStrikeTrail, m_handle, true, m_pos, { 0,0 }, 270);
		m_particle.UpdateEmitterRequest(meteorStrikeSmoke, m_handle, false, { 0,0 }, { 0,0 }, 0);
		m_particle.UpdateEmitterRequest(meteorStrikeFallShok, m_handle, false, { m_pos.x,m_pos.y - 60.0f }, { 0,0 }, 0);
		if(m_move.y <= 100)
		{
			m_move.y = 100;
		}
	}
}

void C_Boss::StartTired(int a_tiredTime)
{
	m_moveState = State::tired;
	m_skillMove = { 0,0 };
	m_moveCnt = a_tiredTime;
}

void C_Boss::Tired()
{
	if (m_moveState != State::tired)return;
	m_moveCnt--;
	if (m_animationPattern != AnimationPattern::Back && m_animationPattern >= 0
		&& m_animationPattern < static_cast<int>(m_textureArray.size())
		&& m_animationFrame < static_cast<int>(m_textureArray[m_animationPattern].size()) - 1)
		Animation(2.0f, false);
	else
	{
		SetAnimationPattern(AnimationPattern::Back);
		m_animationFrame = 3;
	}
	if (m_moveCnt < 0) {
		StartWalk();
	}
}

void C_Boss::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, {5.0f * m_lr, 0.5f}, 10);
}

void C_Boss::InitAttackWarnings()
{
	const char* warningFiles[] = {
		"Src/Boss/Texture/Warning/BossWarning_Dash.png",
		"Src/Boss/Texture/Warning/BossWarning_Jump.png",
		"Src/Boss/Texture/Warning/BossWarning_Earthquake.png",
		"Src/Boss/Texture/Warning/BossWarning_LandShake.png",
	};
	static_assert(std::size(warningFiles) == std::tuple_size<decltype(m_attackIcons)>::value, "Warning texture count mismatch");
	// 初期化時に準備し、攻撃中や描画中には読み込まない。
	for (size_t i = 0; i < m_attackIcons.size(); ++i)
	{
		m_attackIcons[i].Release();
		if (!m_attackIcons[i].Load(warningFiles[i]))
		{
			OutputDebugStringA("Goat attack warning texture load failed: ");
			OutputDebugStringA(warningFiles[i]);
			OutputDebugStringA("\n");
		}
	}
}


void C_Boss::Release()
{
	m_particle.ResetBossParticle(m_handle);
	for (auto& icon : m_attackIcons) icon.Release();
	C_BossBase::Release();
}


KdTexture* C_Boss::GetAttackWarningTexture()
{
	switch (GetAttackWarningType())
	{
	case BossAttackWarningType::Dash: return &m_attackIcons[0];
	case BossAttackWarningType::Jump: return &m_attackIcons[1];
	case BossAttackWarningType::Earthquake: return &m_attackIcons[2];
	case BossAttackWarningType::LandShake: return &m_attackIcons[3];
	default: return nullptr;
	}
}


BossAttackWarningType C_Boss::GetAttackWarningType() const
{
	if (!m_bAlive || m_hp <= 0) return BossAttackWarningType::None;
	switch (m_moveState)
	{
	case State::stance:
		return m_nextChargeState == State::jumpCharge ? BossAttackWarningType::Jump : BossAttackWarningType::Dash;
	case State::dashCharge: return BossAttackWarningType::Dash;
	case State::jumpCharge: return BossAttackWarningType::Jump;
	case State::earthquake: return BossAttackWarningType::Earthquake;
	case State::landShake: return BossAttackWarningType::LandShake;
	default: return BossAttackWarningType::None;
	}
}
