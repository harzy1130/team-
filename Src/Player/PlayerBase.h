#pragma once
#include"Constants/Constants.h"
#include"Skill/SkillBase.h"
#include"Skill/DashSkill.h"
#include"Camera/Camera.h"
#include"Hit/HitBase.h"
#include"Hit/Hit.h"
#include"Effect/effect.h"
#include "Gear/Gear0.h"
#include "Gear/Gear1.h"
#include "Gear/Gear2.h"
#include "Gear/Gear3.h"
#include "Application/KeyInput.h"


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
	virtual void DrawBackLayer() { for (int i = 0; i < PLAYER_GEAR_NUM; ++i) { if (m_pGear[i] != nullptr) { m_pGear[i]->DrawBackLayer(); } } };
	virtual void Draw();
	virtual void Release();

	//装備関係
	virtual void GearUpdate();
	virtual void GearOnHitBoss(C_BossBase* a_pBoss);
	virtual void GearOnHitEnemy(EnemyBase* a_pEnemy);
	virtual void OnSkillDamageGear(HitBase* hit, float a_damage);
	//ギアによるヒットブロック
	bool TryBlockHitWithGear();
	void ResetGearStage();

	//スキル関係
	virtual void SkillUpdate();

	//ステータ
	virtual void StatusUpdate()final;

    // 被ダメージの共通処理。防御力・無敵時間・HP 減少・死亡を処理する。
    //bool TakeDamage(float rawDamage, HitBase* a_pHit);
    float TakeDamage(float rawDamage, HitBase* a_pHit, int a_invincibleTime = 0, Math::Vector2 a_knockBackVec = {0,0}, float a_knockBackPower = 0, bool a_trueDmg = false);
    bool IsDamageInvincible() const { return m_damageInvincibleFrames > 0; }
    bool IsDashing() const;
    void Bind(const HitBase* owner);
    void ReleaseBind() { m_bindOwner = nullptr; m_bindHits = 0; }
    const HitBase* GetBindOwner() const { return m_bindOwner; }
    int GetBindHits() const { return m_bindHits; }
    // 新しい Dash が発動したときだけ、スローの使用記録を戻す。
    void ResetDashDodge() { m_dashDodged = false; }
	// 外部からも呼び出す固定アクション
	bool Heal(float a_heal);
	void KnockBack(Math::Vector2 a_vec, float a_power);
	//ゲッター
	//生存
	virtual bool GetAFlg()final { return m_bAlive; }
	virtual bool GetDrawFlg()final { return m_bDrawFlg; }
	virtual bool GetDefFlg()final { return m_bDef; }
	virtual bool GetCanInputFlg()final { return m_bCanInput; }
	virtual bool GetMapHitFlg()final { return m_bMapHitFlg; }
	virtual bool GetInvincibleFlg()final { return m_bInvincible; }
	virtual bool GetCanGearActiveFlg()final { return m_bCanGearActive; }
	virtual float GetHurtDamage()final { return m_hurtDmg; }
	virtual float GetDealtDamage()final { return m_dealtDmg; }

	//移動
	virtual Math::Vector2 GetSkillMove()final { return m_skillMove; }
	virtual bool GetJumpFlg()final { return m_bJump; }
	virtual bool GetJumpingFlg()final { return m_bJumping; }
	virtual float GetScaleX()final { return m_scale.x; }
	virtual int GetDirection()final { return m_direction; }
	virtual S_HitRect GetHitRect()final { return m_bHitRect; }
	virtual S_HitRect GetBeforeHitRect()final { return m_bBeforeHitRect; }
	virtual float GetSpeed()final { return m_speed; }
	//基本ステータス
	virtual float GetHP()final { return m_Hp; }
	virtual float GetMAXHP()final { return m_totalStatus.maxHp; }
	virtual float GetDEF()final { return m_totalStatus.def; }
	virtual float GetATK()final { return m_totalStatus.atk; }
	virtual float GetAS()final { return m_atkSpeed; }
	virtual float GetCalcAS()final { return m_atkSpeed * (1 + m_totalStatus.increasedASP / 100.0f); }
	virtual float GetCalcMS()final { return m_totalStatus.msUP; }
	virtual float GetHPRegene()final { return m_totalStatus.hpRegene; }
	//特殊ステータス
	virtual float GetLifStl()final { return m_totalStatus.lifStl; }
	virtual float GetMS()final { return m_totalStatus.msUP; }
	virtual float GetCrtDmg()final { return m_totalStatus.crtDmgP; }
	virtual float GetCrtRate()final { return m_totalStatus.crtRate; }
	virtual float GetSkillHaste()final { return m_totalStatus.skillHaste; }

	S_Status GetTotalStatus() { return m_totalStatus; }
	S_Status GetGearStatus() { return m_gearStatus; }
	S_Status GetGearBonusStatus() { return m_gearBonusStatus; }
	S_Status GetBaseStatus() { return m_baseStatus; }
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
	virtual std::unique_ptr<C_GearBase>* GetGear(int index) final { return &m_pGear[index]; }
	virtual bool GetPlayerGearOpen(int index) final { return m_bPlayerGearOpen[index]; }

	//クラス参照関係
	C_Cursor* GetCursorClass() const { return m_pCursor; }
	KdTexture* GetPlayerTexture() const { return m_pTex; }
	virtual C_Hit* GetHitClass()final { return m_pHit; }
	virtual C_Camera* GetCameraClass()final { return m_pCamera; }
	virtual C_UIManager* GetUIManagerClass()final { return m_pUIManager; }

	//セッター
	//生存
	virtual void SetAFlg(bool a_flg)final { m_bAlive = a_flg; if (!a_flg) ReleaseBind(); }
	virtual void SetDrawFlg(bool a_flg)final { m_bDrawFlg = a_flg; }
	virtual void SetCanInputFlg(bool a_flg)final { m_bCanInput = a_flg; }
	virtual void SetMapHitFlg(bool a_flg)final { m_bMapHitFlg = a_flg; }
	virtual void SetInvincibleFlg(bool a_flg)final { m_bInvincible = a_flg; }
	virtual void SetCanGearActiveFlg(bool a_flg)final { m_bCanGearActive = a_flg; }
	virtual void SetAnotherGear(C_GearBase* a_pGear)final { m_pAnotherGear = a_pGear; }
	virtual void SetHurtDamage(float a_damage)final { m_hurtDmg = a_damage; }
	virtual void ResetHurtDamage()final { m_hurtDmg = 0; }
	virtual void SetDealtDamage(float a_damage)final { m_dealtDmg = a_damage; }
	virtual void AddDealtDamage(float a_damage)final { m_dealtDmg += a_damage; }
	virtual void ResetDealtDamage()final { m_dealtDmg = 0; }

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
	virtual void SetMAXHP(float a_MAXHP)final { m_totalStatus.maxHp = a_MAXHP; }
	virtual void SetDEF(float a_DEF)final { m_totalStatus.def = a_DEF; }
	virtual void SetATK(float a_ATK)final { m_totalStatus.atk = a_ATK; }
	virtual void SetAS(float a_AS)final { m_atkSpeed = a_AS; }
	//特殊ステータス
	virtual void SetLifStl(float a_LS)final { m_totalStatus.lifStl = a_LS; }
	virtual void SetMS(float a_MS)final { m_totalStatus.msUP = a_MS; }
	virtual void SetHPRegene(float a_HPR)final { m_totalStatus.hpRegene = a_HPR; }
	virtual void SetCrtDmg(float a_CD)final { m_totalStatus.crtDmgP = a_CD; }
	virtual void SetCrtRate(float a_CR)final { m_totalStatus.crtRate = a_CR; }
	//計算関数(クリティカル、攻撃関係)
	virtual bool isCritical()final;
	virtual float CrtDmgCalc()final;
	virtual float DmageCalc(bool a_isCritical)final;
	virtual float SkillDmageCalc(float a_damage)final;
	//スキルのクールタイム計算
	virtual float CalcSkillHaste(float a_CDMax)final { return a_CDMax * (100.0f / (100.0f + m_totalStatus.skillHaste)); }
	//ライフスティール処理
	virtual void LifeSteal(float a_damage)final;
	//装備のポインタをセットする関数
	virtual void SetPlayerGear(int a_index, std::unique_ptr<C_GearBase> a_pGear)final;
	//装備オープンフラグをセットする関数
	virtual void SetPlayerGearOpen(int a_index)final { m_bPlayerGearOpen[a_index] = true; }
	//参照する外部クラス
	virtual void SetHitClass(C_Hit* a_pHit) final { m_pHit = a_pHit; }
	virtual void SetCameraClass(C_Camera* a_pCamera) final { m_pCamera = a_pCamera; }
	virtual void SetCursorClass(C_Cursor* a_pCursor)final { m_pCursor = a_pCursor; }
	virtual void SetUIManagerClass(C_UIManager* a_pUIManager)final { m_pUIManager = a_pUIManager; }
	virtual void SetSceneClass(Scene* a_pScene)final { m_pScene = a_pScene; }

	//行列合成
	virtual void MatrixUpdate()final;

