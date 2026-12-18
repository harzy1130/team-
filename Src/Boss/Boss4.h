#pragma once
#include"BossBase.h"
#include"projectile/Bottle.h"

class C_ParticleManager;
class C_Boss4 : public C_BossBase {
public:
	C_Boss4();
	~C_Boss4() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Release() override;
	void Update()override;
	void CheckRealtimePlayerHits(const Math::Vector2& previousPlayerPosition) override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	//BossAttackWarningType GetAttackWarningType() const override;


private:
	C_ParticleManager& m_particle;
	int m_handle;

	//void InitAttackWarnings();
	//KdTexture* GetAttackWarningTexture();

	void BossUpdate();
	bool IsBodyAttackActive() const;

	void ThrowBottleUpdate();
	void CauseThrowBottle(float a_range, float a_time, float a_gravity, float a_speed, float a_throwAngle);
	void OnDeath() override;
	void ChangeChargeStance();
	void ChargeStance();

	void StartWalk();
	void Walk();

	void StartSurfingCharge();
	void SurfingCharge();

	void StartThrowBottle();
	void ThrowBottle();

	float CalcThrowAngle(float a_destPosX, float dir) const;

	void StartTired(int a_tiredTime = 60);
	void Tired();

	enum State {
		stance,
		walk,
		surfingCharge,
		throwBottle,
		tired,
	};
	// 溜め開始時に決定し、途中のプレイヤーの高さでは変更しない。
	State m_nextChargeState = State::surfingCharge;
	unique_ptr<HitBase> m_bodyCopy;
	//スキル使用頻度
	int m_moveCnt;
	//スキル使用回数
	int m_useCnt;

	const float BOTTLE_GRAVITY = 0.5;
	const float BOTTLE_SPEED = 20.0f;
	float m_throwAngle;
	float m_throwDestPosX = 0;

	//クールダウン
	float m_chargeCD;
	float m_throwBottleCD;

	////移動状態
	float m_backStep;

	//行動パターン
	float m_chargeRange = CHIP_SIZE * 6;
	float m_throwRange = CHIP_SIZE * 15;
	std::vector<unique_ptr<C_Bottle>> m_bottle;


};
