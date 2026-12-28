#include"GameStateManager.h"
#include "Event/Event.h"
#include "System/SaveData/GameProgress.h"
#include "SE/SE.h"
#include <fstream>
#include"Particle/ParticleManager.h"

C_GameStateManager::C_GameStateManager() :
	m_gameState(GameState::Title),
	m_pMap(nullptr),
	m_pPlayer(nullptr),
	m_pBlackTex(nullptr),
	m_bTransScene(false) {
}

void C_GameStateManager::Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_BossManager* a_pBossManager, C_UIManager* a_pUIManager, C_Camera* a_pCamera, C_BackgroundManager* a_pBack, EnemyManager* a_pEnemy, Event* a_pEvent)
{
	GameProgress::GetInstance().Init();
	m_renderTex.CreateRenderTarget(SCREEN_WIDTH, SCREEN_HEIGHT);

	m_pPlayer = a_pPlayer;
	m_pMap = a_pMap;
	m_pBossManager = a_pBossManager;
	m_pUIManager = a_pUIManager;
	m_pCamera = a_pCamera;
	m_pBack = a_pBack;
	m_pEnemy = a_pEnemy;
	m_pEvent = a_pEvent;

	m_spiralPos = { 0,0 };
	m_ren.scale = 1.0f;
	m_ren.scalePow = 0.0f;
	m_ren.angle = 0.0f;
	m_ren.anglePow = 0.0f;

	//for (int i = StageNum::stageSelect;i <= StageNum::Tutorial;++i)
	//{
	//	if (i == StageNum::Tutorial)
	//	{
	//		m_stageInfo[static_cast<StageNum>(i)].unlock = true;
	//		m_stageInfo[static_cast<StageNum>(i)].clear = false;
	//		continue;
	//	}
	//	m_stageInfo[static_cast<StageNum>(i)].unlock = false;
	//	m_stageInfo[static_cast<StageNum>(i)].clear = false;
	//}

	//全部解放、クリア
	for (int i = StageNum::stageSelect;i <= StageNum::Tutorial;++i)
	{
		m_stageInfo[static_cast<StageNum>(i)].unlock = true;
		SetClearStage(static_cast<StageNum>(i), i != StageNum::Tutorial);
	}

	for (int i = MapChip::boss1TriggerPoint;i <= MapChip::boss12TriggerPoint;++i)
	{
		m_spawnBossTrigger[static_cast<MapChip>(i)].trigger = false;
		m_spawnBossTrigger[static_cast<MapChip>(i)].spawn = false;
	}
	for (int i = MapChip::boss1SpawnPoint;i <= MapChip::boss12SpawnPoint;++i)
	{
		m_spawnBoss[static_cast<MapChip>(i)] = static_cast<BossNumber>(i - 500);
	}
}

void C_GameStateManager::Draw()
{
	switch (m_gameState)
	{
	case GameState::Title:
		// タイトルの描画・入力は UIManager 内の TitleUI が担当する。
		break;
		//case GameState::Select:
		//	break;
		//case GameState::Game:
		//	break;
		//case GameState::Result:
		//	break;
	default:
		break;
	}
}

