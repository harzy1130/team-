#include"Boss6.h"
#include "SE/SE.h"
#include"Particle/ParticleManager.h"

void C_Boss6::OnDeath()
{
}

C_Boss6::C_Boss6() :m_particle(C_ParticleManager::GetInstance()) {}

void C_Boss6::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	C_BossBase::Init(a_pHit, a_pCamera, a_pPlayer, a_pUIManager);
	//m_animationMaxFrame = 6;
	//m_animationWait = 8;
	m_texture.Load(BOSS_TEX_PATH + "Cancer.png");
	LoadTextureArray(BOSS_TEX_PATH + "Cancer");
	m_size = 1.0f;
	m_scale = { m_size, m_size };
	if (LoadHitBox("Cancer"));
	m_maxHp = 1000;
	m_hp = m_maxHp;
	m_atk = 30;
	m_moveSpeed = 5.0f;
	m_moveState = State::walk;
	m_nextChargeState = State::tired;
	m_angle = 0;
	m_moveCnt = 0;
	m_useCnt = 0;
	m_backStep = 1;
	m_chargeCD = 0;
	m_throwBottleCD = 0;
	m_throwAngle = 20;
	m_throwDestPosX = 0;
	//InitAttackWarnings();
	//m_meteorStrikeCD = 0;
	//m_bSlam = false;
	MatrixUpdate();
	m_mainBoss = false;
	m_handle = m_particle.PublishHandle();
}

void C_Boss6::Update()
{
	BossUpdate();
	ThrowBottleUpdate();
	if (GetAsyncKeyState('B'))
	{
		m_particle.ResetBossParticle(m_handle);
		Init(m_pHit, m_pCamera, m_pPlayer, m_pUIManager);
	}
}

void C_Boss6::BossUpdate()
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
	if (GetAsyncKeyState('J'))
	{
		m_move.x = -5;
	}
	if (GetAsyncKeyState('I'))
	{
		m_move.y = 5;
	}
	if (GetAsyncKeyState('L'))
	{
		m_move.x = 5;
	}
	if (GetAsyncKeyState('K'))
	{
		m_move.y = -5;
	}
	if (GetAsyncKeyState('U'))
	{
		m_angle += 1;
	}
	if (GetAsyncKeyState('O'))
	{
		m_angle -= 1;
	}
	if (m_angle > 360)m_angle -= 360;
	m_animationFrame--;
	MapCollision();
}

bool C_Boss6::IsBodyAttackActive() const
{
	//通常更新で接触判定する攻撃と、スロー中の即時判定を一致させる。
	return m_moveState == State::surfingCharge;
	return false;
}

void C_Boss6::CheckRealtimePlayerHits(const Math::Vector2&)
{
	if (!m_bAlive || m_hp <= 0 || m_pHit == nullptr || m_pPlayer == nullptr
		|| !m_pPlayer->GetAFlg()) return;
	if (IsBodyAttackActive()) m_pHit->PlayerHitCheck(this);
	// 本体が攻撃中でなくても、既に発生した地震波への接触を確認する。
	//for (auto& quake : m_quake) quake->CheckRealtimePlayerHits(m_pPlayer);
}

void C_Boss6::ThrowBottleUpdate()
{
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); )
	{
		if (!(*itr)->Update())
		{
			(*itr)->Release();
			itr->reset();
			itr = m_bottle.erase(itr);
			if (itr == m_bottle.end())
			{
				break;
			}
		}
		++itr;
	}
}

void C_Boss6::CauseThrowBottle(float a_range, float a_time, float a_gravity, float a_speed, float a_throwAngle)
{
	int direction = GetSign(a_speed);
	unique_ptr<C_Bottle> bottle = std::make_unique<C_Bottle>();
	bottle->Init(m_pCamera, this, m_pHit, { m_pos.x + m_lr * direction * m_rect.right, m_pos.y }, a_range, a_time, a_gravity, a_speed * m_lr, a_throwAngle);
	m_bottle.push_back(std::move(bottle));
}

