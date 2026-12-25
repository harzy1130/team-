#include "DamageUI.h"
void C_DamageUI::Init(KdTexture* a_pNumberTex, KdTexture* a_pFrameTex, C_Camera* a_pCamera)
{
	std::string path = "Src/UI/Texture/DamageUI/";
	m_criticalTex.Load(path+ "Critical.png");
	if (!m_backstabTex.Load(path + "Backstab.png"))
		OutputDebugStringA("Failed to load Src/UI/Texture/DamageUI/Backstab.png\n");
	m_numberTex = a_pNumberTex;
	m_numberFrameTex = a_pFrameTex;
	m_pCamera = a_pCamera;
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		//m_damageUIs[i].Init(m_pCamera);
		m_damageUIs[i].SetNumberTexture(m_numberTex);
		m_damageUIs[i].SetFrameTexture(m_numberFrameTex);
		m_criticalFlg[i] = false;
		m_backstabFlg[i] = false;
		m_criticalUiPos[i] = { 0,0 };
		m_drawUiSize[i] = { 0,0 };
	}
}

void C_DamageUI::Update()
{
	//if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
	//	//CreateDamageUI(428, { 0,0 }, true, false);
	//	CreateEnemyDamageUI(428, { 0,0 }, true, false);
	//}
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		if (!m_damageUIs[i].GetDrawFlg())continue;
		m_damageUIs[i].MoveDamage();
		//m_damageUIs[i].MoveEffectDamage();
		m_damageUIs[i].Update();

		m_criticalUiPos[i] = m_damageUIs[i].GetDrawPos();
		m_drawUiSize[i] = m_damageUIs[i].GetSize();

		//if (!m_criticalFlg[i])continue;
		m_color[i] = { m_criticalColor.R(), m_criticalColor.G(), m_criticalColor.B(), m_damageUIs[i].GetAlpha() };

		m_transMat = Math::Matrix::CreateTranslation(
			m_criticalUiPos[i].x-35*m_drawUiSize[i].x, m_criticalUiPos[i].y, 0);
		m_scaleMat = Math::Matrix::CreateScale(m_drawUiSize[i].x, m_drawUiSize[i].y, 1.0f);
		m_criticalUiMat[i] = m_scaleMat * m_transMat;
	}
}

void C_DamageUI::Draw()
{
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		if (!m_damageUIs[i].GetDrawFlg()) continue;
		m_damageUIs[i].Draw();

		if (m_backstabFlg[i])
		{
			const auto& info = m_backstabTex.GetInfo();
			if (info.Width == 0 || info.Height == 0) continue;

			const Math::Rectangle source(
				0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
			const Math::Color color(1.0f, 1.0f, 1.0f, m_damageUIs[i].GetAlpha());

			SHADER.m_spriteShader.SetMatrix(m_criticalUiMat[i]);
			SHADER.m_spriteShader.DrawTex(
				&m_backstabTex, -24, 0, 74, 80, &source, &color, {0.5f, 0.5f});
		}
		else if (m_criticalFlg[i])
		{
			// クリティカルUIの場合の描画
			SHADER.m_spriteShader.SetMatrix(m_criticalUiMat[i]);
			Math::Rectangle srcRect = { 0,0,37,34 };	//テクスチャ座標
			SHADER.m_spriteShader.DrawTex(&m_criticalTex, 0, 0, &srcRect, &m_color[i]);
		}
	}
}

void C_DamageUI::Release()
{
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		m_damageUIs[i].Release();
	}
	m_criticalTex.Release();
	m_backstabTex.Release();
}

void C_DamageUI::CreateDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical, bool a_backstab)
{
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		if (!m_damageUIs[i].GetDrawFlg())
		{
			m_backstabFlg[i] = a_backstab;
			if (a_critical && !a_backstab)
			{
				// クリティカルの場合の処理
				m_criticalFlg[i] = true;
				m_damageUIs[i].Generate(a_Damage, a_Pos, m_moveSpeed, m_cUIsize, 0.0f, m_criticalColor, m_frameColor, m_cUiTime, a_movingDirectionX);
			}
			else
			{
				// 通常のダメージUIの生成
				m_criticalFlg[i] = false;
				m_damageUIs[i].Generate(a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, m_dmgColor, m_frameColor, m_UiTime, a_movingDirectionX);
			}
			return;
		}
	}
}

// 敵のダメージUI生成
void C_DamageUI::CreateEnemyDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		if (!m_damageUIs[i].GetDrawFlg())
		{
			// 通常のダメージUIの生成(敵)
			m_criticalFlg[i] = false;
			m_backstabFlg[i] = false;
			m_damageUIs[i].Generate(a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f,m_enemyDmgColor,m_frameColor, m_UiTime, a_movingDirectionX);
			return;
		}
	}
}

void C_DamageUI::CreateGearDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	if(a_Damage <= 0) return;
	for (int i = 0; i < m_maxDamageUI; i++)
	{
		if (!m_damageUIs[i].GetDrawFlg())
		{
			// 通常のダメージUIの生成(装備)
			m_criticalFlg[i] = false;
			m_backstabFlg[i] = false;
			m_damageUIs[i].Generate(a_Damage, a_Pos, m_moveSpeed, m_UIsize*0.9f, 0.0f, m_gearDmgColor, m_frameColor, m_UiTime, a_movingDirectionX);
			return;
		}
	}
}
