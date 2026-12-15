#include "BackgroundManager.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera, C_Map* a_pMap)
{
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	std::string path = "Src/Map/Background/";
	for(int i = 0; i < m_backLayerNum; i++)
	{
		m_backGrounds[i].Load(path + "Background" + std::to_string(i) + ".png");
		m_backGroundsScrollWeight[i] = 0;
	}
	//スクロールの重みを設定
	m_backGroundsScrollWeight[7] = 0.01;
	m_backGroundsScrollWeight[8] = 0.1;
	m_backGroundsScrollWeight[9] = 0.3;
	m_backGroundsScrollWeight[10] = 0.8;
	m_backGroundsScrollWeight[11] = 0.8;
	for (int i = 0; i < m_stageSelectsLayerNum; i++)
	{
		m_stageSelects[i].Load(path + "StageSelect" + std::to_string(i) + ".png");
		m_stageSelectsScroll[i] = 0.0f;
		m_stageSelectsScrollWeight[i] = 0.5f;
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; i++)
	{
		m_stageSelectsOverLayer[i].Load(path + "StageSelectOverLayer" + std::to_string(i) + ".png");
		m_stageSelectsOverLayerScroll[i] = 0.0f;
		m_stageSelectsOverLayerScrollWeight[i] = 0.0f;
	}
	m_stageSelectsOverLayerScrollWeight[0] = 1.7f;
}

void C_BackgroundManager::Update()
{
	for (int i = 0; i < m_stageSelectsLayerNum; ++i)
	{
		m_stageSelectsScrollX[i] = GetScrollXResetPoint(m_stageSelectsScrollWeight[i]);
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; ++i)
	{
		m_stageSelectsOverLayerScrollX[i] = GetScrollXResetPoint(m_stageSelectsOverLayerScrollWeight[i]);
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
		m_backGroundsScrollX[i] = GetScrollXResetPoint(m_backGroundsScrollWeight[i]);
	}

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
			DrawTexFromTex(&m_stageSelects[i],
				{scrollX,0},
				size);
			DrawTexFromTex(&m_stageSelects[i],
				{scrollX + SCREEN_WIDTH * size,0},
				size);
		}
		break;
	case Game:
		for(int i = 0; i < m_backLayerNum; ++i)
		{
			size = 1.0f + (zoom - 1.0f) * m_backGroundsScrollWeight[i];
			float scrollX = -m_pCamera->GetPos().x * size * m_backGroundsScrollWeight[i] + m_backGroundsPos[i].x * size + m_backGroundsScrollX[i] * size;
			DrawTexFromTex(&m_backGrounds[i],
				{ scrollX, ( -m_pCamera->GetPos().y * m_backGroundsScrollWeight[i] + m_pCamera->GetCameraMinPos().y * m_backGroundsScrollWeight[i]) * zoom + (TOP_EDGE * size - TOP_EDGE) + m_backGroundsPos[i].y * size },
				size);
			DrawTexFromTex(&m_backGrounds[i],
				{ scrollX + SCREEN_WIDTH * size, ( -m_pCamera->GetPos().y * m_backGroundsScrollWeight[i] + m_pCamera->GetCameraMinPos().y * m_backGroundsScrollWeight[i]) * zoom + (TOP_EDGE * size - TOP_EDGE) + m_backGroundsPos[i].y * size },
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
			DrawTexFromTex(&m_stageSelectsOverLayer[i],
				{ scrollX,0 },
				size);
			DrawTexFromTex(&m_stageSelectsOverLayer[i],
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
	for(int i = 0; i < m_backLayerNum; ++i)
	{
		m_backGrounds[i].Release();
	}
	for (int i = 0; i < m_stageSelectsLayerNum; ++i)
	{
		m_stageSelects[i].Release();
	}
	for (int i = 0; i < m_stageSelectsOverLayerNum; ++i)
	{
		m_stageSelectsOverLayer[i].Release();
	}
}

float C_BackgroundManager::GetScrollXResetPoint(float a_weight)
{
	return int((m_pCamera->GetPos().x * a_weight) / SCREEN_WIDTH) * SCREEN_WIDTH;
}