void C_GameStateManager::SceneTransDraw()
{

	Math::Vector2 centorPos = { 0,0 };

	if (m_bTransScene || m_sceneTransCnt > 0)
	{
		DynamicDraw2D();
		D3D.SetBackBuffer();
		for (float y = 0.0f; y < 720.0f; y += tileHeight)
		{
			for (float x = 0.0f; x < 1280.0f; x += tileWidth)
			{
				//渦の中心座標
				Math::Vector2 diff = m_spiralPos - centorPos;
				Math::Vector2 spiralCentorPos = centorPos + diff;
				//タイルの中心座標
				Math::Vector2 tilePos = { LEFT_EDGE + x + tileWidth / 2.0f,
										   TOP_EDGE - y - tileHeight / 2.0f };

				Math::Vector2 vector = tilePos - spiralCentorPos;


				float dist = sqrt(pow(vector.x, 2.0f) + pow(vector.y, 2.0f));
				float rad = DirectX::XMConvertToRadians(m_ren.angle * (dist * 0.02f));
				//回転行列でタイルごとに回転させる
				float convertX = vector.x * cos(rad) - vector.y * sin(rad);
				float convertY = vector.x * sin(rad) + vector.y * cos(rad);

				m_ren.sMat = Math::Matrix::CreateScale(1.0f * m_ren.scale, 1.0f * m_ren.scale, 0.0f);
				m_ren.rMat = Math::Matrix::CreateRotationZ(rad);
				m_ren.tMat = Math::Matrix::CreateTranslation(spiralCentorPos.x + convertX, spiralCentorPos.y + convertY, 0.0f);
				m_ren.mat = m_ren.sMat * m_ren.rMat * m_ren.tMat;

				SHADER.m_spriteShader.SetMatrix(m_ren.mat);
				SHADER.m_spriteShader.DrawTex(&m_renderTex, Math::Rectangle(x, y, tileWidth, tileHeight), 1.0f);
			}
		}
	}

	SHADER.m_spriteShader.SetMatrix(Math::Matrix::CreateTranslation(0, 0, 0));
	SHADER.m_spriteShader.DrawTex(m_pBlackTex, Math::Rectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), m_alpha);

}

bool C_GameStateManager::GetTransScene()
{
	bool transState = false;
	if (m_transState != TransInfo::NotTrans || isSceneCamera)transState = true;
	return transState;
}

void C_GameStateManager::UpdateCameraZoom()
{

	switch (sceneCamera)
	{
	case SceneCamera::normalScene:
		//m_pPlayer->SelectCameraTarget();
		//m_pCamera->Zoom(1.0f);
		break;
	case SceneCamera::appearBoss:
		isSceneCamera = true;
		m_pCamera->SelectTarget(&spawnBossPos);
		if (m_pCamera->GetZoomSize() >= 1.7f)
		{
			m_pCamera->Zoom(ZoomMode::TimeMode, 0.7f, 90);
			SetSceneCamera(SceneCamera::bossBattle);
			m_pPlayer->SelectCameraTarget();
		}
		break;
	case SceneCamera::bossBattle:
		//m_pPlayer->SelectCameraTarget();
		if (m_pCamera->GetZoomSize() <= 0.7f)isSceneCamera = false;
		break;
	default:
		break;
	}
}

void C_GameStateManager::Update()
{
	// デバッグ用
	// T : タイトル
	// R : セレクトステージ
	// 1 : テストステージ
	DebugKey();

	UpdateState();
	UpdateSceneTrans();
	if (m_gameState == GameState::Game)
	{
		GameProgress::GetInstance().RememberStage(m_pMap->GetStageNum());
		UpdateCameraZoom();
	}
}

void C_GameStateManager::SceneTransEffect()
{
	switch (m_transState)
	{
	case TransInfo::Close:
		if (m_bTransScene && m_sceneTransCnt <= SCENETRANS_TIME)
		{
			m_spiralPos = m_pPlayer->GetPos() - m_pCamera->GetPos();
			m_ren.scalePow += 0.05f;
			m_ren.anglePow += 0.05f;
			m_sceneTransCnt++;
			m_pCamera->Zoom(ZoomMode::TimeMode, 3.0f, 25);
		}

		m_alpha = m_sceneTransCnt / SCENETRANS_TIME;
		break;
	case TransInfo::Open:
		if (!m_bTransScene)
		{
			if (m_loadCnt < LOAD_TIME)m_loadCnt++;

			if (m_sceneTransCnt > 0 && m_loadCnt >= LOAD_TIME)
			{
				m_ren.scalePow -= 0.005f;
				m_ren.anglePow -= 0.06f;
				m_sceneTransCnt--;
				m_pCamera->Zoom(ZoomMode::TimeMode, 1.0f, 15);
			}
		}

		m_alpha = m_sceneTransCnt / SCENETRANS_TIME;
		break;
	case TransInfo::NotTrans:
		break;
	default:
		break;
	}

	m_ren.scale += m_ren.scalePow;
	m_ren.angle += m_ren.anglePow;

	if (m_ren.angle >= 100)
	{
		m_ren.angle = 100;
		m_ren.anglePow = 0;
	}
	if (m_ren.angle <= 0)
	{
		m_ren.angle = 0;
		m_ren.anglePow = 0;
	}

	if (m_ren.scale >= 10)
	{
		m_ren.scale = 10;
		m_ren.scalePow = 0;
	}
	if (m_ren.scale <= 1)
	{
		m_ren.scale = 1;
		m_ren.scalePow = 0;
	}

	if (m_loadCnt >= LOAD_TIME)m_loadCnt = LOAD_TIME;
	if (m_sceneTransCnt >= SCENETRANS_TIME)m_sceneTransCnt = SCENETRANS_TIME;
	if (m_sceneTransCnt < 0)m_sceneTransCnt = 0;
	if (m_alpha >= 1.0f)m_alpha = 1.0f;
	if (m_alpha < 0.0f)m_alpha = 0.0f;
}