void C_Boss6::Move()
{
	ChargeStance();
	Walk();
	SurfingCharge();
	ThrowBottle();
	Tired();
	m_move.x += m_skillMove.x * m_lr;
}

void C_Boss6::Draw()
{
	DrawHitBox();

	C_BossBase::Draw();
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); ++itr)
	{
		(*itr)->Draw();
	}
	//DrawAttackWarning(GetAttackWarningTexture(), GetAttackWarningType() == BossAttackWarningType::Dash);
	//m_bodyCopy.CalcDrawMatrix();
	//m_bodyCopy.DrawHitBox();
}

void C_Boss6::ChangeChargeStance()
{
	if (m_chargeCD > 0)return;
	// 次の攻撃と予告を同時に確定する。左右の向きは既存処理を使う。
	m_nextChargeState = State::surfingCharge;
	m_moveState = State::stance;
	SetAnimationPattern(AnimationPattern::Stance);
	m_chargeCD = 240;
	m_moveCnt = 60;
	m_useCnt++;
}

void C_Boss6::ChargeStance()
{
	m_chargeCD--;
	if (m_chargeCD < 0)m_chargeCD = 0;
	if (m_moveState != State::stance)return;
	Animation(1.2f, false);
	m_moveCnt--;
	if (m_moveCnt < 0) {
		if (m_nextChargeState == State::surfingCharge)StartSurfingCharge();
		SetAnimationPattern(AnimationPattern::Charge);
	}
}

void C_Boss6::StartWalk()
{
	m_moveState = State::walk;
	SetAnimationPattern(AnimationPattern::Walk);
	m_moveCnt = 60;
}


void C_Boss6::Walk()
{
	if (m_moveState != State::walk)return;
	m_lr = GetSign(m_pPlayer->GetPos().x - m_pos.x);
	m_scale = { m_size * m_lr, m_size };
	m_moveCnt--;
	if (m_moveCnt < 0)m_moveCnt = 0;

	bool chargeDist = m_chargeRange > GetDist(m_pos, m_pPlayer->GetPos());
	bool throwBottleDist = m_throwRange > GetDist(m_pos, m_pPlayer->GetPos());
	if (GetAsyncKeyState('M'))
	{
		StartThrowBottle();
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
	m_animationPattern = AnimationPattern::Walk;
	Animation();

	//if (m_moveCnt <= 0 && m_useCnt >= 3)StartThrowBottle();
	if (m_moveCnt <= 0 && chargeDist)ChangeChargeStance();
	if (m_moveCnt <= 0 && throwBottleDist && !chargeDist) StartThrowBottle();

	m_rawMove.x += (m_moveSpeed / 15) * (m_lr * m_backStep);
	m_rawMove.x = Clamp(m_rawMove.x, m_moveSpeed * fabsf(m_backStep), -m_moveSpeed * fabsf(m_backStep));

	m_move += m_rawMove;
}


void C_Boss6::StartSurfingCharge()
{
	m_moveState = State::surfingCharge;
	ResetAlreadyHit();
	m_moveCnt = 90;
	m_skillMove.x = 50;
}

void C_Boss6::SurfingCharge()
{
	if (m_moveState != State::surfingCharge)return;
	float dir = 0;
	dir = m_lr > 0 ? 135 : 45;
	m_particle.UpdateEmitterRequest(ParticleType::surfingTrail, m_handle, true, { m_pos.x,m_pos.y - 100.0f }, { 0,0 }, dir);
	m_pHit->PlayerHitCheck(this);
	m_skillMove.x *= 0.99;
	Animation(2.0f);
	m_moveCnt--;
	if (m_moveCnt < 0) {
		m_particle.UpdateEmitterRequest(ParticleType::surfingTrail, m_handle, false, m_pos, { 0,0 }, dir);
		m_skillMove = { 0,0 };
		StartTired();
	}
}

void C_Boss6::StartThrowBottle()
{
	if (m_throwBottleCD > 0)return;
	m_moveState = State::throwBottle;
	SetAnimationPattern(AnimationPattern::Stomp);
	m_throwDestPosX = 200;
	m_moveCnt = 100;
	m_throwBottleCD = 480;
	m_useCnt++;
}

void C_Boss6::ThrowBottle()
{
	m_throwBottleCD--;
	if (m_throwBottleCD < 0)m_throwBottleCD = 0;
	if (m_moveState != State::throwBottle)return;
	Animation(1.0f, false);
	m_moveCnt--;
	if (m_moveCnt % 10 == 0 && m_moveCnt < 30)
	{
		CauseThrowBottle(CHIP_SIZE * 30, 300, BOTTLE_GRAVITY, BOTTLE_SPEED, CalcThrowAngle(m_throwDestPosX, m_lr));
		m_throwDestPosX += 200;
	}
	if (m_moveCnt <= 0)
	{
		StartTired();
	}
}

float C_Boss6::CalcThrowAngle(float a_destPosX, float dir) const
{
	float angle = 0;

	angle = asin(((a_destPosX * BOTTLE_GRAVITY) / pow(BOTTLE_SPEED, 2))) / 2;
	return (ToRadians(90.0f) - angle) * dir;
}

void C_Boss6::StartTired(int a_tiredTime)
{
	m_moveState = State::tired;
	m_skillMove = { 0,0 };
	m_moveCnt = a_tiredTime;
}

void C_Boss6::Tired()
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

void C_Boss6::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
	a_pPlayer->TakeDamage(m_atk, this, 30, { 5.0f * m_lr, 0.5f }, 10);
}

