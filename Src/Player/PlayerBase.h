#pragma once
#include"Constants/Constants.h"
#include"Skill/SkillBase.h"
#include"Skill/DashSkill.h"
#include"Camera/Camera.h"
#include"Hit/HitBase.h"
#include"Hit/Hit.h"
#include"Effect/effect.h"
#include "Gear/Gear1.h"
#include "Gear/Gear2.h"
#include "Gear/Gear3.h"

enum E_MoveMode
{
	run = 0,
	stand = 1,
	attacking = 2,
	defense = 3,
};

class C_UIManager;
class C_GearBase;
class C_Cursor;
class Scene;
class C_PlayerBase : public HitBase
{
public:
	C_PlayerBase() {};
	~C_PlayerBase() {};

	virtual void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Cursor*a_pCursor, C_UIManager* a_pUIManager);
	virtual void Update();
	virtual void Draw();
	//装備関係
	virtual void GearUpdate();
	virtual void GearOnHitBoss(C_BossBase* a_pBoss);
	virtual void GearOnHitEnemy(EnemyBase* a_pEnemy);

	//スキル関係
	virtual void SkillUpdate();

	//ステータ
	virtual void StatusUpdate()final;

    // 被ダメージの共通処理。防御力・無敵時間・HP 減少・死亡を処理する。
    //bool TakeDamage(float rawDamage, HitBase* a_pHit);
    bool TakeDamage(float rawDamage, HitBase* a_pHit, int a_invincibleTime = 0, Math::Vector2 a_knockBackVec = {0,0}, float a_knockBackPower = 0);
    bool IsDamageInvincible() const { return m_damageInvincibleFrames > 0; }
    bool IsDashing() const;
    // 新しい Dash が発動したときだけ、スローの使用記録を戻す。
    void ResetDashDodge() { m_dashDodged = false; }
	// 外部からも呼び出す固定アクション
	bool Heal(float a_heal);
	void KnockBack(Math::Vector2 a_vec, float a_power);
	//ゲッター
	//生存
	virtual bool GetAFlg()final { return m_bAlive; }
	//移動
	virtual Math::Vector2 GetSkillMove()final { return m_skillMove; }
	virtual bool GetJumpFlg()final { return m_bJump; }
	virtual float GetScaleX()final { return m_scale.x; }
	virtual int GetDirection()final { return m_scale.x >= 0 ? 1 : -1; }
	virtual S_HitRect GetHitRect()final { return m_bHitRect; }
	//基本ステータス
	virtual float GetHP()final { return m_Hp; }
	virtual float GetMAXHP()final { return m_status.maxHp; }
	virtual float GetDEF()final { return m_status.def; }
	virtual float GetATK()final { return m_status.atk; }
	virtual float GetAS()final { return m_atkSpeed; }
	//特殊ステータス
	virtual float GetLifStl()final { return m_status.lifStl; }
	virtual float GetMS()final { return m_status.msUP; }
	virtual float GetCrtDmg()final { return m_status.crtDmgP; }
	virtual float GetCrtRate()final { return m_status.crtRate; }
	virtual float GetSkillHaste()final { return m_status.skillHaste; }
	//攻撃関係
	virtual bool GetAtkFlg()final { return m_bAtk; }
	//スキル関係
	virtual float GetSkillCD()final { return m_pSkillA->GetSkillCD(); }
	virtual float GetSkillCDMax()final { return m_pSkillA->GetSkillCDMax(); }
	virtual float GetSkillCalcCD()final { return m_pSkillA->GetSkillCalcCD(this); }
	virtual KdTexture* GetSkillIconTex()final { return m_pSkillIconTex; }
	//状態異常関係
	virtual C_Effect* GetEffect()const final { return const_cast<C_Effect*>(&m_effect); }
	//gear関係
	virtual std::unique_ptr<C_GearBase>* GetGearA() final { return &m_pGearA; }
	virtual std::unique_ptr<C_GearBase>* GetGearB() final { return &m_pGearB; }
	virtual std::unique_ptr<C_GearBase>* GetGearC() final { return &m_pGearC; }
	virtual std::unique_ptr<C_GearBase>* GetGearD() final { return &m_pGearD; }
	virtual std::unique_ptr<C_GearBase>* GetGearE() final { return &m_pGearE; }
	virtual std::unique_ptr<C_GearBase>* GetGearF() final { return &m_pGearF; }
	//クラス参照関係
	virtual C_Hit* GetHitClass()final { return m_pHit; }
	virtual C_Camera* GetCameraClass()final { return m_pCamera; }
	virtual C_UIManager* GetUIManagerClass()final { return m_pUIManager; }

	//セッター
	//生存
	virtual void SetAFlg(bool a_flg)final { m_bAlive = a_flg; }
	//画像
	virtual void SetTex(KdTexture* a_tex)final { m_pTex = a_tex; }
	virtual void SetAtkTex(KdTexture* a_tex)final { m_pAtkTex = a_tex; }
	virtual void SetSkillTex(KdTexture* a_tex)final { m_pSkillTex = a_tex; }
	virtual void SetSkillIconTex(KdTexture* a_tex)final { m_pSkillIconTex = a_tex; }

	//移動
	virtual void SetPosX(float a_posX)final { m_pos.x = a_posX; }
	virtual void SetPosY(float a_posY)final { m_pos.y = a_posY; }
	virtual void SetMoveX(float a_moveX)final { m_move.x = a_moveX; }
	virtual void SetMoveY(float a_moveY)final { m_move.y = a_moveY; }
	virtual void SetSkillMoveX(float a_moveX) { m_skillMove.x = a_moveX; }
	virtual void SetSkillMoveY(float a_moveY) { m_skillMove.y = a_moveY; }
	virtual void SetJumpFlg(bool a_flg)final { m_bJump = a_flg; }

	//基本ステータス
	virtual void SetHP(float a_HP)final { m_Hp = a_HP; }
	virtual void SetMAXHP(float a_MAXHP)final { m_status.maxHp = a_MAXHP; }
	virtual void SetDEF(float a_DEF)final { m_status.def = a_DEF; }
	virtual void SetATK(float a_ATK)final { m_status.atk = a_ATK; }
	virtual void SetAS(float a_AS)final { m_atkSpeed = a_AS; }
	//特殊ステータス
	virtual void SetLifStl(float a_LS)final { m_status.lifStl = a_LS; }
	virtual void SetMS(float a_MS)final { m_status.msUP = a_MS; }
	virtual void SetHPRegene(float a_HPR)final { m_status.hpRegene = a_HPR; }
	virtual void SetCrtDmg(float a_CD)final { m_status.crtDmgP = a_CD; }
	virtual void SetCrtRate(float a_CR)final { m_status.crtRate = a_CR; }
	//計算関数(クリティカル、攻撃関係)
	virtual bool isCritical()final;
	virtual float CrtDmgCalc()final;
	virtual float DmageCalc(bool a_isCritical)final;
	//スキルのクールタイム計算
	virtual float CalcSkillHaste(float a_CDMax)final { return a_CDMax * (100.0f / (100.0f + m_status.skillHaste)); }
	//装備のポインタをセットする関数
	virtual void SetGearA(std::unique_ptr<C_GearBase> a_pGear)final;
	virtual void SetGearB(std::unique_ptr<C_GearBase> a_pGear)final;
	virtual void SetGearC(std::unique_ptr<C_GearBase> a_pGear)final;
	virtual void SetGearD(std::unique_ptr<C_GearBase> a_pGear)final;
	virtual void SetGearE(std::unique_ptr<C_GearBase> a_pGear)final;
	virtual void SetGearF(std::unique_ptr<C_GearBase> a_pGear)final;

	//参照する外部クラス
	virtual void SetHitClass(C_Hit* a_pHit) final { m_pHit = a_pHit; }
	virtual void SetCameraClass(C_Camera* a_pCamera) final { m_pCamera = a_pCamera; }
	virtual void SetCursorClass(C_Cursor* a_pCursor)final { m_pCursor = a_pCursor; }
	virtual void SetUIManagerClass(C_UIManager* a_pUIManager)final { m_pUIManager = a_pUIManager; }
	virtual void SetSceneClass(Scene* a_pScene)final { m_pScene = a_pScene; }