void C_GameStateManager::DefeatBoss()
{
	//ボス撃破判定
	if (!GetClearStage(static_cast<StageNum>(m_pMap->GetStageNum())))
	{
		for (int i = 0; i < m_pBossManager->GetBossCount(); i++)
		{
			auto* boss = m_pBossManager->GetBoss(i);

			if (boss && !boss->GetAlive() && boss->GetHp() <= 0 && boss->IsMainBoss())
			{
				SetClearStage(static_cast<StageNum>(m_pMap->GetStageNum()), true);
				if (m_pMap->GetStageNum() == StageNum::stage4)return;
				SetUnlockStage(static_cast<StageNum>(m_pMap->GetStageNum() + 1), true);
			}
		}
	}
}


void C_GameStateManager::UpdateSceneTrans()
{
	SceneTransEffect();

	switch (m_transState)
	{
	case TransInfo::NotTrans:
		break;
	case TransInfo::Close:
		if (m_sceneTransCnt >= SCENETRANS_TIME && m_bTransScene)
		{
			m_pMap->SetStageNum(m_nextStage);
			m_pMap->Load();
			m_pMap->Create();
			m_pPlayer->SetPos(0, 0);
			PlaceOnGroundPlayer();
			if (m_nextStage == StageNum::Tutorial) PlaceTutorialPlayer();
			if (m_nextStage == StageNum::stageSelect) m_pBossManager->AddBoss(0);
			m_bTransScene = false;
			m_transState = TransInfo::Open;

			if (m_nextStage == StageNum::stageSelect)m_gameState = GameState::Select;
			else m_gameState = GameState::Game;

			//入るたびにクリアリセット
			if (m_nextStage == StageNum::stage1)SetClearStage(StageNum::stage1, false);
			if (m_nextStage == StageNum::stage2)SetClearStage(StageNum::stage2, false);
			if (m_nextStage == StageNum::stage3)SetClearStage(StageNum::stage3, false);
			if (m_nextStage == StageNum::stage4)SetClearStage(StageNum::stage4, false);

			for (int i = MapChip::boss1TriggerPoint;i <= MapChip::boss12TriggerPoint;++i)
			{
				m_spawnBossTrigger[static_cast<MapChip>(i)].trigger = false;
				m_spawnBossTrigger[static_cast<MapChip>(i)].spawn = false;
			}

			m_pPlayer->ResetGearStage();
			PARTICLE.RebuildPortal();
		}
		break;
	case TransInfo::Open:
		if (m_sceneTransCnt <= 0 && !m_bTransScene)
		{
			m_transState = TransInfo::NotTrans;
		}
		break;
	default:
		break;
	}
}

