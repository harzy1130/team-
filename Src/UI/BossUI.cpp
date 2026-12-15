#include "BossUI.h"
#include "Boss/BossBase.h"
#include "Boss/BossManager.h"
#include "UIManager.h"

void C_BossUI::Init(C_BossManager* a_pBossManager, C_UIManager* a_pUIManager)
{
	m_bossHpGaugeTex.Load("Src/UI/Texture/BossUI/bossHpGauge.png");
	m_bossHpHeadTex.Load("Src/UI/Texture/BossUI/bossHpHead.png");
	m_bossHpTailTex.Load("Src/UI/Texture/BossUI/bossHpTail.png");
	m_hpGaugePos = { 0, 200 };
}

void C_BossUI::Update()
{
	
}

void C_BossUI::Draw()
{
	DrawTexFromTex(&m_bossHpGaugeTex, m_hpGaugePos);
}

void C_BossUI::Release()
{
	m_bossHpGaugeTex.Release();
	m_bossHpHeadTex.Release();
	m_bossHpTailTex.Release();
}