protected:
    int m_damageInvincibleFrames = 0;
    bool m_dashDodged = false;
    const HitBase* m_bindOwner = nullptr; // 拘束元の識別専用
    int m_bindHits = 0;
	//生存
	bool m_bAlive;
	bool m_bDrawFlg = true;
	bool m_bCanInput = true;
	bool m_bCanGearActive = true;
	bool m_bMapHitFlg = true;
	bool m_bInvincible = false;
	//装備の再発動可能中に他の装備を発動できないようにするためのポインタ
	C_GearBase* m_pAnotherGear = nullptr;

	//移動用
	Math::Vector2 m_skillMove;
	Math::Vector2 m_knockBackMove = {0,0};
	float m_moveSpeed=6.5f;
	float m_speed;
	bool m_bJump;
	bool m_bJumping;
	const float m_JumpPower = 20.0f;
	int m_direction = 1;				//1:右向き -1:左向き
	float m_moveAnimCount = 0;
	int m_animationFrame = 0;
	int m_animationPattern = 0;
	E_MoveMode m_moveMode = E_MoveMode::stand;
	S_HitRect m_bBeforeHitRect;

	//画像用
	vector<vector<unique_ptr<KdTexture>>> m_pTextureArray;
	KdTexture* m_pTex = nullptr;
	Math::Matrix m_mat;
	Math::Matrix m_transMat;
	Math::Matrix m_scaleMat;
	Math::Matrix m_rotMat;

	//ステータス
	int m_Level=1;
	int m_Exp = 0;
	int m_NextLvExp = 100;
	int m_ExpUp = 30;
	int m_Hp;						//現在体力
	float m_atkSpeed;				//攻撃速度
	S_Status m_playerStatus;		//プレイヤー本体ステータス
	S_Status m_gearStatus;			//装備が持つ基本ステータス
	S_Status m_gearBonusStatus;		//装備効果で一時的に増加するステータス
	S_Status m_baseStatus;			//m_gearBonusStatusを除いた、プレイヤー本体ステータスと装備が持つ基本ステータスを合計したステータス
	S_Status m_totalStatus;			//装備が持つ増加ステータスを含めたプレイヤーの最終ステータス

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
	float m_dealtDmg;
	bool m_bAtk;

	//防御用変数
	bool m_bDef;
	bool m_bParry;
	float m_ParryTime;
	float m_ParrytimeMax = 20.0f;
	float m_hurtDmg;

	//参照するクラスのポインタ
	C_Cursor* m_pCursor = nullptr;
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
	virtual Math::Vector2 MoveSpeedCalc(Math::Vector2 a_move)final;
	virtual float AtkSpeedCalc()final;
	
	//操作
	virtual void PlayerInput();

	//行列合成
	virtual void CalcMat()final;

	//アニメーション
	virtual void AnimationUpdate()final;
	virtual void LoadTextureArray()final;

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

	virtual void MoveUpdate();
	//スキル用
	KdTexture* m_pSkillTex;
	KdTexture* m_pSkillIconTex;
	std::unique_ptr<C_SkillBase> m_pSkillA;

	//装備用
	std::unique_ptr<C_GearBase> m_pGear[PLAYER_GEAR_NUM];
	bool m_bPlayerGearOpen[PLAYER_GEAR_NUM];

	//状態異常用
	C_Effect m_effect;
};
