#include "PlayerBase.h"
#include"Cursor/Cursor.h"
#include <cmath>
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"
#include"Gear/GearBase.h"
#include"Application/Scene.h"
#include "Pch.h"

void C_PlayerBase::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Cursor* a_pCursor, C_UIManager* a_pUIManager)
{
	//移動
	m_bAlive = true;
	m_pos = { 0,0 };
    m_move = { 0,0 };
	m_scale = { 1.0f ,1.0f };
    m_damageInvincibleFrames = 0;
    m_dashDodged = false;
    ReleaseBind();
	m_skillMove = { 0,0 };
	m_speed = 10;
	m_bJump = false;
	//基本ステータス
	m_Level = 1;
	//特殊ステータス
	m_playerStatus.lifStl = 0;
	m_playerStatus.msUP = 0;
	m_playerStatus.hpRegene = 0;
	m_playerStatus.crtDmgP = 200;
	m_playerStatus.crtRate = 0;
	m_playerStatus.skillHaste=0;
	m_playerStatus.increasedASP = 0;
	m_playerStatus.effectResistance = 0;
	m_playerStatus.skillDamageIncreaseP = 0;
	m_totalStatus = { 0,0,0,0,0,0,0,0,0,0,0,0 };
	m_gearStatus = { 0,0,0,0,0,0,0,0,0,0,0,0 };
	m_dealtDmg = 0;
	m_hurtDmg = 0;
	//クラスポイント
	SetHitClass(a_pHit);
	SetCameraClass(a_pCamera);
	SetCursorClass(a_pCursor);
	m_angle = 0.0f;
	SetUIManagerClass(a_pUIManager);
	//装備
	for (int i = 0; i < PLAYER_GEAR_NUM; i++) {
		m_pGear[i] = nullptr;
		m_bPlayerGearOpen[i] = false;
	}
	m_bPlayerGearOpen[0] = true;
	m_bPlayerGearOpen[1] = true;
	m_bPlayerGearOpen[2] = true;
	m_bPlayerGearOpen[3] = true;
	//スキル
	m_pSkillA = nullptr;
	//状態異常
	m_effect.Init(this, a_pUIManager);

}

void C_PlayerBase::Update()
{
}

void C_PlayerBase::Draw()
{
	if (!m_bAlive)return;
	if (!m_bDrawFlg) goto DrawEnd;
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		if (m_pGear[i]) m_pGear[i]->DrawBackPlayer();
	}
	//if (m_damageInvincibleFrames > 0 && (m_damageInvincibleFrames / 4) % 2 == 0) return;
	//カメラ座標修正
	SHADER.m_spriteShader.SetMatrix(m_mat);
	//SHADER.m_spriteShader.DrawTex(
	//	m_pTex, Math::Rectangle(600*(int)m_moveAnimCount, 600*m_moveMode, 600, 600), 1.0f);
	Math::Color color = { 1,1,1,1 };
	if (m_damageInvincibleFrames > 0)color = { 0.5,0.5,0.9,1 };
	Math::Rectangle srcRect = { 600 * (int)m_moveAnimCount,600 * m_moveMode,600,600 };	//テクスチャ座標
	const int pattern = m_animationPattern >= 0 && m_animationPattern < static_cast<int>(m_pTextureArray.size())
		? m_animationPattern : 0;
	const auto& frames = m_pTextureArray[pattern];
	if (!frames.empty())
	{
		const int frame = m_animationFrame >= 0 && m_animationFrame < static_cast<int>(frames.size())
			? m_animationFrame : 0;
		DrawTexFromTex(frames[frame].get(), m_mat, color);
	}
DrawEnd:;
	//DrawAtk();
	//DrawHitBox();
	//m_sword.Draw(m_pAtkTex);

	//ギアの描画
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		if (m_pGear[i]) m_pGear[i]->Draw();
	}
}

void C_PlayerBase::Release()
{
	for(auto& row : m_pTextureArray)
	{
		for(auto& col : row)
		{
			if(col) col->Release();
		}
	}

	for(auto& gear : m_pGear)
	{
		if(gear) gear = nullptr;
	}
}