//void C_Boss6::InitAttackWarnings()
//{
//	const char* warningFiles[] = {
//		"Src/Boss/Texture/Warning/BossWarning_Dash.png",
//		"Src/Boss/Texture/Warning/BossWarning_Jump.png",
//		"Src/Boss/Texture/Warning/BossWarning_Earthquake.png",
//		"Src/Boss/Texture/Warning/BossWarning_LandShake.png",
//	};
//	static_assert(std::size(warningFiles) == std::tuple_size<decltype(m_attackIcons)>::value, "Warning texture count mismatch");
//	// 初期化時に準備し、攻撃中や描画中には読み込まない。
//	for (size_t i = 0; i < m_attackIcons.size(); ++i)
//	{
//		m_attackIcons[i].Release();
//		if (!m_attackIcons[i].Load(warningFiles[i]))
//		{
//			OutputDebugStringA("Goat attack warning texture load failed: ");
//			OutputDebugStringA(warningFiles[i]);
//			OutputDebugStringA("\n");
//		}
//	}
//}


void C_Boss6::Release()
{
	for (auto itr = m_bottle.begin(); itr != m_bottle.end(); )
	{
		(*itr)->Release();

		if (itr == m_bottle.end())
		{
			break;
		}
		++itr;
	}
	m_particle.ResetBossParticle(m_handle);
	//for (auto& icon : m_attackIcons) icon.Release();
	C_BossBase::Release();
}


//KdTexture* C_Boss6::GetAttackWarningTexture()
//{
//	switch (GetAttackWarningType())
//	{
//	case BossAttackWarningType::Dash: return &m_attackIcons[0];
//	case BossAttackWarningType::Jump: return &m_attackIcons[1];
//	case BossAttackWarningType::Earthquake: return &m_attackIcons[2];
//	case BossAttackWarningType::LandShake: return &m_attackIcons[3];
//	default: return nullptr;
//	}
//}


//BossAttackWarningType C_Boss6::GetAttackWarningType() const
//{
//	if (!m_bAlive || m_hp <= 0) return BossAttackWarningType::None;
//	switch (m_moveState)
//	{
//	case State::stance:
//		return m_nextChargeState == State::jumpCharge ? BossAttackWarningType::Jump : BossAttackWarningType::Dash;
//	case State::dashCharge: return BossAttackWarningType::Dash;
//	case State::jumpCharge: return BossAttackWarningType::Jump;
//	case State::earthquake: return BossAttackWarningType::Earthquake;
//	case State::landShake: return BossAttackWarningType::LandShake;
//	default: return BossAttackWarningType::None;
//	}
//}
