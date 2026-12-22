#include "BossUI.h"
#include "Boss/Boss9.h"
#include "Boss/BossBase.h"
#include "Boss/BossManager.h"
#include "UIManager.h"

void C_BossUI::Init(C_BossManager* a_pBossManager, C_UIManager* a_pUIManager)
{
	m_bossHpGaugeTex.Load("Src/UI/Texture/PlayerUI/PlayerHpGauge.png");
	m_bossHpHeadTex.Load("Src/UI/Texture/PlayerUI/PlayerHpHead.png");
	m_bossHpTailTex.Load("Src/UI/Texture/PlayerUI/PlayerHpTail.png");
	m_bossHpFrameBodyTex.Load("Src/UI/Texture/BossUI/HpFrameBody.png");
	m_bossHpFrameRimTex.Load("Src/UI/Texture/BossUI/HpFrameRim.png");
	m_bossHpBaseBodyTex.Load("Src/UI/Texture/BossUI/HpBaseBody.png");
	m_bossHpBaseRimTex.Load("Src/UI/Texture/BossUI/HpBaseRim.png");
	m_pBossManager = a_pBossManager;
	m_pUIManager = a_pUIManager;
	m_pBoss = nullptr;
	m_hpBuf = 0.0f;
}

void C_BossUI::Update()
{
	if (!m_pBossManager->GetBossCount()) { m_pBoss = nullptr; m_hpBuf = 0.0f; return; }
	if (auto* twins = C_Boss9::FindGaugeOwner(*m_pBossManager))
	{
		m_pBoss = nullptr;
		twins->UpdateTwinGauges();
		return;
	}
	if (m_pBossManager->GetAliveBossCount() <= 0 && m_hpBuf <= 0)m_hpGaugePos.y += (TOP_EDGE + m_bossHpFrameBodyTex.GetInfo().Height - m_hpGaugePos.y) * 0.05f;
	else m_hpGaugePos = { 0, 280 };
}