void C_GameStateManager::UpdateState()
{
	switch (m_gameState)
	{
	case GameState::Title:
		if (m_pUIManager != nullptr)
		{
			const auto action = m_pUIManager->ConsumeTitleAction();
			auto& progress = GameProgress::GetInstance();
			if (action == TitleUI::Action::Start)
			{
				if (EnterFromTitle(StageNum::Tutorial)) progress.RememberStage(StageNum::Tutorial);
			}
			else if (action == TitleUI::Action::Load)
			{
				if (!progress.Load() || !progress.CanContinue() || !EnterFromTitle(progress.GetData().lastStage))
					m_pUIManager->ShowTitleMessage("SAVE DATA COULD NOT BE LOADED");
				else { SE.SetBgmVolume(progress.GetData().bgmVolume); SE.SetSeVolume(progress.GetData().seVolume); }
			}
		}
		break;
	case GameState::Select:
		StageTrans();
		break;
	case GameState::Game:
		// 敵の読み込み前の空リストを全滅と誤判定しない。
		if (m_pMap->GetStageNum() == StageNum::Tutorial && !GetClearStage(StageNum::Tutorial)
			&& m_pEnemy != nullptr && m_pEnemy->GetStage() == StageNum::Tutorial
			&& m_pEnemy->GetSpawnCount() > 0 && m_pEnemy->GetAliveCount() == 0)
		{
			// 既存の出口ポータルはクリアフラグで描画・転送を開始する。
			SetClearStage(StageNum::Tutorial, true);
			SetUnlockStage(StageNum::stage1, true);
		}

		SpawnBossTrigger();

		SpawnBoss();

		DefeatBoss();

		StageTrans();
		break;
	case GameState::Result:
		m_pMap->SetStageNum(StageNum::stageSelect);
		m_pMap->Load();
		m_pMap->Create();

		PlaceOnGroundPlayer();

		m_gameState = GameState::Select;
		m_pPlayer->ResetGearStage();
		PARTICLE.RebuildPortal();
		break;
	default:
		break;
	}
}

void C_GameStateManager::DynamicDraw2D()
{
	m_renderTex.ClearRenerTarget(Math::Color(0, 0, 0, 1));
	m_renderTex.SetRenderTarget();
	m_pBack->Draw(static_cast<GameState>(m_gameState));
	m_pMap->Draw();
	m_pEnemy->Draw();
	if (m_gameState == GameState::Game && m_pEvent != nullptr) m_pEvent->DrawWorld();
	m_pPlayer->Draw();
	//m_pBossManager->Draw();
	m_pUIManager->Draw();
}

void C_GameStateManager::StageTrans()
{
	bool inGame = m_gameState == GameState::Game;
	bool inSelect = m_gameState == GameState::Select;

	float nearestGateDist = pow(60.0f, 2);
	StageNum nearestGate{};
	bool foundGate = false;

	for (int h = 0;h < m_pMap->GetIdxMaxMin().second;h++)
	{
		for (int w = 0;w < m_pMap->GetIdxMaxMin().first;w++)
		{
			switch (m_pMap->GetData(h, w))
			{
			case MapChip::gate1:
				SearchNearGate(h, w, StageNum::stage1, nearestGateDist, nearestGate, foundGate);
				break;
			case MapChip::gate2:
				SearchNearGate(h, w, StageNum::stage2, nearestGateDist, nearestGate, foundGate);
				break;
			case MapChip::gate3:
				SearchNearGate(h, w, StageNum::stage3, nearestGateDist, nearestGate, foundGate);
				break;
			case MapChip::gate4:
				SearchNearGate(h, w, StageNum::stage4, nearestGateDist, nearestGate, foundGate);
				break;
			case MapChip::gateTutorial:
				SearchNearGate(h, w, StageNum::Tutorial, nearestGateDist, nearestGate, foundGate);
				break;
			case MapChip::exitGate:
				if (m_pMap->GetStageNum() == StageNum::Tutorial && !GetClearStage(StageNum::Tutorial)) break;
				SearchNearGate(h, w, StageNum::stageSelect, nearestGateDist, nearestGate, foundGate);
				break;
			default:
				break;
			}
		}
	}

	if (foundGate && GetAsyncKeyState('F') & 0x8000 && m_transState == TransInfo::NotTrans)
	{
		m_pBossManager->ClearBosses();
		m_nextStage = nearestGate;
		//セレクトならプレイヤーに一番近い解放されているステージに入る
		if (inSelect)
		{
			for (auto& stage : m_stageInfo)
			{
				if (stage.first == m_nextStage)
				{
					if (stage.second.unlock == false)return;
				}
			}
			//m_pBossManager->AddBoss(m_nextStage == StageNum::Tutorial ? 0 : 1);
			//m_pBossManager->AddBoss(2);
			//m_pBossManager->AddBoss(4);
			//m_pBossManager->AddBoss(5);
			//m_pBossManager->AddBoss(6);
		}
		//ゲームでクリアしていたらセレクトに戻る
		if (inGame)
		{
			for (auto& stage : m_stageInfo)
			{
				if (stage.first == m_pMap->GetStageNum())
				{
					if (stage.second.clear == false)return;
					m_nextStage = StageNum::stageSelect;
				}
			}
		}

		m_bTransScene = true;
		m_loadCnt = 0;
		m_sceneTransCnt = 0;
		m_transState = TransInfo::Close;
	}
}

