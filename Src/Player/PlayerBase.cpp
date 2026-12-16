#include "PlayerBase.h"
#include"Cursor/Cursor.h"
#include <cmath>
#include"UI/UIManager.h"
#include"Enemy/EnemyBase.h"
#include"Boss/BossBase.h"
#include"Gear/GearBase.h"
#include"Application/Scene.h"

void C_PlayerBase::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Cursor* a_pCursor, C_UIManager* a_pUIManager)
{
	//移動
	m_bAlive = true;
	m_pos = { 0,0 };
    m_move = { 0,0 };
	m_scale = { 1 / 5.0f,1 / 5.0f };
    m_damageInvincibleFrames = 0;
    m_dashDodged = false;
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
	m_playerStatus.dropRateBoostP = 0;
	m_status = { 0,0,0,0,0,0,0,0,0,0,0,0 };
	m_gearStatus = { 0,0,0,0,0,0,0,0,0,0,0,0 };
	//クラスポイント
	SetHitClass(a_pHit);
	SetCameraClass(a_pCamera);
	SetCursorClass(a_pCursor);
	m_angle = 0.0f;
	SetUIManagerClass(a_pUIManager);
	//装備
	m_pGearA=nullptr;
	m_pGearB=nullptr;
	m_pGearC = nullptr;
	m_pGearD = nullptr;
	m_pGearE = nullptr;
	m_pGearF = nullptr;
	//スキル
	m_pSkillA = nullptr;
	//状態異常
	m_effect.InitPlayer(this, a_pUIManager);
}

void C_PlayerBase::Update()
{
    if (!m_bAlive) { m_move = { 0, 0 }; return; }
    if (m_damageInvincibleFrames > 0) --m_damageInvincibleFrames;
	m_move.x = 0.0f;
	m_move.y -= GRAVITY;

	GearUpdate();
	PlayerInput();
	UpdateAtk();
	UpdateDef();
	m_effect.UpdatePlayer();
	if (m_pCursor->GetMousePos().x > 0) {
		m_scale.x = fabsf(m_scale.x);
	}
	else
	{
		m_scale.x = -fabsf(m_scale.x);
	}
	
	m_move += m_knockBackMove;
	m_knockBackMove = {0,0};
	m_move += m_skillMove;
	//当たり判定
	m_pHit->MapHitCheck(this);
	m_bJump = !m_bHitRect.bottom;
	m_pHit->EnemyHitCheck(this);
	m_pHit->BossHitCheck(this);

	//座標確定
	m_pos += m_move;
	m_AtkPos = { m_pos.x + (m_scale.x * 55),m_pos.y};

	if (m_pos.y <= -1000) {
		m_pos = { 0,0 };
        m_move.y = 0.0f;
	}
	CalcMat();
}

void C_PlayerBase::Draw()
{
	if (!m_bAlive)return;
    if (m_damageInvincibleFrames > 0 && (m_damageInvincibleFrames / 4) % 2 == 0) return;
	//カメラ座標修正

	SHADER.m_spriteShader.SetMatrix(m_mat);
	SHADER.m_spriteShader.DrawTex(
		m_pTex, Math::Rectangle(0, 0, 64, 64), 1.0f);
	DrawAtk();
}

void C_PlayerBase::GearUpdate()
{
	m_gearStatus = { 0,0,0,0,0,0,0,0 };

	if (m_pGearA == nullptr) goto EndA;
	if(m_pGearA->PassiveTiming()) m_pGearA->OncePassiveGear();
	if(GetAsyncKeyState('Q') & 0x8000)m_pGearA->OpeningActiveGear();
	m_pGearA->WhileActiveGear();
	m_pGearA->WhilePassiveGear();
	m_pGearA->UpdateCD();
EndA:;

	if(m_pGearB == nullptr) goto EndB;
	if(m_pGearB->PassiveTiming()) m_pGearB->OncePassiveGear();
	if (GetAsyncKeyState('E') & 0x8000)m_pGearB->OpeningActiveGear();
	m_pGearB->WhileActiveGear();
	m_pGearB->WhilePassiveGear();
	m_pGearB->UpdateCD();
EndB:;
	if (m_pGearC == nullptr) goto EndC;
	if (m_pGearC->PassiveTiming()) m_pGearC->OncePassiveGear();
	m_pGearC->WhilePassiveGear();
	m_pGearC->UpdateCD();
EndC:;
	if (m_pGearD == nullptr) goto EndD;
	if (m_pGearD->PassiveTiming()) m_pGearD->OncePassiveGear();
	m_pGearD->WhilePassiveGear();
	m_pGearD->UpdateCD();
EndD:;
	if (m_pGearE == nullptr) goto EndE;
	if (m_pGearE->PassiveTiming()) m_pGearE->OncePassiveGear();
	m_pGearE->WhilePassiveGear();
	m_pGearE->UpdateCD();
EndE:;
	if (m_pGearF == nullptr) goto EndF;
	if (m_pGearF->PassiveTiming()) m_pGearF->OncePassiveGear();
	m_pGearF->WhilePassiveGear();
	m_pGearF->UpdateCD();
EndF:;
}

