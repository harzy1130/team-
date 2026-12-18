#pragma once
#include "BossBase.h"
#include "SE/SE.h"
#include "Skill/SunFireAura.h"
#include "Skill/BossNormalAttack.h"

class C_ParticleManager;
class C_Boss5 : public C_BossBase {
public:
	C_Boss5();
	~C_Boss5() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Release() override;
	void Update()override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;

private:
	void StartWalk();
	void Walk();

	void StartNormalAttack();
	void NormalAttack();
	//Conquerorは通常攻撃時にスタックが溜り、スタックに応じて攻撃力が上昇する。
	//最大スタック時にConqueror状態となり、攻撃力が大幅に上昇する。
	//現在のスタック数に応じてパーティクルを豪華にしてほしい。あと最大スタック到達時にもパーティクルを出してほしい。
	void ConquerorUpdate();
	//SunFireAuraは一定時間ごとに周囲にダメージを与えるオーラを展開する。
	//オーラ範囲は画像で描画するつもりだが、パーティクルも出してほしい。こっちもm_sunFireAuraTickに応じて豪華にしてほしい。
	// SunFireAuraはプレイヤーの装備でも使う予定なのでSunFireクラスから出してほしいです。
	//あとは頼みましたよ。。。
	void SunFireAuraUpdate();

	const float m_attackRange = CHIP_SIZE * 3.5;
	C_ParticleManager& m_particle;
	int m_moveCnt = 0;
	int m_conqueror = 0;
	int m_conquerorTimer = 180;
	int m_sunFireAuraTick = 60;
	int m_tickResetTimer = 180;
	
	float m_baseAtk = 10;
	float m_baseTickRate = 60;
	enum State {
		walk,
		normalAttack,
	};
	int m_handle;
	C_SunFireAura m_sunFireAura;
	C_BossNormalAttack m_normalAttack;
};