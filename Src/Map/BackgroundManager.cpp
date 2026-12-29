#include "BackgroundManager.h"
#include "Application/TextureLoader.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera, C_Map* a_pMap)
{
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	std::string path = "Src/Map/Background/";
	for(int i = 0; i < m_skyTexNum; i++)
	{
		TEXTURE_LOADER.LoadTexture(m_sky[i], "Sky" + std::to_string(i),path + "Sky" + std::to_string(i) + ".png");
	}
	for (int i = 0; i < m_cloudTexNum; i++)
	{
		TEXTURE_LOADER.LoadTexture(m_cloud[i], "Cloud" + std::to_string(i), path + "Cloud" + std::to_string(i) + ".png");
		m_cloudPos[i] = { 0,0 };
	}
	for(int i = 0; i < m_backLayerNum; i++)
	{
		TEXTURE_LOADER.LoadTexture(m_backGrounds[i], "BackgroundsLayer" + std::to_string(i),path + "BackgroundsLayer" + std::to_string(i) + ".png");
		m_backGroundsScrollWeight[i] = 1;
		m_backGroundWidth[i] = m_backGrounds[i]->GetInfo().Width;
	}
	//スクロールの重みを設定
	m_backGroundsScrollWeight[0] = 0.01f;
	m_backGroundsScrollWeight[1] = 0.1f;
	m_backGroundsScrollWeight[2] = 0.2f;
	m_backGroundsScrollWeight[3] = 0.35f;
	m_backGroundsScrollWeight[4] = 0.5f;
	m_backGroundsScrollWeight[5] = 0.7f;
	m_backGroundsScrollWeight[6] = 0.8f;
	m_backGroundsScrollWeight[7] = 0.8f;

	for (int i = 0; i < m_stageSelectsLayerNum; i++)
	{
		TEXTURE_LOADER.LoadTexture(m_stageSelects[i], "StageSelect" + std::to_string(i), path + "StageSelect" + std::to_string(i) + ".png");
		m_stageSelectsScroll[i] = 0.0f;
		m_stageSelectsScrollWeight[i] = 0.5f;
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; i++)
	{
		TEXTURE_LOADER.LoadTexture(m_stageSelectsOverLayer[i], "StageSelectOverLayer" + std::to_string(i), path + "StageSelectOverLayer" + std::to_string(i) + ".png");
		m_stageSelectsOverLayerScroll[i] = 0.0f;
		m_stageSelectsOverLayerScrollWeight[i] = 0.0f;
	}
	m_stageSelectsOverLayerScrollWeight[0] = 1.7f;
}

void C_BackgroundManager::Update()
{
	for (int i = 0; i < m_stageSelectsLayerNum; ++i)
	{
		m_stageSelectsScrollX[i] = GetScrollXResetPoint(m_stageSelectsScrollWeight[i], SCREEN_WIDTH);
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; ++i)
	{
		m_stageSelectsOverLayerScrollX[i] = GetScrollXResetPoint(m_stageSelectsOverLayerScrollWeight[i], SCREEN_WIDTH);
	}
	for(int i = 0; i < m_backLayerNum; ++i)
	{
		//if (!m_dbg)break;
		switch (i)
		{
		case 3:
		case 5:
		case 4:
		case 6:
		default:
			break;
		}
		m_backGroundsScrollX[i] = GetScrollXResetPoint(m_backGroundsScrollWeight[i], m_backGroundWidth[i]);
	}
	//空のアニメーション
	m_skyAnimationWait += 1.0f / 5;
	if (m_skyAnimationWait >= 1.0f)
	{
		m_skyAnimationWait = 0.0f;
		m_skyAnimationFrame = (m_skyAnimationFrame + 1) % m_skyTexNum;
	}
	//m_skyPos = { 0, BOTTOM_EDGE / 2};
	m_skyPos = { 0, 0};
}

void C_BackgroundManager::Draw(GameState a_gameState)
{
	float zoom = m_pCamera->GetZoomSize();
	float size = 0;
	switch (a_gameState)
	{
	case Title:
		break;
	case Select:
		for (int i = 0; i < m_stageSelectsLayerNum; ++i)
		{
			size = 1.0f + (zoom - 1.0f) * m_backGroundsScrollWeight[i];
			float scrollX = -m_pCamera->GetPos().x * size * m_stageSelectsScrollWeight[i] + m_stageSelectsScrollX[i] * size;
			DrawTexFromTex(m_stageSelects[i],
				{scrollX ,0},
				size);
			DrawTexFromTex(m_stageSelects[i],
				{scrollX + SCREEN_WIDTH * size,0},
				size);
		}
		break;
	case Game:
		DrawTexFromTex(m_sky[m_skyAnimationFrame], m_skyPos);
		for (int i = 0; i < m_cloudTexNum; ++i)
		{
			DrawTexFromTex(m_cloud[i], m_cloudPos[i]);
		}
		for(int i = 0; i < m_backLayerNum; ++i)
		{
			size = 1.0f + (zoom - 1.0f) * m_backGroundsScrollWeight[i];
			float scrollX = -m_pCamera->GetPos().x * size * m_backGroundsScrollWeight[i] + (m_backGroundsPos[i].x + m_backGroundWidth[i] / 4) * size + m_backGroundsScrollX[i] * size;
			DrawTexFromTex(m_backGrounds[i],
				{ scrollX, ( -m_pCamera->GetPos().y * m_backGroundsScrollWeight[i] + m_pCamera->GetCameraMinPos().y * m_backGroundsScrollWeight[i]) * zoom + (TOP_EDGE * size - TOP_EDGE) + m_backGroundsPos[i].y * size },
				size);
			DrawTexFromTex(m_backGrounds[i],
				{ scrollX + m_backGroundWidth[i] * size, ( -m_pCamera->GetPos().y * m_backGroundsScrollWeight[i] + m_pCamera->GetCameraMinPos().y * m_backGroundsScrollWeight[i]) * zoom + (TOP_EDGE * size - TOP_EDGE) + m_backGroundsPos[i].y * size },
				size);
		}	
		break;
	case Result:
		break;
	default:
		break;
	}
}

void C_BackgroundManager::DrawOverLayer(GameState a_gameState)
{
	float zoom = m_pCamera->GetZoomSize();
	float size = 0;
	switch (a_gameState)	
	{
	case Title:
		break;
	case Select:
		for(int i = 0; i < m_stageSelectsOverLayerNum; ++i)
		{
			size = 1.0f + (zoom - 1.0f) * m_backGroundsScrollWeight[i];
			float scrollX = -m_pCamera->GetPos().x * size * m_stageSelectsOverLayerScrollWeight[i] + m_stageSelectsOverLayerScrollX[i] * size;
			DrawTexFromTex(m_stageSelectsOverLayer[i],
				{ scrollX,0 },
				size);
			DrawTexFromTex(m_stageSelectsOverLayer[i],
				{ scrollX + SCREEN_WIDTH * size,0 },
				size);
		}
		break;
	case Game:
		break;
	case Result:
		break;
	default:
		break;
	}
}

void C_BackgroundManager::Release()
{
}

float C_BackgroundManager::GetScrollXResetPoint(float a_weight, float a_width)
{
	return int((m_pCamera->GetPos().x * a_weight) / a_width) * a_width;
}
