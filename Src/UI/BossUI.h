#pragma once

class C_BossManager;
class C_UIManager;
class C_BossBase;
class C_BossUI
{
public:
	C_BossUI() {};
	~C_BossUI() {};
	void Init(C_BossManager* a_pBossManager, C_UIManager* a_pUIManager);
	void Update();
	void Draw();
	void Release();
private:
	friend class C_Boss9; // 双子のゲージも既存のテクスチャを使う。
	C_BossManager* m_pBossManager;
	C_UIManager* m_pUIManager;
	C_BossBase* m_pBoss;
	KdTexture m_bossHpGaugeTex;
	KdTexture m_bossHpHeadTex;
	KdTexture m_bossHpTailTex;
	KdTexture m_bossHpBaseBodyTex;
	KdTexture m_bossHpBaseRimTex;
	KdTexture m_bossHpFrameBodyTex;
	KdTexture m_bossHpFrameRimTex;

	Math::Vector2 m_hpGaugePos = { 0, 280 };
	Math::Vector2 m_scale;

	float m_hpOffset = 0;
	float m_hpBuf;
	int m_hpScaleLine = 20;
	static const int m_hpBorderLine = 100;
	static const int m_hpBorderLine2 = 500;
};