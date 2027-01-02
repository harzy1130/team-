#pragma once
#include"Constants/Constants.h"
#include"Application/TextureLoader.h"

class HitBase;
class C_Sword;
class C_PlayerBase;
class C_UIManager;
class C_BossBase;
class EnemyBase;
class C_GearBase
{
public:
	C_GearBase() {};
	C_GearBase(std::string a_texturePath)
	{
		TEXTURE_LOADER.LoadTexture(m_gearIconTex, "", a_texturePath);
	};
	virtual ~C_GearBase() 
	{
	};

	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager);
	virtual void Update() {};
	virtual void ResetStage() {};
	virtual void DrawBackLayer() {};
	virtual void DrawBackPlayer() {};
	virtual void Draw() {};

	virtual void OpeningActiveGear();
	virtual void OnceActiveGear();
	virtual void WhileActiveGear();
	virtual void EndActiveGear();

	//装備のアクティブ効果を持つ装備が、他の装備のアクティブ効果を所有しているかどうかを判定する
	virtual bool OwnsActivation(const C_GearBase* a_pGear){ return a_pGear == this; }

	//攻撃HIT時
	virtual float OnBossHitGear(C_BossBase* a_pBoss);
	virtual float OnEnemyHitGear(EnemyBase* a_pEnemy);
	//次の攻撃をブロックするか
	virtual bool TryBlockIncomingHit() { return false; }

	//攻撃時（当たらなくても）
	virtual void OnAttackGear(C_PlayerBase* a_pPlayer, C_Sword& sword) {};

	//攻撃された時（防御時）
	virtual float OnHurtEnemyGear(EnemyBase* a_pEnemy, float a_damage);
	virtual float OnHurtBossGear(C_BossBase* a_pBoss, float a_damage);

	//スキルダメージを与えた時
	virtual void OnSkillDamageGear(HitBase* hit, float a_damage) {};


	virtual bool PassiveTiming();

	virtual void OncePassiveGear();
	virtual void WhilePassiveGear();
	virtual void EndPassiveGear();

	virtual void UpdateCD();

//ゲッター
	//アクティブ
	virtual float GetActiveCD()final { return m_activeCD; }
	virtual float GetActiveCDMax()final { return m_activeCDMax; }
	virtual float GetCalcActiveCDMax()final;
	virtual float GetActiveTimer()final { return m_activeTimer; }
	virtual float GetActiveTimerMax()final { return m_activeTimerMax; }
	virtual bool GetWhileActive()final { return m_bWhileActive; }
	virtual bool GetHaveActiveCD()final { return m_bHaveActiveCD; }
	virtual bool GetWaitActiveTimer()final { return m_bWaitActiveTimer; }
	
	//パッシブ
	virtual float GetPassiveCD()final { return m_passiveCD; }
	virtual float GetPassiveCDMax()final { return m_passiveCDMax; }
	virtual float GetCalcPassiveCDMax()final;
	virtual float GetPassiveTimer()final { return m_passiveTimer; }
	virtual float GetPassiveTimerMax()final { return m_passiveTimerMax; }
	virtual bool GetWhilePassive()final { return m_bWhilePassive; }
	virtual bool GetHavePassiveCD()final { return m_bHavePassiveCD; }
	virtual bool GetWaitPassiveTimer()final { return m_bWaitPassiveTimer; }
	virtual bool GetPassiveOnly()final { return m_bPassiveOnly; }

	virtual S_Status GetGearStatus()final { return m_status; }
	virtual S_Status GetGearBonusStatus()final { return m_bounusStatus; }
	virtual int GetGearNumber()final { return m_gearNumber; }
	virtual int GetGearCnt()final { return m_gearCnt; }
	virtual bool GetUseGearCnt()final { return m_bUseGearCnt; }
	//呼び出し側での書き換えを防ぐため、constにキャストする必要がある
	//const関数で返すと、呼び出し元でconstを付ける必要があるため、constを外して返す
	virtual KdTexture* GetGearIconTex() const final { return const_cast<KdTexture*>(m_gearIconTex); }
protected:
	// 位置を持つスキルは CastFrom、所有者だけの効果は OnceActiveGear を実装する。
	virtual void CastFrom(const HitBase&, const Math::Vector2&) {}
	virtual const HitBase* GetCloneCaster() const { return nullptr; }
	Math::Vector2 MouseWorldPosition() const;

	//装備が持つ増加ステータス
	S_Status m_status;
	S_Status m_bounusStatus;				//装備が持つ増加ステータスのうち、装備効果で一時的に増加するステータス
	int m_gearNumber;
	int m_gearCnt = 0;						//装備が持つ固有のカウンター
	bool m_bUseGearCnt = false;				//装備が持つ固有のカウンターを使用する場合にTrueにすることでUIに表示されるようになる。
	//クールダウンなど
	//アクティブ用
	float m_activeCD;
	float m_activeCDMax;
	float m_activeTimer;
	float m_activeTimerMax;
	bool m_bWhileActive;					//アクティブの効果が発動中かどうか
	bool m_bHaveActiveCD = true;
	bool m_bWaitActiveTimer = false;		//アクティブの効果が終了してから、アクティブのクールダウンを開始する場合にTrueにする
	//パッシブ用
	float m_passiveCD;
	float m_passiveCDMax;
	float m_passiveTimer;
	float m_passiveTimerMax;
	bool m_bWhilePassive;					//パッシブの効果が発動中かどうか
	bool m_bHavePassiveCD = true;	
	bool m_bWaitPassiveTimer = false;		//パッシブの効果が終了してから、パッシブのクールダウンを開始する場合にTrueにする
	bool m_bPassiveOnly = false;			//装備効果がパッシブのみの場合にTrueにして、アクティブのクールダウンを無効化する
											
	//装備アイコン
	KdTexture* m_gearIconTex;
	//プレイヤーを参照するためのポインタ
	C_PlayerBase* m_pPlayer = nullptr;
	//UIマネージャを参照するためのポインタ
	C_UIManager* m_pUIManager = nullptr;
private:
};