void C_BossUI::Draw()
{
	if (m_pBossManager->GetBossCount() <= 0) return;
	if (auto* twins = C_Boss9::FindGaugeOwner(*m_pBossManager))
	{
		twins->DrawTwinGauges(*this);
		return;
	}
	float hpRatio = 0.0f;
	float bufHpRatio = 0.0f;
	float gaugeSize = 2.0f;

	C_BossBase* currentBoss = nullptr;
	C_BossBase* pBoss = nullptr;
	for (int i = 0; i < m_pBossManager->GetBossCount(); i++)
	{
		C_BossBase* candidate = m_pBossManager->GetBoss(i);
		if (candidate == m_pBoss) currentBoss = candidate;
		if (!candidate || !candidate->GetAlive())continue;
		if (!pBoss || (!pBoss->IsMainBoss() && candidate->IsMainBoss())) pBoss = candidate;
	}
	m_pBoss = currentBoss;
	if (!(m_pBoss && !m_pBoss->GetAlive() && m_pBoss->GetHp() <= 0 && m_hpBuf > 0))
	{
		if (pBoss)
		{
			if (!m_pBoss) m_hpBuf = static_cast<float>(pBoss->GetHp());
			m_pBoss = pBoss;
		}
	}
	if (!m_pBoss)return;
	m_pBoss->IsMainBoss() ? gaugeSize = 3.0f : gaugeSize = 2.0f;

	//â∫ínÇÃï`âÊ
	DrawTexFromTex(&m_bossHpBaseBodyTex, m_hpGaugePos, { gaugeSize, 1 });
	DrawTexFromTex(&m_bossHpBaseRimTex, m_hpGaugePos + Math::Vector2{ static_cast<float>(m_bossHpBaseBodyTex.GetInfo().Width / 2 * gaugeSize + m_bossHpBaseRimTex.GetInfo().Width / 2), 0 });
	DrawTexFromTex(&m_bossHpBaseRimTex, m_hpGaugePos - Math::Vector2{ static_cast<float>(m_bossHpBaseBodyTex.GetInfo().Width / 2 * gaugeSize + m_bossHpBaseRimTex.GetInfo().Width / 2), 0 }, -1);

	//íÜêgÇÃï`âÊ
	hpRatio = static_cast<float>(m_pBoss->GetHp()) / static_cast<float>(m_pBoss->GetMaxHp());
	m_hpBuf -= (m_hpBuf - m_pBoss->GetHp()) * 0.1f;
	if (fabsf(m_hpBuf - m_pBoss->GetHp()) < 1.0f)m_hpBuf = static_cast<float>(m_pBoss->GetHp());
	bufHpRatio = m_hpBuf / static_cast<float>(m_pBoss->GetMaxHp());
	m_hpOffset = hpRatio > 0 ? m_bossHpHeadTex.GetInfo().Width + m_bossHpTailTex.GetInfo().Width : m_hpOffset * 0.9f;
	float gaugeOffset = std::max(m_hpOffset - m_bossHpHeadTex.GetInfo().Width, 0.0f);
	int headOffset = gaugeOffset <= 0 ? m_bossHpHeadTex.GetInfo().Width - m_hpOffset : 0;
	SHADER.m_spriteShader.SetMatrix(CreateMat(m_hpGaugePos - Math::Vector2{ m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2 * (1 - bufHpRatio) + (m_bossHpTailTex.GetInfo().Width - gaugeOffset / 2), 0 }));
	SHADER.m_spriteShader.DrawTex(&m_bossHpGaugeTex, 0, 0, &Math::Rectangle(0, 0, m_bossHpGaugeTex.GetInfo().Width * gaugeSize * bufHpRatio + gaugeOffset + 1, m_bossHpGaugeTex.GetInfo().Height), &Math::Color{ 0.5,0,0,1 });

	SHADER.m_spriteShader.SetMatrix(CreateMat(m_hpGaugePos - Math::Vector2{ (m_bossHpGaugeTex.GetInfo().Width * gaugeSize * (1 - bufHpRatio)) + headOffset / 2 - m_bossHpTailTex.GetInfo().Width / 2 - m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2 + (m_bossHpTailTex.GetInfo().Width - gaugeOffset), 0 }));
	SHADER.m_spriteShader.DrawTex(&m_bossHpHeadTex, 0, 0, &Math::Rectangle(headOffset, 0, m_bossHpHeadTex.GetInfo().Width - headOffset, m_bossHpHeadTex.GetInfo().Height), &Math::Color{ 0.5,0,0,1 });
	if (m_pBoss->GetHp() <= 0) goto DrawGaugeEnd;
	DrawTexFromTex(&m_bossHpGaugeTex, m_hpGaugePos - Math::Vector2{ m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2 * (1 - hpRatio), 0 }, { gaugeSize * hpRatio, 1 }, 0, { 1,0,0,1 });
	DrawTexFromTex(&m_bossHpHeadTex, m_hpGaugePos + Math::Vector2{ m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2 * hpRatio * 2 + m_bossHpHeadTex.GetInfo().Width / 2 - m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2, 0 }, 1, 0, { 1,0,0,1 });
	DrawTexFromTex(&m_bossHpTailTex, m_hpGaugePos - Math::Vector2{ static_cast<float>(m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2) + m_bossHpTailTex.GetInfo().Width / 2, 0 }, 1, 0, { 1,0,0,1 });
DrawGaugeEnd:;
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	for (int i = 0; i <= m_pBoss->GetMaxHp(); i += m_hpScaleLine)
	{
		int x = m_hpGaugePos.x - m_bossHpGaugeTex.GetInfo().Width * gaugeSize / 2 + (m_bossHpGaugeTex.GetInfo().Width * gaugeSize * i / m_pBoss->GetMaxHp());
		int thic = i % m_hpScaleLine == 0 ? 1 : 0;
		float alpha = i % m_hpScaleLine == 0 ? 0.4f : 0.2f;
		thic = i % m_hpBorderLine == 0 && i != 0 ? 1 : thic;
		thic = i % m_hpBorderLine2 == 0 && i != 0 ? 2 : thic;
		int y = thic == 1 && i % m_hpBorderLine != 0 ? m_hpGaugePos.y + m_bossHpGaugeTex.GetInfo().Height / 6 : m_hpGaugePos.y;
		int length = thic == 1 && i % m_hpBorderLine != 0 ? m_bossHpGaugeTex.GetInfo().Height / 3 : m_bossHpGaugeTex.GetInfo().Height / 2;
		if (thic <= 0)continue;
		SHADER.m_spriteShader.DrawBox(x, y, thic, length, &Math::Color{ 0,0,0,alpha });
	}
	//ògê¸ÇÃï`âÊ
	DrawTexFromTex(&m_bossHpFrameBodyTex, m_hpGaugePos, { gaugeSize, 1 });
	DrawTexFromTex(&m_bossHpFrameRimTex, m_hpGaugePos - Math::Vector2{ static_cast<float>(m_bossHpFrameBodyTex.GetInfo().Width / 2 * gaugeSize + m_bossHpFrameRimTex.GetInfo().Width / 2), 0 });
	DrawTexFromTex(&m_bossHpFrameRimTex, m_hpGaugePos + Math::Vector2{ static_cast<float>(m_bossHpFrameBodyTex.GetInfo().Width / 2 * gaugeSize + m_bossHpFrameRimTex.GetInfo().Width / 2), 0 }, -1);
}

void C_BossUI::Release()
{
	m_bossHpGaugeTex.Release();
	m_bossHpHeadTex.Release();
	m_bossHpTailTex.Release();
	m_bossHpFrameRimTex.Release();
	m_bossHpFrameBodyTex.Release();
	m_bossHpBaseBodyTex.Release();
	m_bossHpBaseRimTex.Release();
}