protected:
    int m_damageInvincibleFrames = 0;
    bool m_dashDodged = false;
	//生存
	bool m_bAlive;

	//移動用
	Math::Vector2 m_skillMove;
	Math::Vector2 m_knockBackMove = {0,0};
	float m_moveSpeed=6.5f;
	float m_speed;
	bool m_bJump;
	const float m_JumpPower = 20.0f;
	float m_moveAnimCount = 0;
	E_MoveMode m_moveMode = E_MoveMode::stand;


	//画像用
	KdTexture* m_pTex;
	Math::Matrix m_mat;
	Math::Matrix m_transMat;
	Math::Matrix m_scaleMat;
	Math::Matrix m_rotMat;

	//ステータス
	int m_Level=1;
	int m_Exp = 0;
	int m_NextLvExp = 100;
	int m_ExpUp = 30;
	int m_Hp;		//現在体力
	float m_atkSpeed;//攻撃速度
	S_Status m_playerStatus;
	S_Status m_gearStatus;
	S_Status m_status;

	//基礎ステータス(1レベル時のステータス)
	int m_baseHp=100;
	float m_baseAtk=30;
	float m_baseDef=5;

	//１レベルごとのステータス上昇値
	int m_LevelUpHp = 10;
	float m_LevelUpAtk = 4;
	float m_LevelUpDef = 4;
	float m_LevelUpAtkSpeedP = 0.03f;

	//特殊ステータス

	//通常攻撃
	KdTexture* m_pAtkTex;
	Math::Matrix m_AtkMat;
	Math::Matrix m_AtkTransMat;
	Math::Matrix m_AtkScaleMat;
	Math::Vector2 m_AtkPos;
	float m_AtkCount;
	float m_maxAtkCount;
	float m_atkAnimCount;
	bool m_bAtk;

	//防御用変数
	bool m_bDef;
	bool m_bParry;
	float m_ParryTime;
	float m_ParrytimeMax = 20.0f;

	//参照するクラスのポインタ
	C_Cursor* m_pCursor;
	C_UIManager* m_pUIManager;
	Scene* m_pScene = nullptr;

	//タイマー変数
	float m_HPRegeneCD=0;
	float m_AttackDelay;

	//回復等のバッファ
	float m_hpRegeneBuffer = 0;

	//計算関数
	virtual float DefCalc(float a_DMG, float a_DEF,float a_penet)final;
	virtual void HPRegeneCalc()final;
	virtual float MoveSpeedCalc(float a_speed, float a_MS)final;
	virtual float AtkSpeedCalc()final;
	
	//操作
	virtual void PlayerInput();

	//行列合成
	virtual void CalcMat()final;
	virtual void MatrixUpdate()final;

	//アニメーション
	virtual void AnimationUpdate()final;

	//攻撃
	virtual void PlayerAtk();
	virtual void InitAtk();
	virtual void UpdateAtk();
	virtual void DrawAtk();

	//防御
	virtual void PlayerDef();
	virtual void InitDef();
	virtual	void UpdateDef();
	virtual void PlayerParry(HitBase* a_pHit);

	//経験値処理
	virtual void ExpUpdate()final;

	//ステータス処理
	//virtual void StatusUpdate()final;
	virtual void CalcGearStatus()final;

	virtual void MoveUpDate();
	//スキル用
	KdTexture* m_pSkillTex;
	KdTexture* m_pSkillIconTex;
	std::unique_ptr<C_SkillBase> m_pSkillA;

	//装備用
	std::unique_ptr<C_GearBase> m_pGearA;
	std::unique_ptr<C_GearBase> m_pGearB;
	std::unique_ptr<C_GearBase> m_pGearC;
	std::unique_ptr<C_GearBase> m_pGearD;
	std::unique_ptr<C_GearBase> m_pGearE;
	std::unique_ptr<C_GearBase> m_pGearF;
	
	//状態異常用
	C_Effect m_effect;
};