void C_PlayerBase::GearUpdate()
{
	// Q・E の発動を先に確定し、分身の着地・消滅フレームがスロット順に依存しないようにする。
	if (m_pGear[0] && (m_bCanGearActive || m_pGear[0]->OwnsActivation(m_pAnotherGear)) && KEY.GetKeyPress('Q')) m_pGear[0]->OpeningActiveGear();
	if (m_pGear[1] && (m_bCanGearActive || m_pGear[1]->OwnsActivation(m_pAnotherGear)) && KEY.GetKeyPress('E')) m_pGear[1]->OpeningActiveGear();

	for (int i = 0; i < PLAYER_GEAR_NUM; ++i)
	{
		auto& gear = m_pGear[i];
		if (!gear) continue;
		if (gear->PassiveTiming()) gear->OncePassiveGear();
		if (i < 2) gear->WhileActiveGear();
		gear->WhilePassiveGear();
		gear->UpdateCD();
		gear->Update();
	}
}

//装備が攻撃HIT時に発動する処理
void C_PlayerBase::GearOnHitBoss(C_BossBase* a_pBoss)
{
	int  dmg = 0;
	for(int i = 0; i < PLAYER_GEAR_NUM; i++) {
		if (m_pGear[i] != nullptr) {
			dmg += m_pGear[i]->OnBossHitGear(a_pBoss);
		}
	}
	Math::Vector2 uiPos = (a_pBoss->GetPos() + m_pos) * 0.5f;
	bool direction = a_pBoss->GetPos().x > m_pos.x;
	a_pBoss->TakeDamage(dmg, false, true);
	//m_pUIManager->CreateGearDamageUI((int)dmg, { uiPos.x,uiPos.y + 30 }, direction, false);
}

void C_PlayerBase::GearOnHitEnemy(EnemyBase* a_pEnemy)
{
	int  dmg = 0;
	for(int i = 0; i < PLAYER_GEAR_NUM; i++) {
		if (m_pGear[i] != nullptr) {
			dmg += m_pGear[i]->OnEnemyHitGear(a_pEnemy);
		}
	}
	Math::Vector2 uiPos = (a_pEnemy->GetPos() + m_pos) * 0.5f;
	bool direction = a_pEnemy->GetPos().x > m_pos.x;
	a_pEnemy->TakeDamage(dmg, m_pos.x, false, true);
	//m_pUIManager->CreateGearDamageUI((int)dmg, { uiPos.x,uiPos.y + 30 }, direction, false);
}

void C_PlayerBase::OnSkillDamageGear(HitBase* hit, float a_damage)
{
	for (int i = 0; i < PLAYER_GEAR_NUM; i++) {
		if (m_pGear[i] != nullptr) {
			m_pGear[i]->OnSkillDamageGear(hit, a_damage);
		}
	}
}


bool C_PlayerBase::TryBlockHitWithGear()
{
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		if (m_pGear[i] == nullptr)continue;
		if (m_pGear[i]->TryBlockIncomingHit())return true;
	}
	return false;
}

void C_PlayerBase::ResetGearStage()
{
	ReleaseBind();
	ResetDealtDamage();
	ResetHurtDamage();
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		{
			if (m_pGear[i] != nullptr)
			{
				m_pGear[i]->ResetStage();
			}
		}
	}
}


//スキル更新
void C_PlayerBase::SkillUpdate()
{
	if(m_pSkillA==nullptr) return;
	m_pSkillA->WhileActiveSkill();
	m_pSkillA->UpdateCooldown();
}

//防御力計算
float C_PlayerBase::DefCalc(float a_DMG, float a_DEF, float a_penet)
{
	return a_DMG * (100 / (100 + (a_DEF * ((100 - a_penet) / 100))));
}

