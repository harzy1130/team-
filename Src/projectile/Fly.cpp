#include "Fly.h"

void C_Fly::Init(C_PlayerBase* a_pPlayer)
{
	m_pPlayer = a_pPlayer;
	TEXTURE_LOADER.LoadTexture(m_pFlyTex, "Fly", "Src/Projectile/Fly.png");

}

FlyResult C_Fly::Update()
{

	return FlyResult::End;
}