void C_GameStateManager::SearchNearGate(int h, int w, StageNum stage, float& nearestGateDist, StageNum& nearestGate, bool& foundGate)
{
	float x, y, ToGateDist = 0;

	x = m_pPlayer->GetPos().x - m_pMap->GetPosition(h, w).x;
	y = m_pPlayer->GetPos().y - m_pMap->GetPosition(h, w).y;

	ToGateDist = pow(x, 2) + pow(y, 2);

	if (ToGateDist < nearestGateDist)
	{
		nearestGateDist = ToGateDist;
		nearestGate = stage;
		foundGate = true;
	}
}

void C_GameStateManager::DebugKey()
{
	if (GetAsyncKeyState('T') & 0x8000)
	{
		m_transState = TransInfo::NotTrans;
		m_bTransScene = false;
		m_alpha = 0;
		m_gameState = GameState::Title;
		m_pMap->SetStageNum(StageNum::stageSelect);
		m_pMap->Load();
		m_pMap->Create();
		PlaceOnGroundPlayer();
		m_pBossManager->ClearBosses();
	}
	// リザルト画面
	// そのままセレクトステージへ
	if (GetAsyncKeyState('R') & 0x8000)
	{
		m_pPlayer->SetPos(0, 0);
		m_pPlayer->SetHP(m_pPlayer->GetMAXHP());
		m_pPlayer->SetAFlg(true);
		m_bTransScene = false;
		m_transState = TransInfo::NotTrans;

		m_ren.scale = 1.0f;
		m_pCamera->Zoom(1.0f);
		m_ren.scalePow = 0.0f;
		m_ren.angle = 0.0f;
		m_ren.anglePow = 0.0f;
		m_loadCnt = 0.0f;

		m_alpha = 0.0f;
		m_sceneTransCnt = 0;
		if (m_gameState == GameState::Game)
		{
			m_gameState = GameState::Result;
		}
		m_pBossManager->ClearBosses();
	}
	//	テストステージ
	if (GetAsyncKeyState('1') & 0x8000)
	{
		if (m_gameState != GameState::Game || m_pMap->GetStageNum() != StageNum::Test)
		{
			m_pPlayer->SetPos(0, 0);
			m_pMap->SetStageNum(StageNum::Test);
			m_pMap->Load();
			m_pMap->Create();

			PlaceOnGroundPlayer();

			m_pBossManager->AddBoss(BossNum);

			m_pPlayer->ResetGearStage();
			PARTICLE.RebuildPortal();

			SetGameState(GameState::Game);
		}
	}
	if (GetAsyncKeyState(VK_F1) & 0x8000)SetUnlockStage(StageNum::stage1, (!GetUnlockStage(StageNum::stage1)));
	if (GetAsyncKeyState(VK_F2) & 0x8000)SetUnlockStage(StageNum::stage2, (!GetUnlockStage(StageNum::stage2)));
}