//HPリジェネ
void C_PlayerBase::HPRegeneCalc()
{
	//一秒に一回回復
	m_HPRegeneCD--;
	if (m_HPRegeneCD <= 0) {
		m_HPRegeneCD = 0;
	}
	if (m_HPRegeneCD > 0)return;

	m_hpRegeneBuffer += m_totalStatus.hpRegene;
	if(m_hpRegeneBuffer >= 1.0f)
	{
		Heal((int)m_hpRegeneBuffer);
		m_hpRegeneBuffer -= (int)m_hpRegeneBuffer;
	}
	m_HPRegeneCD = 60;
	return;
}

Math::Vector2 C_PlayerBase::MoveSpeedCalc(Math::Vector2 a_move)
{
	if (m_totalStatus.msUP >= 0) 
	{
		return { a_move.x * (1 + m_totalStatus.msUP / 100.0f), a_move.y };
	}
	else if(m_totalStatus.msUP < 0)
	{
		return { a_move.x * (1 - fabs(m_totalStatus.msUP) / 100.0f), a_move.y };
	}
}

//クリティカルかどうか判定
bool C_PlayerBase::isCritical()
{
	if (rand() % 100 + 1 <= m_totalStatus.crtRate) {
		return true;
	}
	else
	{
		return false;
	}
}

//クリティカル
float C_PlayerBase::CrtDmgCalc()
{
	if (rand() % 100 + 1 <= m_totalStatus.crtRate) {
		return m_totalStatus.atk * (m_totalStatus.crtDmgP / 100);
	}
	else
	{
		return m_totalStatus.atk;
	}
}

//攻撃ダメージ計算(クリティカル)
float C_PlayerBase::DmageCalc(bool a_isCritical)
{
	if (a_isCritical)
	{
		return m_totalStatus.atk* (m_totalStatus.crtDmgP / 100);
	}
	return m_totalStatus.atk;
}

//スキルダメージ計算
float C_PlayerBase::SkillDmageCalc(float a_damage)
{
	if (m_totalStatus.skillDamageIncreaseP >= 0) {
		return a_damage * (m_totalStatus.skillDamageIncreaseP / 100.0f + 1);
	}
	else if (m_totalStatus.skillDamageIncreaseP < 0)
	{
		return a_damage * (1 - fabs(m_totalStatus.skillDamageIncreaseP) / 100.0f);
	}
	return a_damage;

}


void C_PlayerBase::LifeSteal(float a_damage)
{
	if((a_damage * (m_totalStatus.lifStl / 100.0f)) <= 0) return;
	Heal(a_damage * (m_totalStatus.lifStl / 100.0f));
}

//装備のポインタをセットする関数
void C_PlayerBase::SetPlayerGear(int a_index, std::unique_ptr<C_GearBase> a_pGear)
{
	if (a_index < 0 || a_index >= PLAYER_GEAR_NUM) return;
	if (m_pGear[a_index])
	{
		m_pGear[a_index]->ResetStage();
	}

	m_pGear[a_index].reset();
	m_pGear[a_index] = nullptr;
	m_pGear[a_index] = std::move(a_pGear);
	m_pGear[a_index]->Init(this, m_pUIManager);
}


//攻撃速度計算
float C_PlayerBase::AtkSpeedCalc()
{
	if(m_totalStatus.increasedASP>=0){
		return 60/(m_atkSpeed + m_atkSpeed * m_totalStatus.increasedASP/100);
	}
	else if(m_totalStatus.increasedASP<0){
		return 60 / (m_atkSpeed * fabs( m_totalStatus.increasedASP)/100);
	}
		
}

void C_PlayerBase::Bind(const HitBase* owner)
{
    if (!owner || !m_bAlive || m_bindOwner || IsDashing()) return;
    m_bindOwner = owner;
    m_bindHits = 0;
    m_move.x = 0;
    m_knockBackMove = {0, 0};
}