//装備が攻撃HIT時に発動する処理
void C_PlayerBase::GearOnHitBoss(C_BossBase* a_pBoss)
{
	int  dmg = 0;
	if (m_pGearA != nullptr) {
		dmg += m_pGearA->OnBossHitGear(a_pBoss);
	}
	if (m_pGearB != nullptr) {
		dmg += m_pGearB->OnBossHitGear(a_pBoss);
	}
	if (m_pGearC != nullptr) {
		dmg += m_pGearC->OnBossHitGear(a_pBoss);
	}
	if (m_pGearD != nullptr) {
		dmg += m_pGearD->OnBossHitGear(a_pBoss);
	}
	if (m_pGearE != nullptr) {
		dmg += m_pGearE->OnBossHitGear(a_pBoss);
	}
	if (m_pGearF != nullptr) {
		dmg += m_pGearF->OnBossHitGear(a_pBoss);
	}
	Math::Vector2 uiPos = (a_pBoss->GetPos() + m_pos) * 0.5f;
	bool direction = a_pBoss->GetPos().x > m_pos.x;
	m_pUIManager->CreateGearDamageUI((int)dmg, { uiPos.x,uiPos.y + 30 }, direction, false);
}

void C_PlayerBase::GearOnHitEnemy(EnemyBase* a_pEnemy)
{
	int  dmg = 0;
	if (m_pGearA != nullptr) {
		dmg += m_pGearA->OnEnemyHitGear(a_pEnemy);
	}
	if (m_pGearB != nullptr) {
		dmg += m_pGearB->OnEnemyHitGear(a_pEnemy);
	}
	if (m_pGearC != nullptr) {
		dmg += m_pGearC->OnEnemyHitGear(a_pEnemy);
	}
	if (m_pGearD != nullptr) {
		dmg += m_pGearD->OnEnemyHitGear(a_pEnemy);
	}
	if (m_pGearE != nullptr) {
		dmg += m_pGearE->OnEnemyHitGear(a_pEnemy);
	}
	if (m_pGearF != nullptr) {
		dmg += m_pGearF->OnEnemyHitGear(a_pEnemy);
	}
	Math::Vector2 uiPos = (a_pEnemy->GetPos() + m_pos) * 0.5f;
	bool direction = a_pEnemy->GetPos().x > m_pos.x;
	m_pUIManager->CreateGearDamageUI((int)dmg, { uiPos.x,uiPos.y + 30 }, direction, false);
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

	m_hpRegeneBuffer += m_status.hpRegene;
	if(m_hpRegeneBuffer >= 1.0f)
	{
		Heal((int)m_hpRegeneBuffer);
		m_hpRegeneBuffer -= (int)m_hpRegeneBuffer;
	}
	m_HPRegeneCD = 60;
	return;
}

