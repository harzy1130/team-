#pragma once
#include "Player/PlayerBase.h"
#include "Application/TextureLoader.h"
#include "Hit/HitBase.h"

class C_Fly : public HitBase
{
public:
	C_Fly() {};
	C_Fly(int a_number): m_number(a_number) {};
	~C_Fly() {};
	void Init(C_PlayerBase* a_pPlayer);
	FlyResult Update();
	void Draw();

	void SetTarget(HitBase* a_pTarget);
private:
	void Idle();
	void Attack();

	KdTexture* m_pFlyTex = nullptr;

	FlyState m_state = FlyState::Idle;
	int m_number = 0;
	//プレイヤーのポインタ
	C_PlayerBase* m_pPlayer = nullptr;
	HitBase* m_pTarget = nullptr;
};