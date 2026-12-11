#include "BackgroundManager.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera, C_Map* a_pMap)
{
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	std::string path = "Src/Map/Background/";
	for(int i = 0; i < m_backLayerNum; i++)
	{
		m_backGrounds[i].Load(path + "Background" + std::to_string(i) + ".png");
		m_backGroundsScroll[i] = 0.0f;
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
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; i++)
	{
		m_stageSelectsOverLayer[i].Load(path + "StageSelectOverLayer" + std::to_string(i) + ".png");
		m_stageSelectsOverLayerScroll[i] = 0.0f;
	}
}

void C_BackgroundManager::Update()
{
	for(int i = 0; i < m_backLayerNum; ++i)
	{
		m_backGroundsScroll[i] = -(m_pCamera->GetZoomSize() * m_pCamera->GetPos().x * m_backGroundsScrollWeight[i]);
	}
	for (int i = 0; i < m_stageSelectsLayerNum; ++i)
	{
		m_stageSelectsScroll[i] ;
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; ++i)
	{
		m_stageSelectsOverLayerScroll[i] += 0.1f;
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
		//for (int i = 0; i < m_stageSelectsLayerNum; ++i)
		//{
		//	DrawTexFromTex(&m_stageSelects[i]);
		//}
		//break;
	case Game:
		for(int i = 0; i < m_backLayerNum; ++i)
		{
			size = 1.0f + (zoom - 1.0f) * m_backGroundsScrollWeight[i];
			DrawTexFromTex(&m_backGrounds[i],
				{ m_backGroundsScroll[i], (-m_pCamera->GetPos().y * m_backGroundsScrollWeight[i] + m_pCamera->GetCameraMinPos().y * m_backGroundsScrollWeight[i]) * zoom + (TOP_EDGE * size - TOP_EDGE) },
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
	switch (a_gameState)	
	{
	case Title:
		break;
	case Select:
		for(int i = 0; i < m_stageSelectsOverLayerNum; ++i)
		{
			DrawTexFromTex(&m_stageSelectsOverLayer[i]);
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