//キー操作
void C_PlayerBase::PlayerInput()
{
	m_moveMode = E_MoveMode::stand;
	if (!m_bAlive)return;
	if (m_bDef)return;
	if (!m_bCanInput)return;
	if (!m_bindOwner && (KEY.GetKeyPress(VK_RIGHT) || KEY.GetKeyPress('D')))
	{
		if (m_moveMode != E_MoveMode::attacking&&m_moveMode != E_MoveMode::defense && !m_bHitRect.right)
		{
			m_move.x += m_moveSpeed;
			m_moveMode = E_MoveMode::run;
			m_direction = 1;
		}
	}
	
	if (!m_bindOwner && (KEY.GetKeyPress(VK_LEFT) || KEY.GetKeyPress('A')))
	{
		if (m_moveMode != E_MoveMode::attacking&&m_moveMode != E_MoveMode::defense && !m_bHitRect.left)
		{
			m_move.x -= m_moveSpeed;
			m_moveMode = E_MoveMode::run;
			m_direction = -1;
		}
	}
	
	if(KEY.GetKeyPress(VK_SPACE))
	{
		if (!m_bindOwner) {
			if (!m_bJump)
			{
				m_bJump = true;
				m_bJumping = true;
				m_move.y = m_JumpPower;
			}
		}
	}
	

	if (!m_bindOwner && (KEY.GetKeyPress(VK_SHIFT))) {
		
		if(m_pSkillA) m_pSkillA->OnceActiveSkill();
	}

	if (KEY.GetKeyPress(VK_LBUTTON) && m_AttackDelay==0)
	{
		// 左クリック時の処理(攻撃)
		if (m_moveMode == E_MoveMode::defense)return;
		PlayerAtk();
	}

	if (KEY.GetKeyPress(VK_RBUTTON))
	{
		// 右クリック時の処理(防御)
		if (m_moveMode == E_MoveMode::attacking)return;
		PlayerDef();
		m_moveMode = E_MoveMode::defense;
	}

}

//行列合成
void C_PlayerBase::CalcMat()
{
	m_mat = CalcDrawMatrix();

	m_AtkTransMat = Math::Matrix::CreateTranslation(
		m_AtkPos.x - m_pCamera->GetPos().x, m_AtkPos.y - m_pCamera->GetPos().y, 0);
	m_AtkScaleMat = Math::Matrix::CreateScale(m_scale.x, m_scale.y, 1);
	m_AtkMat = m_AtkScaleMat * m_AtkTransMat;
}

void C_PlayerBase::MatrixUpdate()
{
	m_mat = CalcDrawMatrix();
}


//アニメーション
void C_PlayerBase::AnimationUpdate()
{
	m_moveAnimCount += 0.15f * ((m_totalStatus.msUP + 100) / 100.0f);

	if (m_direction == 1)m_animationPattern = 0;
	else if (m_direction == -1)m_animationPattern = 2;
	if (m_moveMode == E_MoveMode::run)m_animationPattern += 1;

	if (m_pTextureArray.size() <= m_animationPattern)
		m_animationPattern = m_pTextureArray.size() - 1;
	if (m_animationPattern < 0) m_animationPattern = 0;
	
	if (m_moveAnimCount > 1.0f)
	{
		m_moveAnimCount = 0;
		m_animationFrame++;
		if (m_animationFrame >= m_pTextureArray[m_animationPattern].size())
		{
			m_animationFrame = 0;
		}
	}
	if(m_moveAnimCount < 0.0f)
	{
		m_moveAnimCount = 1.0f;
		m_animationFrame--;
		if (m_animationFrame < 0)
		{
			m_animationFrame = m_pTextureArray[m_animationPattern].size() - 1;
		}
	}
}

void C_PlayerBase::LoadTextureArray()
{
	string  a_path = "Src/Player/Texture/Player/Player";
	int i = 0;
	while (1)
	{
		int j = 0;
		vector<unique_ptr<KdTexture>> tempRow;
		while (1)
		{
			unique_ptr<KdTexture> tex = std::make_unique<KdTexture>();
			if (!tex->Load(a_path + "[" + std::to_string(i) + "][" + std::to_string(j) + "].png")) break;
			tempRow.push_back(std::move(tex));
			j++;
		}
		if (tempRow.empty()) break;
		m_pTextureArray.push_back(std::move(tempRow));
		i++;
	}
}

