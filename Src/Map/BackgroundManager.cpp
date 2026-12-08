#include "BackgroundManager.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera, C_Map* a_pMap)
{
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	std::string path = "Src/Map/Background/";
	for(int i = 0; i < m_BackLayerNum; i++)
	{
		m_BackArray[i].Load(path + "Background" + std::to_string(i) + ".png");
	}
}

void C_BackgroundManager::Update()
{
	
}

void C_BackgroundManager::Draw()
{
	for(int i = 0; i < m_BackLayerNum; ++i)
	{
		switch (i)
		{
		case 7: {
			DrawTexFromTex(&m_BackArray[i], { 0, -(static_cast<float>(m_pCamera->GetPos().y) * 0.01f) + static_cast<float>(m_pCamera->GetCameraMinPos().y) * 0.01f });
			break;
		}
		case 8: {
			DrawTexFromTex(&m_BackArray[i], { 0, -(static_cast<float>(m_pCamera->GetPos().y) * 0.1f) + static_cast<float>(m_pCamera->GetCameraMinPos().y) * 0.1f });
			break;
		}
		case 9: {
			DrawTexFromTex(&m_BackArray[i], { 0, -(static_cast<float>(m_pCamera->GetPos().y) * 0.3f) + static_cast<float>(m_pCamera->GetCameraMinPos().y) * 0.3f });
			break;
		}
		case 10: 
		case 11:{
			DrawTexFromTex(&m_BackArray[i], { 0, -m_pCamera->GetPos().y + m_pCamera->GetCameraMinPos().y });
			break;
		}
		default:
			DrawTexFromTex(&m_BackArray[i]);
			break;
		}
	}
}

void C_BackgroundManager::Release()
{
	for(int i = 0; i < m_BackLayerNum; ++i)
	{
		m_BackArray[i].Release();
	}
}
