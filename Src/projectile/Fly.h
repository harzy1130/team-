#pragma once
#include "Player/PlayerBase.h"
#include "Application/TextureLoader.h"
#include "Hit/HitBase.h"

class C_Fly
{
public:
	C_Fly() {};
	~C_Fly() {};
	void Init(C_PlayerBase* a_pPlayer);
	FlyResult Update();
	void Draw();

private:
	KdTexture* m_pFlyTex = nullptr;
	C_PlayerBase* m_pPlayer = nullptr;
	HitBase* m_pTarget = nullptr;
};