//通常攻撃
void C_PlayerBase::PlayerAtk()
{
	if (!m_bAlive || m_AttackDelay != 0)return;
	m_moveMode = E_MoveMode::attacking;
	m_maxAtkCount = 10;
	m_AtkCount = m_maxAtkCount;
	m_atkAnimCount = 0;
	m_bAtk = true;
	m_AttackDelay = AtkSpeedCalc();
	// 攻撃開始時に一度だけ数える。命中や長押しのフレーム数は使わない。
	if (m_bindOwner && ++m_bindHits >= 2) ReleaseBind();
}

void C_PlayerBase::InitAtk()
{
	m_AtkCount = 0;
	m_atkAnimCount = 0;
	m_AttackDelay = 0;
	m_bAtk = false;

}

void C_PlayerBase::UpdateAtk()
{
	m_AttackDelay--;
	if (m_AttackDelay <= 0)
	{
		m_AttackDelay = 0;
		m_atkAnimCount = 0;
		
	}
	if (!m_bAtk)return;
	m_animationPattern = 1;
	m_atkAnimCount = (4 - m_AttackDelay / AtkSpeedCalc() * 4) * 2.0f;
	if (m_atkAnimCount >= 4)
	{
		m_atkAnimCount = 0;
		m_bAtk = false;
		m_animationPattern = 0;
		m_moveMode = E_MoveMode::stand;
		m_pScene->SetSlowMotion(false);
	}
}

void C_PlayerBase::DrawAtk()
{
	if (!m_bAtk)return;
	SHADER.m_spriteShader.SetMatrix(m_AtkMat);
	SHADER.m_spriteShader.DrawTex(
		m_pAtkTex, Math::Rectangle(0, 0, 64, 64), 1.0f);

}

//防御処理
void C_PlayerBase::PlayerDef()
{
	m_bDef = true;
	m_bParry = true;
	m_moveAnimCount = 0;
	m_ParryTime = 0;
}

void C_PlayerBase::InitDef()
{
	m_bDef = false;
	m_bParry = false;
	m_ParryTime = 0;
}

void C_PlayerBase::UpdateDef()
{
	if (!m_bDef)return;
	//if (m_moveAnimCount >= 4)m_bParry = true;
	if (m_bParry)
	{
		m_ParryTime++;
	}
	if(m_ParryTime >= m_ParrytimeMax)
	{
		//m_bDef = false;
		m_bParry = false;
		m_ParryTime = 0;
		
	}
	if (KEY.GetKeyPress(VK_RBUTTON)) {
		m_bDef = true;
		if (m_moveAnimCount >= 3.0)m_moveAnimCount = 3;
	}
	else if (!m_bParry)
	{
		m_bDef = false;
		m_moveMode = E_MoveMode::stand;
	}

}

//パリィ処理
void C_PlayerBase::PlayerParry(HitBase* a_pHit)
{
	if (!m_bDef || !m_bParry)return;
	m_bDef = false;
	m_bParry = false;
	PlayerAtk();
	m_pScene->SetSlowMotion(true);
}

void C_PlayerBase::ExpUpdate()
{
	if (m_Exp >= m_NextLvExp+m_ExpUp*(m_Level-1))
	{
		m_Level++;
		m_Exp -= m_NextLvExp;
		//ステータス上昇
		m_Hp = m_LevelUpHp;
	}
}