bool C_GameStateManager::EnterFromTitle(int stage)
{
	if (stage != 0 && stage != 1 && stage != 2 && stage != 10 && stage != StageNum::Tutorial) return false;
	std::ifstream stageFile("Src/Map/MapData/Stage" + std::to_string(stage) + ".csv");
	if (!stageFile) return false;
	m_pBossManager->AddBoss(0);
	m_pEnemy->Update(nullptr, false);
	m_pMap->SetStageNum(stage); m_pMap->Load(); m_pMap->Create();
	m_pPlayer->SetAFlg(true); m_pPlayer->SetHP(m_pPlayer->GetMAXHP());
	m_pPlayer->SetPos(0, 0); m_pPlayer->SetMove(0, 0);
	m_pPlayer->SetSkillMoveX(0); m_pPlayer->SetSkillMoveY(0);
	m_pUIManager->CloseDialogue();
	m_bTransScene = false; m_sceneTransCnt = 0; m_loadCnt = 0; m_alpha = 0;
	m_gameState = stage == StageNum::stageSelect ? GameState::Select : GameState::Game;
	if (m_gameState == GameState::Game) m_pBossManager->AddBoss(stage == StageNum::Tutorial || stage == StageNum::Test ? 0 : stage);
	if (stage == StageNum::Tutorial) PlaceTutorialPlayer();
	if (stage == StageNum::stage1)
		SetClearStage(StageNum::stage1, false);
	m_transState = TransInfo::NotTrans;
	m_pPlayer->ResetGearStage();
	PARTICLE.RebuildPortal();
	m_pPlayer->SelectCameraTarget();
	return true;
}

void C_GameStateManager::PlaceTutorialPlayer()
{
	// ゲートとロードのどちらから入っても、今回の全滅まで出口を閉じる。
	SetClearStage(StageNum::Tutorial, false);
	// チュートリアルでは落下させず、床の上に配置する。
	PlaceOnGroundPlayer();
}

void C_GameStateManager::PlaceOnGroundPlayer()
{
	m_pPlayer->SetMove(0.0f, 0.0f);
	const int column = m_pMap->GetIndex(0.0f, 0.0f).first;
	for (int row = 0; row < m_pMap->GetHeight(); ++row)
	{
		if (!m_pMap->GetCollisionFlg(row, column)) continue;
		const float floor = m_pMap->GetPosition(row, column).y + CHIP_RADIUS;
		m_pPlayer->SetPos(0.0f, floor - m_pPlayer->GetRect().bottom);
		break;
	}
}


void C_GameStateManager::GetStageGUI()
{

	//return;

	ImGui::SetNextWindowPos(ImVec2(800, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(230, 260), ImGuiSetCond_Once);
	if (ImGui::Begin(u8"stageinfo"))
	{
		if (ImGui::Button(u8"tr clear"))SetClearStage(StageNum::Tutorial, (!GetClearStage(StageNum::Tutorial)));
		ImGui::SameLine();
		ImGui::Text(u8"tr %s", (GetClearStage(StageNum::Tutorial) ? "cleared" : "not cleared"));
		if (ImGui::Button(u8"s1 clear"))SetClearStage(StageNum::stage1, (!GetClearStage(StageNum::stage1)));
		ImGui::SameLine();
		ImGui::Text(u8"stage1 %s", (GetClearStage(StageNum::stage1) ? "cleared" : "not cleared"));
		if (ImGui::Button(u8"s2 clear"))SetClearStage(StageNum::stage2, (!GetClearStage(StageNum::stage2)));
		ImGui::SameLine();
		ImGui::Text(u8"stage2 %s", (GetClearStage(StageNum::stage2) ? "cleared" : "not cleared"));
		if (ImGui::Button(u8"s3 clear"))SetClearStage(StageNum::stage3, (!GetClearStage(StageNum::stage3)));
		ImGui::SameLine();
		ImGui::Text(u8"stage3 %s", (GetClearStage(StageNum::stage3) ? "cleared" : "not cleared"));
		if (ImGui::Button(u8"s4 clear"))SetClearStage(StageNum::stage4, (!GetClearStage(StageNum::stage4)));
		ImGui::SameLine();
		ImGui::Text(u8"stage4 %s", (GetClearStage(StageNum::stage4) ? "cleared" : "not cleared"));

		if (ImGui::Button(u8"tr unlock"))SetUnlockStage(StageNum::Tutorial, (!GetUnlockStage(StageNum::Tutorial)));
		ImGui::SameLine();
		ImGui::Text(u8"tr %s", (GetUnlockStage(StageNum::Tutorial) ? "Unlocked" : "not Unlocked"));
		if (ImGui::Button(u8"s1 unlock"))SetUnlockStage(StageNum::stage1, (!GetUnlockStage(StageNum::stage1)));
		ImGui::SameLine();
		ImGui::Text(u8"stage1 %s", (GetUnlockStage(StageNum::stage1) ? "Unlocked" : "not Unlocked"));
		if (ImGui::Button(u8"s2 unlock"))SetUnlockStage(StageNum::stage2, (!GetUnlockStage(StageNum::stage2)));
		ImGui::SameLine();
		ImGui::Text(u8"stage2 %s", (GetUnlockStage(StageNum::stage2) ? "Unlocked" : "not Unlocked"));
		if (ImGui::Button(u8"s3 unlock"))SetUnlockStage(StageNum::stage3, (!GetUnlockStage(StageNum::stage3)));
		ImGui::SameLine();
		ImGui::Text(u8"stage3 %s", (GetUnlockStage(StageNum::stage3) ? "Unlocked" : "not Unlocked"));
		if (ImGui::Button(u8"s4 unlock"))SetUnlockStage(StageNum::stage4, (!GetUnlockStage(StageNum::stage4)));
		ImGui::SameLine();
		ImGui::Text(u8"stage4 %s", (GetUnlockStage(StageNum::stage4) ? "Unlocked" : "not Unlocked"));
	}
	ImGui::End();
}

void C_GameStateManager::TestAddBoss()
{
	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(220, 260), ImGuiSetCond_Once);
	if (ImGui::Begin("Boss Test"))
	{
		const int bossIds[] = { 1, 2, 4, 5, 6, 7, 8, 9 };
		bool validSelection = false;
		for (int id : bossIds)
		{
			if (ImGui::RadioButton((u8"ボス " + std::to_string(id)).c_str(), BossNum == id))
				BossNum = id;
			if (BossNum == id) validSelection = true;
		}

		if (!validSelection) BossNum = 1;
		ImGui::Separator();
		ImGui::Text(u8"選んだボスの番号%d", BossNum);
		ImGui::TextWrapped(u8"１：でテストステージ");
		const bool inTest = m_gameState == GameState::Game
			&& m_pMap->GetStageNum() == StageNum::Test;
		if (inTest)
		{
			ImGui::Text(u8"ボス数: %d", m_pBossManager->GetBossCount());
			if (ImGui::Button(u8"選んだボス追加"))
				m_pBossManager->AddBoss(BossNum);
			if (ImGui::Button(u8"ボス消去"))
				m_pBossManager->ClearBosses();
		}
	}
	ImGui::End();
}

