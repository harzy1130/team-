#pragma once
#include"BossBase.h"
#include"projectile/Earthquake.h"

class C_ParticleManager;
class C_Boss : public C_BossBase {
public:
	C_Boss();
	~C_Boss() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera,C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Release() override;
	void Update()override;
    void CheckRealtimePlayerHits(const Math::Vector2& previousPlayerPosition) override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
	BossAttackWarningType GetAttackWarningType() const override;


private:
	C_ParticleManager& m_particle;
	int m_handle;

	void InitAttackWarnings();
	KdTexture* GetAttackWarningTexture();
	
	std::array<KdTexture, 4> m_attackIcons;
	void BossUpdate();
	bool IsBodyAttackActive() const;

	void EarthquakeUpdate();
	void CauseEarthquake(float a_range, float a_time, float a_speed);
	void OnDeath() override;
	void ChangeChargeStance();
	void ChargeStance();

	void StartWalk();
	void Walk();

	void StartDashCharge();
	void DashCharge();

	void StartJumpCharge();
	void JumpCharge();

	void StartEarthquake();
	void Earthquake();

	void StartLandShake();
	void LandShake();

	void StartMeteorStrike();
	void MeteorStrike();

	void StartTired(int a_tiredTime = 60);
	void Tired();

	enum State {
		stance,
		walk,
		jumpCharge,
		dashCharge,
		earthquake,
		landShake,
		meteorStrike,
		tired,
	};
	// 溜め開始時に決定し、途中のプレイヤーの高さでは変更しない。
	State m_nextChargeState = State::dashCharge;
	unique_ptr<HitBase> m_bodyCopy;
	//スキル使用頻度
	int m_moveCnt;
	//スキル使用回数
	int m_useCnt;

	//クールダウン
	float m_chargeCD;
	float m_earthquakeCD;
	float m_landShakeCD;
	float m_meteorStrikeCD;

	//移動状態
	float m_backStep;
	bool m_bSlam;

	//行動パターン
	float m_chargeRange = CHIP_SIZE * 10;
	float m_quakeRange = CHIP_SIZE * 15;
	float m_landShakeRange = CHIP_SIZE * 6;
	std::vector<unique_ptr<C_Earthquake>> m_quake;


};