void C_PlayerBase::StatusUpdate()
{
	CalcGearStatus();
	m_playerStatus.maxHp = m_baseHp + (m_Level - 1) * m_LevelUpHp;
	m_playerStatus.atk = m_baseAtk + (m_Level - 1) * m_LevelUpAtk;
	m_playerStatus.def = m_baseDef + (m_Level - 1) * m_LevelUpDef;
	m_baseStatus = m_playerStatus + m_gearStatus;
	//ステータス制限
	m_baseStatus.maxHp = Clamp(m_baseStatus.maxHp, 999, 1);
	m_baseStatus.maxHp = Clamp(m_baseStatus.maxHp, 999, 1);
	m_baseStatus.lifStl = Clamp(m_baseStatus.lifStl, 100, 0);
	m_baseStatus.atk = Clamp(m_baseStatus.atk, 999, 1);
	m_baseStatus.def = Clamp(m_baseStatus.def, 999, 0);
	m_baseStatus.skillHaste = Clamp(m_baseStatus.skillHaste, 999, 0);
	m_baseStatus.increasedASP = Clamp(m_baseStatus.increasedASP, 999, -50);
	m_baseStatus.crtRate = Clamp(m_baseStatus.crtRate, 100, 0);
	m_baseStatus.lifStl = Clamp(m_baseStatus.lifStl, 999, 0);
	m_baseStatus.msUP = Clamp(m_baseStatus.msUP, 999, -50);
	m_baseStatus.skillDamageIncreaseP = Clamp(m_baseStatus.skillDamageIncreaseP, 999, -50);

	//装備のステータスを加算
	m_totalStatus = m_baseStatus + m_gearBonusStatus;
	//ステータス制限
	m_totalStatus.maxHp = Clamp(m_totalStatus.maxHp, 999, 1);
	m_totalStatus.lifStl = Clamp(m_totalStatus.lifStl, 100, 0);
	m_totalStatus.atk = Clamp(m_totalStatus.atk, 999, 1);
	m_totalStatus.def = Clamp(m_totalStatus.def, 999, 0);
	m_totalStatus.skillHaste = Clamp(m_totalStatus.skillHaste, 999, 0);
	m_totalStatus.increasedASP = Clamp(m_totalStatus.increasedASP, 999, -50);
	m_totalStatus.crtRate = Clamp(m_totalStatus.crtRate, 100, 0);
	m_totalStatus.lifStl = Clamp(m_totalStatus.lifStl, 999, 0);
	m_totalStatus.msUP = Clamp(m_totalStatus.msUP, 999, -50);
	m_totalStatus.skillDamageIncreaseP = Clamp(m_totalStatus.skillDamageIncreaseP, 999, -50);
	
	//HPリジェネ
	HPRegeneCalc();

	m_totalStatus.atk *= m_effect.GetAtkRatio();
	m_totalStatus.def *= m_effect.GetDefRatio();
	
}

void C_PlayerBase::CalcGearStatus()
{
	m_gearStatus = { 0,0,0,0,0,0,0,0 };
	for (int i = 0; i < PLAYER_GEAR_NUM; ++i)
	{
		if (m_pGear[i] != nullptr)
		{
			m_gearStatus += m_pGear[i]->GetGearStatus();
		}
	}
	m_gearBonusStatus = { 0,0,0,0,0,0,0,0 };
	for (int i = 0; i < PLAYER_GEAR_NUM; ++i)
	{
		if (m_pGear[i] != nullptr)
		{
			m_gearBonusStatus += m_pGear[i]->GetGearBonusStatus();
		}
	}
}

void C_PlayerBase::MoveUpdate()
{
	m_knockBackMove = {
		m_knockBackMove.x * 0.9f,
		m_knockBackMove.y - GRAVITY,
	};
	if (fabsf(m_knockBackMove.x) < 1.0f)m_knockBackMove.x = 0.0f;
	m_knockBackMove.y = std::max(m_knockBackMove.y, 0.0f);
	m_move += m_knockBackMove;
	//MoveSpeedCalc(m_move, m_totalStatus.msUP);
	m_move = MoveSpeedCalc(m_move);
	m_move += m_skillMove;
	if (m_bindOwner)
	{
		m_move.x = 0;
		m_move.y = std::min(0.0f, m_move.y);
	}
}