void C_GameStateManager::SpawnBossTrigger()
{
	for (const auto& triggerPoint : m_pMap->GetTriggerPoint())
	{
		const auto itr = m_spawnBossTrigger.find(static_cast<MapChip>(triggerPoint.chip));

		if (itr == m_spawnBossTrigger.end())continue;
		if (itr->second.trigger)continue;
		else itr->second.trigger = SearchTrigger(triggerPoint.row, triggerPoint.column);
	}
}

void C_GameStateManager::SpawnBoss()
{
	for (const auto& spawnPoint : m_pMap->GetSpawnPoint())
	{
		const auto bossItr = m_spawnBoss.find(spawnPoint.chip);
		if (bossItr == m_spawnBoss.end())continue;

		const auto stateItr = m_spawnBossTrigger.find(static_cast<MapChip>(MapChip::boss1TriggerPoint + (bossItr->second - 1)));
		if (stateItr == m_spawnBossTrigger.end())continue;

		if (stateItr->second.trigger && !stateItr->second.spawn)
		{
			m_pBossManager->AddBoss(bossItr->second, m_pMap->GetPosition(spawnPoint.row, spawnPoint.column));
			spawnBossPos = m_pMap->GetPosition(spawnPoint.row, spawnPoint.column);
			SetSceneCamera(SceneCamera::appearBoss);
			m_pCamera->Zoom(ZoomMode::TimeMode, 1.7f, 90);
			stateItr->second.spawn = true;
		}
	}
}

bool C_GameStateManager::SearchTrigger(int h, int w)
{
	Math::Vector2 triggerPos = m_pMap->GetPosition(h, w);
	float x = triggerPos.x - m_pPlayer->GetPos().x;
	float y = triggerPos.y - m_pPlayer->GetPos().y;
	float diff = sqrt(x * x + y * y);

	if (diff < m_pPlayer->GetRadius() + CHIP_RADIUS)return true;
	else return false;
}
