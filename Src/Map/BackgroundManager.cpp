#include "BackgroundManager.h"

void C_BackgroundManager::Init(C_Camera* a_pCamera)
{
	m_pCamera = a_pCamera;
	std::string path = "Src/Map/Background/";
	m_backLayerTex1.Load(path + "Background1.png");
	m_backLayerTex2.Load(path + "Background2.png");
	m_backLayerTex3.Load(path + "Background3.png");
	m_backLayerTex4.Load(path + "Background4.png");
	m_backLayerTex5.Load(path + "Background5.png");
	m_backLayerTex6.Load(path + "Background6.png");
}

void C_BackgroundManager::Update()
{
	
}

void C_BackgroundManager::Draw()
{
	DrawTexFromTex(&m_backLayerTex1);
	DrawTexFromTex(&m_backLayerTex2);
	DrawTexFromTex(&m_backLayerTex3);
	DrawTexFromTex(&m_backLayerTex4);
	DrawTexFromTex(&m_backLayerTex5);
	DrawTexFromTex(&m_backLayerTex6);
}

void C_BackgroundManager::Release()
{
	m_backLayerTex1.Release();
	m_backLayerTex2.Release();
	m_backLayerTex3.Release();
	m_backLayerTex4.Release();
	m_backLayerTex5.Release();
	m_backLayerTex6.Release();
}
