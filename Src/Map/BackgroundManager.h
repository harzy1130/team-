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
	void Draw(GameState a_gameState);
	void DrawOverLayer(GameState a_gameState);
	void Release();

private:
	//引数にレイヤーのスクロールの重みを与えると戻り値にSCREEN_WIDTHの倍数でスクロールXのリセットポイントを返す
	float GetScrollXResetPoint(float a_weight,float a_width);
	
	static const int m_skyTexNum = 10;
	KdTexture* m_sky[m_skyTexNum];
	Math::Vector2 m_skyPos;
	int m_skyAnimationFrame = 0;
	float m_skyAnimationWait = 0;

	static const int m_cloudTexNum = 4;
	KdTexture* m_cloud[m_cloudTexNum];
	Math::Vector2 m_cloudPos[m_cloudTexNum];

	static const int m_backLayerNum = 8;
	KdTexture* m_backGrounds[m_backLayerNum];
	Math::Vector2 m_backGroundsPos[m_backLayerNum];
	float m_backGroundsScrollWeight[m_backLayerNum];
	float m_backGroundsScrollX[m_backLayerNum];
	float m_backGroundWidth[m_backLayerNum];
	
	static const int m_stageSelectsLayerNum = 2;
	KdTexture* m_stageSelects[m_stageSelectsLayerNum];
	float m_stageSelectsScroll[m_stageSelectsLayerNum];
	float m_stageSelectsScrollWeight[m_stageSelectsLayerNum];
	float m_stageSelectsScrollX[m_stageSelectsLayerNum];

	static const int m_stageSelectsOverLayerNum = 1;
	KdTexture* m_stageSelectsOverLayer[m_stageSelectsOverLayerNum];
	float m_stageSelectsOverLayerScroll[m_stageSelectsOverLayerNum];
	float m_stageSelectsOverLayerScrollWeight[m_stageSelectsOverLayerNum];
	float m_stageSelectsOverLayerScrollX[m_stageSelectsOverLayerNum];
	bool m_dbg = false;

	C_Camera* m_pCamera = nullptr;
	C_Map* m_pMap = nullptr;
};