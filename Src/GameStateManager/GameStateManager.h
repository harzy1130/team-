#pragma once
#include"Constants/Constants.h"
#include"Map/Map.h"
#include"Player/PlayerBase.h"
#include"Boss/BossManager.h"
#include"Map/BackgroundManager.h"
#include"UI/UIManager.h"
#include "Camera/Camera.h"
#include "Enemy/EnemyManager.h"
#include <algorithm>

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

	void Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_BossManager* a_pBossManager, C_UIManager* a_pUIManager, C_Camera* a_pCamera, C_BackgroundManager* a_pBack, EnemyManager* a_pEnemy, Event* a_pEvent);
	void Update();
	void Draw();
	void SceneTransDraw();

	void SetTexture(KdTexture* a_pBlackTex) { m_pBlackTex = a_pBlackTex; }
	void SetGameState(int a_gameState) { m_gameState = a_gameState; }

	void SetClearStage(StageNum a_stage, bool a_clearFlg) { m_stageInfo[a_stage].clear = a_clearFlg; }
	void SetUnlockStage(StageNum a_stage, bool a_unlockFlg) { m_stageInfo[a_stage].unlock = a_unlockFlg; }
	bool GetClearStage(StageNum a_stage) { return m_stageInfo[a_stage].clear; }
	bool GetUnlockStage(StageNum a_stage) { return m_stageInfo[a_stage].unlock; }
	const std::map<StageNum, S_StageProgress> GetGateInfo() { return m_stageInfo; }

	int GetGameState() { return m_gameState; }
	bool GetTransScene();

	void UpdateCameraZoom();

	SceneCamera GetSceneCamera() { return sceneCamera; }
	void SetSceneCamera(SceneCamera a_sceneCamera) { sceneCamera = a_sceneCamera; }

	//提出時消す*****************************************************
	void GetStageGUI();
	void TestAddBoss();
	//提出時消す*****************************************************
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

	std::map<StageNum, S_StageProgress> m_stageInfo;

	std::map<MapChip, S_TriggerState> m_spawnBossTrigger;
	std::map<MapChip, BossNumber> m_spawnBoss;

	SceneCamera sceneCamera = SceneCamera::normalScene;
	Math::Vector2 spawnBossPos = { 0,0 };
	bool isSceneCamera = false;

	KdTexture* m_pBlackTex;
	StageNum m_nextStage{};
	TransInfo m_transState = TransInfo::NotTrans;
	int m_gameState;
	float m_alpha = 0.0f;
	float m_sceneTransCnt = 0;
	float m_loadCnt = 0;
	bool m_bTransScene = false;

	void SceneTransEffect();

	void SpawnBoss();
	void SpawnBossTrigger();
	bool SearchTrigger(int h, int w);
	void DefeatBoss();

	void UpdateSceneTrans();
	void UpdateState();
	void PlaceTutorialPlayer();
	void PlaceOnGroundPlayer();
	bool EnterFromTitle(int stage);
	void DynamicDraw2D();

	void StageTrans();
	void SearchNearGate(int h, int w, StageNum stage, float& nearestGateDist, StageNum& nearestGate, bool& foundGate);
	Math::Vector2 GetGatePos();

	//提出時消す*****************************************************
	void DebugKey();
	int BossNum = 0;
	//提出時消す*****************************************************

};