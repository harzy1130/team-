#include "BossUI.h"

void C_BossUI::Init(C_BossBase* a_pBoss, C_UIManager* a_pUIManager)
{
	m_bossBarTex.Load("Src/UI/Texture/BossUI/bossBar.png");
}

void C_BossUI::Update()
{
}

void C_BossUI::Draw()
{
	//DrawTexFromTex(&m_bossBarTex);
}
