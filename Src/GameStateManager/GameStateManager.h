#pragma once
#include"Constants/Constants.h"
#include"Map/Map.h"
#include"Player/PlayerBase.h"
#include"Boss/BossManager.h"
#include"Map/BackgroundManager.h"
#include"UI/UIManager.h"
#include "Camera/Camera.h"
#include "Enemy/EnemyManager.h"

class C_Map;
class C_PlayerBase;
class C_BossManager;
class C_UIManager;
class C_BackgroundManager;
class C_Camera;
class EnemyManager;
class Event;

class C_GameStateManager
{
public:
	C_GameStateManager();
	~C_GameStateManager() {};

	void Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_BossManager* a_pBossManager, C_UIManager* a_pUIManager, C_Camera* a_pCamera, C_BackgroundManager* a_pBack, EnemyManager* a_pEnemy, Event* a_pEvent = nullptr);
	void Update();
	void Draw();
	void SceneTransDraw();

	void SetTexture(KdTexture* a_pBlackTex);
	void SetGameState(int a_gameState) { m_gameState = a_gameState; }

	int GetGameState() { return m_gameState; }
	bool GetTransScene();
private:
	C_Map* m_pMap;
	C_PlayerBase* m_pPlayer;
	C_BossManager* m_pBossManager;
	C_UIManager* m_pUIManager;
	C_Camera* m_pCamera;
	C_BackgroundManager* m_pBack;
	EnemyManager* m_pEnemy;
    Event* m_pEvent = nullptr;

	KdTexture m_renderTex;   //レンダーターゲット用
	S_RenderTarget m_ren;    //座標や行列計算に使う
	Math::Vector2 m_spiralPos;

	KdTexture* m_pBlackTex;
	StageNum m_nextStage{};
	int m_gameState;
	float m_alpha = 0.0f;
	float m_sceneTransCnt = 0;
	float m_loadCnt = 0;
	bool m_bTransScene = false;

	void UpdateSceneTrans();
	void UpdateState();
	void DynamicDraw2D();

	void StageTrans();
	void SearchNearStage(int h, int w, StageNum stage, float& nearestStageDist, StageNum& nearestStage, bool& foundStage);
	Math::Vector2 GetGatePos();

	void DebugKey();//********************:::提出時消す
};