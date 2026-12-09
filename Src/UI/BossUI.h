#pragma once
#include "Boss/BossBase.h"

class C_BossBase;
class C_BossUI
{
public:
	C_BossUI() {};
	~C_BossUI() {};
	void Init(C_BossBase* a_pBoss, C_UIManager* a_pUIManager);
	void Update();
	void Draw();
private:
	C_BossBase* m_pBoss;
	KdTexture m_bossBarTex;
	Math::Vector2 m_pos;
	Math::Vector2 m_scale;
};