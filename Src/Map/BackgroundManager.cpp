#include "BackgroundManager.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera, C_Map* a_pMap)
{
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	std::string path = "Src/Map/Background/";
	for(int i = 0; i < m_backLayerNum; i++)
	{
		m_backGrounds[i].Load(path + "Background" + std::to_string(i) + ".png");
	}
	for (int i = 0; i < m_stageSelectsLayerNum; i++)
	{
		m_stageSelects[i].Load(path + "StageSelect" + std::to_string(i) + ".png");
	}
	for(int i = 0; i < m_stageSelectsOverLayerNum; i++)
	{
		m_stageSelectsOverLayer[i].Load(path + "StageSelectOverLayer" + std::to_string(i) + ".png");
	}
}

void C_BackgroundManager::Update()
{
	
}

void C_BackgroundManager::Draw(GameState a_gameState)
{
	switch (a_gameState)
	{
	case Title:
		break;
	case Select:
		for (int i = 0; i < m_stageSelectsLayerNum; ++i)
		{
			DrawTexFromTex(&m_stageSelects[i]);
		}
		break;
	case Game:
		for(int i = 0; i < m_backLayerNum; ++i)
		{
			switch (i)
			{
			case 7: {
				DrawTexFromTex(&m_backGrounds[i], { 0, -m_pCamera->GetPos().y * 0.01f + m_pCamera->GetCameraMinPos().y * 0.01f });
				break;
			}
			case 8: {
				DrawTexFromTex(&m_backGrounds[i], { 0, -m_pCamera->GetPos().y * 0.1f + m_pCamera->GetCameraMinPos().y * 0.1f });
				break;
			}
			case 9: {
				DrawTexFromTex(&m_backGrounds[i], { 0, -m_pCamera->GetPos().y * 0.3f + m_pCamera->GetCameraMinPos().y * 0.3f });
				break;
			}
			case 10: 
			case 11:{
				DrawTexFromTex(&m_backGrounds[i], { 0, -m_pCamera->GetPos().y * 0.8f + m_pCamera->GetCameraMinPos().y * 0.8f });
				break;
			}
			default:
				DrawTexFromTex(&m_backGrounds[i]);
				break;
			}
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