float C_PlayerBase::TakeDamage(float rawDamage, HitBase* a_pHit, int a_invincibleTime, Math::Vector2 a_knockBackVec, float a_knockBackPower, bool a_trueDmg)
{
	if (!m_bAlive || m_Hp <= 0 || !std::isfinite(rawDamage) || !(rawDamage >= 0) || !std::isfinite(m_totalStatus.def) || m_bInvincible) return false;
    if (IsDashing())
    {
        // 既存の無敵やパリィを除き、1回の Dash につき一度だけ直接開始する。
        if (!m_dashDodged && a_pHit != nullptr && m_damageInvincibleFrames <= 0
            && !m_bParry && m_pScene != nullptr)
        {
            m_dashDodged = true;
            m_pScene->StartDodgeSlowMotion();
        }
        return 0.0f; // HP・ノックバック・毒針の中毒処理へ進めない。
    }

	//trueだったらダメージくらわない
	if (TryBlockHitWithGear())return 0.0f;

	//if (m_bParry) { PlayerParry(a_pHit); m_damageInvincibleFrames = 30; return true; }
 	if(m_damageInvincibleFrames > 0)
	{
		m_damageInvincibleFrames -= a_invincibleTime / 2.0f;
		m_damageInvincibleFrames -= rawDamage / 2;
		m_damageInvincibleFrames = std::max(0, m_damageInvincibleFrames);
		return 0.0f;
	}
	m_damageInvincibleFrames = std::max(a_invincibleTime, m_damageInvincibleFrames);
	float damage;
	const int oldHp = m_Hp;
	//ガード時ダメージを軽減
	if (m_bDef)
	{
		damage = a_trueDmg ? rawDamage : DefCalc(rawDamage, std::max(0.0f, m_totalStatus.def), 0.0f) / 2.0f;
	}
	else
	{
		damage = a_trueDmg ? rawDamage : DefCalc(rawDamage, std::max(0.0f, m_totalStatus.def), 0.0f);
	}
	if (EnemyBase* pEnemy = dynamic_cast<EnemyBase*>(a_pHit))
	{
		for (int i = 0; i < PLAYER_GEAR_NUM; ++i)
		{
			if (m_pGear[i] != nullptr)
			{
				damage = m_pGear[i]->OnHurtEnemyGear(pEnemy, damage);
			}
		}
	}
	if (C_BossBase* pBoss = dynamic_cast<C_BossBase*>(a_pHit))
	{
		for (int i = 0; i < PLAYER_GEAR_NUM; ++i)
		{
			if (m_pGear[i] != nullptr)
			{
				damage = m_pGear[i]->OnHurtBossGear(pBoss, damage);
			}
		}
	}
	damage = std::max(0.0f, damage);
	m_Hp = std::max(0, m_Hp - (int)damage);
	const int actualDamage = oldHp - m_Hp;
	if (actualDamage >= 0 && m_pUIManager != nullptr)
	{
		m_pUIManager->CreateEnemyDamageUI(
			actualDamage,
			m_pos + Math::Vector2(0.0f, 60.0f),
			true,
			false);
	}
	
	if (m_Hp == 0)
	{
		ReleaseBind();
		m_bAlive = false;
		m_move = { 0.0f, 0.0f };
		m_skillMove = { 0.0f, 0.0f };
	}
	KnockBack(a_knockBackVec, a_knockBackPower);
	m_hurtDmg += actualDamage;
	return damage;
}

bool C_PlayerBase::Heal(float a_heal)
{
	if (!m_bAlive || m_Hp <= 0 || !std::isfinite(a_heal) || !(a_heal > 0)) return false;
	if (m_Hp == m_totalStatus.maxHp)
	{
		return true;
	}
	m_Hp = std::min(m_totalStatus.maxHp, m_Hp + (int)a_heal);
	if (m_pUIManager != nullptr)
		m_pUIManager->CreateRecoveryUI(a_heal, { m_pos.x, m_pos.y + 20 });
	return false;
}

void C_PlayerBase::KnockBack(Math::Vector2 a_vec, float a_power)
{
	Math::Vector2 knockBackMove = a_vec * a_power;
	if(!m_bAlive || m_Hp <= 0) return;
	if (m_move.y > knockBackMove.y / 2)knockBackMove.y = knockBackMove.y / 2;
	m_knockBackMove = knockBackMove;
}

bool C_PlayerBase::IsDashing() const
{
    const auto* dash = dynamic_cast<const C_DashSkill*>(m_pSkillA.get());
    return m_bAlive && dash != nullptr && dash->IsDashing();
}
