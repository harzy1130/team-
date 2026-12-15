#pragma once

class C_BossManager;
class C_UIManager;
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
	C_BossManager* m_pBossManager;
	C_UIManager* m_pUIManager;

	KdTexture m_bossHpGaugeTex;
	KdTexture m_bossHpHeadTex;
	KdTexture m_bossHpTailTex;
	Math::Vector2 m_hpGaugePos;
	Math::Vector2 m_scale;
};