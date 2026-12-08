#pragma once
#include "Camera/Camera.h"
#include "Map.h"
#include "Pch.h"

class C_Camera;
class C_Map;
class C_BackgroundManager
{
public:
	C_BackgroundManager() {};
	~C_BackgroundManager() {};
	void Init(C_Camera* a_pCamera, C_Map* a_pMap);
	void Update();
	void Draw();
	void Release();

private:
	KdTexture m_backLayerTex1;
	KdTexture m_backLayerTex2;
	KdTexture m_backLayerTex3;
	KdTexture m_backLayerTex4;
	KdTexture m_backLayerTex5;
	KdTexture m_backLayerTex6;

	static const int m_BackLayerNum = 12;
	KdTexture m_BackArray[m_BackLayerNum];
	C_Camera* m_pCamera = nullptr;
	C_Map* m_pMap = nullptr;
};