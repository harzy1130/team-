#pragma once
#include"Constants/Constants.h"
#include"Camera/Camera.h"
#include"Hit/Hit.h"
#include"Hit/HitBase.h"
#include"Player/PlayerBase.h"
#include"UI/UIManager.h"
#include"Effect/effect.h"

// 攻撃の種類を返し、表dd示側が対応する予告を選ぶ。
enum class BossAttackWarningType
{
	None,
	Dash,
	Jump,
	Earthquake,
	LandShake,
};

class C_PlayerBase;
class C_BossBase : public HitBase{
public:
	C_BossBase() {};
	virtual ~C_BossBase() = default;
	
	virtual void Update();
	virtual void Move() = 0;
	virtual void Draw();
	virtual void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, Math::Vector2 a_spawnPos);
	virtual void Release();
    virtual void CheckRealtimePlayerHits(const Math::Vector2& previousPlayerPosition) {}
	virtual void Animation(float a_speed = 1.0f, bool a_loop = true);
	// 未対応のボスは表示しない。種類を唯一の情報源にして有効判定も揃える。
	virtual BossAttackWarningType GetAttackWarningType() const { return BossAttackWarningType::None; }
	virtual bool IsAttackWarningActive() const { return GetAttackWarningType() != BossAttackWarningType::None; }

	//次の攻撃をブロックするか
	virtual bool TryBlockIncomingHit() { return false; }

	virtual float TakeDamage(int a_damage, bool a_bIsCritical, bool a_bIsGearDamage);
	bool AddParent(C_BossBase* a_pParent);
	//セッター
	void SetTexture(KdTexture* a_pTex) { m_pTex = a_pTex; }
	void SetHp(int a_hp);
	//ゲッター
	Math::Vector2 GetPos(){return m_pos;}
	Math::Vector2 GetMove(){return m_move;}
	bool GetAlive(){return m_bAlive;}
	float GetAngle(){return m_angle;}
	float GetSize() { return m_size; }
	int GetMaxHp() { return m_maxHp; };
	int GetHp() { return m_hp; };
	int GetAtk() { return m_atk; };
	int GetInvincibleFrames() { return m_invincibleFrames; };
	int GetLR() { return m_lr; };
	int GetParentCount() { return m_parents.size(); }
	bool IsMainBoss() { return m_mainBoss; }
	C_BossBase* GetParent(int a_index) { if (a_index < 0 || a_index >= static_cast<int>(m_parents.size())) return nullptr; return m_parents[a_index]; }
	
	//状態異常の管理
	C_Effect& GetEffect() { return m_effect; }

private:
	void SetPlayerClass(C_PlayerBase* a_pPlayer);
	void  SetUIManagerClass(C_UIManager* a_pUIManager);
protected:
	// 画像の所有・選択は各ボスに任せ、配置とカメラ倍率だけを共通化する。
	void DrawAttackWarning(KdTexture* icon, bool mirrorWithFacing = false);
	// ボスのアニメーションパターンを変更
	void SetAnimationPattern(int a_pattern) { m_animationPattern = a_pattern; m_animationFrame = 0; m_animationCnt = 0; }
	// 生存状態から死亡状態へ変化したときだけ呼び出す。
	virtual void OnDeath() {}
	// 画像配列読み込み
	virtual void LoadTextureArray(const std::string& a_path);
	// 必須関数
	virtual void MatrixUpdate() final;
	virtual void Gravity() final;
	virtual void MapCollision() final;

	//状態
	bool m_bAlive;
	int m_invincibleFrames = 0;
	//アニメーション用
	float m_animationCnt;
	int m_animationWait;
	int m_animationFrame;
	int m_animationPattern;
	int m_animationMaxFrame;

	KdTexture* m_pTex;
	KdTexture m_texture;
	vector<vector<unique_ptr<KdTexture>>> m_textureArray;

	int m_hp = 0;
	int m_maxHp = 0;
	int m_atk = 20;
	int m_moveState;
	int m_lr;
	float m_size;
	float m_moveSpeed = 5;
	bool m_mainBoss = false;
	
	Math::Vector2 m_skillMove{0,0};
	Math::Vector2 m_rawMove{ 0,0 };

	//ペアレント紐付け用配列
	vector<C_BossBase*> m_parents;

	//必要な外部クラス
	C_PlayerBase* m_pPlayer;
	C_UIManager* m_pUIManager;

	//状態異常の管理
	C_Effect m_effect;

	//行列
	Math::Matrix m_mat;

	enum AnimationPattern
	{
		Walk,
		Charge,
		Stance,
		Stomp,
		Back,
	};
};
