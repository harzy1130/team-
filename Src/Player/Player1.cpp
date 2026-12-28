#include "Player1.h"
#include"Cursor/Cursor.h"
#include <cmath>
#include "Application/TextureLoader.h"

void C_Player1::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Cursor* a_pCursor,C_UIManager* a_pUIManager)
{
	C_PlayerBase::Init(a_pHit, a_pCamera, a_pCursor, a_pUIManager);
	LoadTextureArray();
	//装備
	m_pGear[0] = std::make_unique<C_Gear1>();
	m_pGear[0]->Init(this, a_pUIManager);
	m_pGear[1] = std::make_unique<C_Gear2>();
	m_pGear[1]->Init(this, a_pUIManager);
	for (int i = 2; i < PLAYER_GEAR_NUM; i++) {
		m_pGear[i] = std::make_unique<C_Gear0>();
		m_pGear[i]->Init(this, a_pUIManager);
	}
	//スキル
	m_pSkillA = std::make_unique<C_DashSkill>();
	m_pSkillA->Init(this);
	//移動
	m_bAlive = true;
	m_pos = { 0,0 };
	m_move = { 0,0 };
	m_damageInvincibleFrames = 0;
	m_skillMove = { 0,0 };
	m_speed = 10;
	m_bJump = false;
	//基本ステータス
	m_playerStatus.maxHp = 100;
	m_playerStatus.def = 50;
	m_playerStatus.atk = 80;
	m_atkSpeed = 1.2;
	//装備ステータス
	CalcGearStatus();
	m_totalStatus = m_playerStatus + m_gearStatus;
	m_Hp = m_totalStatus.maxHp;
	//通常攻撃
	InitAtk();
	InitDef();
	//矩形の設定
	SetRadius(PTEX_RADIUS);
	LoadHitBox("Player");
	//武器
	m_sword.Init(this, a_pHit, a_pCamera, a_pUIManager);
	if (TEXTURE_LOADER.LoadTexture(m_pSkillIconTex, "SkillIcon", "Texture/SkillIcon.png")) 
	{
		int a = 0;
	}
}

void C_Player1::Update()
{
	if (!m_bAlive) { m_move = { 0, 0 }; return; }
	if (m_damageInvincibleFrames > 0) --m_damageInvincibleFrames;
	m_move.x = 0.0f;
	if(m_bMapHitFlg)m_move.y -= GRAVITY;
	SkillUpdate();
	PlayerInput();
	UpdateAtk();
	UpdateDef();
	AnimationUpdate();
	m_effect.UpdatePlayer();
	//if (m_pCursor->GetMousePos().x > 0) {
	//	m_scaleX = 1;
	//}
	//else
	//{
	//	m_scaleX = -1;
	//}
	
	MoveUpdate();
	//当たり判定
	if (m_bMapHitFlg)m_pHit->MapHitCheck(this);
	m_bJump = !m_bHitRect.bottom;
	if(m_bJumping && !m_bJump) m_bJumping = false;
	m_pHit->EnemyHitCheck(this);
	m_pHit->BossHitCheck(this);

	//経験値とステータス更新
	ExpUpdate();
	StatusUpdate();

	//座標確定
	m_pos += m_move;
	m_AtkPos = { m_pos.x + (m_scale.x * 55),m_pos.y };

	MatrixUpdate();
	GearUpdate();
	m_sword.Update();
	//装備が更新前の矩形判定を取得できるように
	m_bBeforeHitRect = m_bHitRect;
}