//クリティカルかどうか判定
bool C_PlayerBase::isCritical()
{
	if (rand() % 100 + 1 <= m_status.crtRate) {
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
	if (rand() % 100 + 1 <= m_status.crtRate) {
		return m_status.atk * (m_status.crtDmgP / 100);
	}
	else
	{
		return m_status.atk;
	}
}

//攻撃ダメージ計算
float C_PlayerBase::DmageCalc(bool a_isCritical)
{
	if (a_isCritical)
	{
		return m_status.atk* (m_status.crtDmgP / 100);
	}
	return m_status.atk;;
}

//装備のポインタをセットする関数
void C_PlayerBase::SetGearA(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearA.reset();
	m_pGearA = nullptr;
	m_pGearA = std::move(a_pGear);
	m_pGearA->Init(this, m_pUIManager);
}

void C_PlayerBase::SetGearB(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearB.reset();
	m_pGearB = nullptr;
	m_pGearB = std::move(a_pGear);
	m_pGearB->Init(this, m_pUIManager);
}

void C_PlayerBase::SetGearC(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearC.reset();
	m_pGearC = nullptr;
	m_pGearC = std::move(a_pGear);
	m_pGearC->Init(this, m_pUIManager);
}

void C_PlayerBase::SetGearD(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearD.reset();
	m_pGearD = nullptr;
	m_pGearD = std::move(a_pGear);
	m_pGearD->Init(this, m_pUIManager);
}

void C_PlayerBase::SetGearE(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearE.reset();
	m_pGearE = nullptr;
	m_pGearE = std::move(a_pGear);
	m_pGearE->Init(this, m_pUIManager);
}

void C_PlayerBase::SetGearF(std::unique_ptr<C_GearBase> a_pGear)
{
	m_pGearF.reset();
	m_pGearF = nullptr;
	m_pGearF = std::move(a_pGear);
	m_pGearF->Init(this, m_pUIManager);
}


//スピード加速
float C_PlayerBase::MoveSpeedCalc(float a_speed, float a_MS)
{
	return a_speed*(a_MS/100);
}

//攻撃速度計算
float C_PlayerBase::AtkSpeedCalc()
{
	return 60/(m_atkSpeed + (m_atkSpeed*m_LevelUpAtkSpeedP * (m_Level - 1))) + (m_atkSpeed * m_status.increasedASP/100);
}

//キー操作
void C_PlayerBase::PlayerInput()
{
	if (!m_bAlive)return;
	if (m_bDef)return;
	if ((GetAsyncKeyState(VK_RIGHT) & 0x8000)||(GetAsyncKeyState('D') & 0x8000))
	{
		if (m_moveMode != E_MoveMode::attacking&&m_moveMode != E_MoveMode::defense)
		{
			m_move.x += m_moveSpeed;
			m_moveMode = E_MoveMode::run;
			m_scale.x = fabsf(m_scale.x);

		}

	}
	if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000))
	{
		if (m_moveMode != E_MoveMode::attacking&&m_moveMode != E_MoveMode::defense)
		{
			m_move.x -= m_moveSpeed;
			m_moveMode = E_MoveMode::run;
			m_scale.x = -fabsf(m_scale.x);
		}

	}
	if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
		if (m_bJump == false) {
			m_bJump = true;
			m_move.y = m_JumpPower;
		}
	}
	if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {

		if(m_pSkillA) m_pSkillA->OnceActiveSkill();
	}
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000&& m_AttackDelay==0)
	{
		// 左クリック時の処理(攻撃)
		if (m_moveMode == E_MoveMode::defense)return;
		PlayerAtk();
	}
	if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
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
	m_moveAnimCount += 0.2f;
	//攻撃は別のカウントで管理する
	if (m_moveMode == E_MoveMode::attacking)
	{
		m_moveAnimCount = m_atkAnimCount;
	}
	if (m_move.x == 0 && m_moveMode != E_MoveMode::attacking && m_moveMode != E_MoveMode::defense)
	{
		m_moveMode = E_MoveMode::stand;
	}
	if (m_move.x == 0 && m_moveMode == E_MoveMode::attacking && m_bAtk == false)
	{
		//m_moveMode = E_MoveMode::stand;
	}
	if (m_moveAnimCount >= 8 && m_moveMode == E_MoveMode::run) m_moveAnimCount = 0;
	if (m_moveAnimCount >= 3 && m_moveMode == E_MoveMode::stand) m_moveAnimCount = 0;
	//if (m_moveAnimCount >= 4 && m_moveMode == E_MoveMode::attacking) m_moveAnimCount = 0;
	//if (m_moveAnimCount >= 4 && m_moveMode == E_MoveMode::defense && !(GetAsyncKeyState(VK_RBUTTON) & 0x8000))
	//{
	//	m_moveMode = E_MoveMode::stand;
	//	m_moveAnimCount = 0;
	//}
	//else if (m_moveAnimCount >= 4 &&m_moveMode == E_MoveMode::defense)
	//{
	//	m_moveAnimCount = 3.8;
	//}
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
	m_atkAnimCount = (4 - m_AttackDelay / AtkSpeedCalc() * 4) * 2.0f;
	if (m_atkAnimCount >= 4)
	{
		m_atkAnimCount = 0;
		m_bAtk = false;
		m_moveMode = E_MoveMode::run;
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
	if (GetAsyncKeyState(VK_RBUTTON) & 0x8000) {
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
	m_status = m_playerStatus + m_gearStatus;
	//HPリジェネ
	HPRegeneCalc();

	m_status.atk *= m_effect.GetAtkRatio();
	m_status.def *= m_effect.GetDefRatio();
	
}

void C_PlayerBase::CalcGearStatus()
{
	m_gearStatus = { 0,0,0,0,0,0,0,0 };
	if (m_pGearA == nullptr) goto EndA;
	m_gearStatus += m_pGearA->GetGearStatus();
EndA:;
	if (m_pGearB == nullptr) goto EndB;
	m_gearStatus += m_pGearB->GetGearStatus();
EndB:;
	if (m_pGearC == nullptr) goto EndC;
	m_gearStatus += m_pGearC->GetGearStatus();
EndC:;
	if (m_pGearD == nullptr) goto EndD;
	m_gearStatus += m_pGearD->GetGearStatus();
EndD:;
	if (m_pGearE == nullptr) goto EndE;
	m_gearStatus += m_pGearE->GetGearStatus();
EndE:;
	if (m_pGearF == nullptr) goto EndF;
	m_gearStatus += m_pGearF->GetGearStatus();
EndF:;
}

void C_PlayerBase::MoveUpDate()
{
	m_knockBackMove = {
		m_knockBackMove.x * 0.9f,
		m_knockBackMove.y - GRAVITY,
	};
	if (fabsf(m_knockBackMove.x) < 1.0f)m_knockBackMove.x = 0.0f;
	m_knockBackMove.y = std::max(m_knockBackMove.y, 0.0f);
	m_move += m_knockBackMove;
	m_move += m_skillMove;
}

bool C_PlayerBase::TakeDamage(float rawDamage, HitBase* a_pHit, int a_invincibleTime, Math::Vector2 a_knockBackVec, float a_knockBackPower)
{
	if (!m_bAlive || m_Hp <= 0 || !std::isfinite(rawDamage) || !(rawDamage > 0) || !std::isfinite(m_status.def)) return false;
    if (IsDashing())
    {
        // 既存の無敵やパリィを除き、1回の Dash につき一度だけ直接開始する。
        if (!m_dashDodged && a_pHit != nullptr && m_damageInvincibleFrames <= 0
            && !m_bParry && m_pScene != nullptr)
        {
            m_dashDodged = true;
            m_pScene->StartDodgeSlowMotion();
        }
        return false; // HP・ノックバック・毒針の中毒処理へ進めない。
    }
	//if (m_bParry) { PlayerParry(a_pHit); m_damageInvincibleFrames = 30; return true; }
 	if(m_damageInvincibleFrames > 0)
	{
		m_damageInvincibleFrames -= a_invincibleTime / 2.0f;
		m_damageInvincibleFrames -= rawDamage / 2;
		m_damageInvincibleFrames = std::max(0, m_damageInvincibleFrames);
		return false;
	}
	m_damageInvincibleFrames = std::max(a_invincibleTime, m_damageInvincibleFrames);
	float damage = DefCalc(rawDamage, std::max(0.0f, m_status.def), 0.0f);
	const int oldHp = m_Hp;
	//ガード時ダメージを軽減
	if (m_bDef)
	{
		damage = DefCalc(rawDamage, std::max(0.0f, m_status.def), 0.0f) / 2.0f;
	}
	else
	{
		damage = DefCalc(rawDamage, std::max(0.0f, m_status.def), 0.0f);
	}
	m_Hp = std::max(0, m_Hp - (int)damage);
	const int actualDamage = oldHp - m_Hp;
	if (actualDamage > 0 && m_pUIManager != nullptr)
	{
		m_pUIManager->CreateEnemyDamageUI(
			actualDamage,
			m_pos + Math::Vector2(0.0f, 60.0f),
			true,
			false);
	}
	
	if (EnemyBase* pEnemy = dynamic_cast<EnemyBase*>(a_pHit))
	{
		if (m_pGearA != nullptr)m_pGearA->OnHurtEnemyGear(pEnemy);
		if (m_pGearB != nullptr)m_pGearB->OnHurtEnemyGear(pEnemy);
		if (m_pGearC != nullptr)m_pGearC->OnHurtEnemyGear(pEnemy);
		if (m_pGearD != nullptr)m_pGearD->OnHurtEnemyGear(pEnemy);
		if (m_pGearE != nullptr)m_pGearE->OnHurtEnemyGear(pEnemy);
		if (m_pGearF != nullptr)m_pGearF->OnHurtEnemyGear(pEnemy);
	}
	if (C_BossBase* pBoss = dynamic_cast<C_BossBase*>(a_pHit))
	{
		if (m_pGearA != nullptr)m_pGearA->OnHurtBossGear(pBoss);
		if (m_pGearB != nullptr)m_pGearB->OnHurtBossGear(pBoss);
		if (m_pGearC != nullptr)m_pGearC->OnHurtBossGear(pBoss);
		if (m_pGearD != nullptr)m_pGearD->OnHurtBossGear(pBoss);
		if (m_pGearE != nullptr)m_pGearE->OnHurtBossGear(pBoss);
		if (m_pGearF != nullptr)m_pGearF->OnHurtBossGear(pBoss);
	}
	if (m_Hp == 0)
	{
		m_bAlive = false;
		m_move = { 0.0f, 0.0f };
		m_skillMove = { 0.0f, 0.0f };
	}
	KnockBack(a_knockBackVec, a_knockBackPower);
	return true;
}

bool C_PlayerBase::Heal(float a_heal)
{
	if (!m_bAlive || m_Hp <= 0 || !std::isfinite(a_heal) || !(a_heal > 0)) return false;
	m_Hp = std::min(m_status.maxHp, m_Hp + (int)a_heal);
	if(m_Hp == m_status.maxHp)
	{
		return true;
	}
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
