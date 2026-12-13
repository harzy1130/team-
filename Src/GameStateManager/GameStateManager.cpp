#include"GameStateManager.h"
#include "Event/Event.h"

C_GameStateManager::C_GameStateManager() :
	m_gameState(GameState::Title),
	m_pMap(nullptr),
	m_pPlayer(nullptr),
	m_pBlackTex(nullptr),
	m_bTransScene(false) {
}

void C_GameStateManager::Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_BossManager* a_pBossManager, C_UIManager* a_pUIManager, C_Camera* a_pCamera, C_BackgroundManager* a_pBack, EnemyManager* a_pEnemy, Event* a_pEvent)
{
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
}

void C_GameStateManager::Draw()
{
	switch (m_gameState)
	{
	case GameState::Title:
		SHADER.m_spriteShader.DrawString(-200, 0, "Enter:選択ステージ\n1:テストステージ", Math::Vector4(0, 1, 1, 1));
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
	DynamicDraw2D();
	D3D.SetBackBuffer();

	Math::Vector2 centorPos = { 0,0 };

	if (m_bTransScene || m_sceneTransCnt > 0)
	{
		for (float y = 0.0f; y < 720.0f; y += tileHeight)
		{
			for (float x = 0.0f; x < 1280.0f; x += tileWidth)
			{
				//渦の中心座標
				Math::Vector2 diff = m_spiralPos - centorPos;
				Math::Vector2 spiralCentorPos = centorPos + diff;
				//タイルの中心座標
				Math::Vector2 tilePos = { -640.0f + x + tileWidth / 2.0f,
										   360.0f - y - tileHeight / 2.0f };

				Math::Vector2 vector = tilePos - spiralCentorPos;


				float dist = sqrt(pow(vector.x, 2.0f) + pow(vector.y, 2.0f));
				float rad = DirectX::XMConvertToRadians(m_ren.angle * (dist * 0.02f));

				float convertX = vector.x * cos(rad) - vector.y * sin(rad);
				float convertY = vector.x * sin(rad) + vector.y * cos(rad);

				m_ren.sMat = Math::Matrix::CreateScale(1.0f * m_ren.scale, 1.0f * m_ren.scale, 0.0f);
				m_ren.rMat = Math::Matrix::CreateRotationZ(rad);
				m_ren.tMat = Math::Matrix::CreateTranslation(spiralCentorPos.x + convertX, spiralCentorPos.y + convertY, 0.0f);
				//back.mat = back.rMat * back.tMat;
				m_ren.mat = m_ren.sMat * m_ren.rMat * m_ren.tMat;

				SHADER.m_spriteShader.SetMatrix(m_ren.mat);
				SHADER.m_spriteShader.DrawTex(&m_renderTex, Math::Rectangle(x, y, tileWidth, tileHeight), 1.0f);
			}
		}
	}

	SHADER.m_spriteShader.SetMatrix(Math::Matrix::CreateTranslation(0, 0, 0));
	SHADER.m_spriteShader.DrawTex(m_pBlackTex, Math::Rectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), m_alpha);

}

void C_GameStateManager::SetTexture(KdTexture* a_pBlackTex)
{
	m_pBlackTex = a_pBlackTex;
}

bool C_GameStateManager::GetTransScene()
{
	bool transScene = false;

	if (m_sceneTransCnt == 0)transScene = true;
	return transScene;
}

void C_GameStateManager::Update()
{
	//============================================================
	// デバッグ用
	// T : タイトル
	// R : セレクトステージ
	// 1 : テストステージ
	DebugKey();

	UpdateState();
	UpdateSceneTrans();
}

void C_GameStateManager::UpdateSceneTrans()
{
	switch (m_gameState)
	{
	case GameState::Select:
		if (m_bTransScene && m_sceneTransCnt <= SCENETRANS_TIME)
		{
			m_spiralPos = m_pPlayer->GetPos() - m_pCamera->GetPos();
			m_ren.scalePow += 0.05f;
			m_ren.anglePow += 0.05f;
			m_sceneTransCnt++;
		}
		m_alpha = m_sceneTransCnt / SCENETRANS_TIME;

		break;
	case GameState::Game:
		if (!m_bTransScene)
		{
			if (m_loadCnt < LOAD_TIME)m_loadCnt++;

			if (m_sceneTransCnt > 0 && m_loadCnt >= LOAD_TIME)
			{
				m_ren.scalePow -= 0.05f;
				m_ren.anglePow -= 0.5f;
				m_sceneTransCnt--;
			}
		}

		m_alpha = m_sceneTransCnt / SCENETRANS_TIME;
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

void C_GameStateManager::UpdateState()
{
	switch (m_gameState)
	{
	case GameState::Title:
		break;
	case GameState::Select:
		StageTrans();
		break;
	case GameState::Game:
		break;
	case GameState::Result:
		m_pMap->SetStageNum(StageNum::stageSelect);
		m_pMap->Load();
		m_pMap->Create();

		m_gameState = GameState::Select;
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
	//m_pUIManager->Draw();
}

void C_GameStateManager::StageTrans()
{
	float nearStageDist = pow(60.0f, 2);
	StageNum nearStage{};
	bool foundStage = false;

	for (int h = 0;h < m_pMap->GetIdxMaxMin().second;h++)
	{
		for (int w = 0;w < m_pMap->GetIdxMaxMin().first;w++)
		{
			switch (m_pMap->GetData(h, w))
			{
			case MapChip::gate1:
				SearchNearStage(h, w, StageNum::stage1, nearStageDist, nearStage, foundStage);
				break;
			case MapChip::gate2:
				SearchNearStage(h, w, StageNum::stage2, nearStageDist, nearStage, foundStage);
				break;
			case MapChip::gateTutorial:
				SearchNearStage(h, w, StageNum::Tutorial, nearStageDist, nearStage, foundStage);
				break;
			default:
				break;
			}
		}
	}

	if (foundStage && !m_bTransScene && (GetAsyncKeyState('F') & 0x8000))
	{
		m_nextStage = nearStage;
		m_pBossManager->SetBoss(m_nextStage == StageNum::Tutorial ? 0 : m_nextStage);
		m_bTransScene = true;
		m_loadCnt = 0;
	}
	if (m_sceneTransCnt >= SCENETRANS_TIME && m_bTransScene)
	{
		m_pMap->SetStageNum(m_nextStage);
		m_pMap->Load();
		m_pMap->Create();

		m_pPlayer->SetPos(0, 0);
		if (m_nextStage == StageNum::Tutorial)
		{
			// チュートリアルでは落下させず、床の上に配置する。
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

		m_bTransScene = false;

		m_gameState = GameState::Game;
	}
}

void C_GameStateManager::SearchNearStage(int h, int w, StageNum stage, float& nearestStageDist, StageNum& nearestStage, bool& foundStage)
{
	float x, y, ToStageDist = 0;

	x = m_pPlayer->GetPos().x - m_pMap->GetPosition(h, w).x;
	y = m_pPlayer->GetPos().y - m_pMap->GetPosition(h, w).y;

	ToStageDist = pow(x, 2) + pow(y, 2);

	if (ToStageDist < nearestStageDist)
	{
		nearestStageDist = ToStageDist;
		nearestStage = stage;
		foundStage = true;
	}
}

//Math::Vector2 C_GameStateManager::GetGatePos()
//{
//		const auto underChip = m_pMap->GetIndex(a_pos.x + 32, a_pos.y - 92);
//		if (underChip.second < m_pMap->GetHeight() && underChip.first < m_pMap->GetWidth() && underChip.second >= 0 && underChip.first >= 0)
//		{
//			return m_pMap->GetData(underChip.second, underChip.first);
//		}
//	return Math::Vector2();
//}

void C_GameStateManager::DebugKey()
{
	if (GetAsyncKeyState('T') & 0x8000)
	{
		m_gameState = GameState::Title;
		m_pMap->SetStageNum(StageNum::stageSelect);
		m_pMap->Load();
		m_pMap->Create();
		m_pBossManager->SetBoss(0);
	}
	//ステージ選択画面
	if (GetAsyncKeyState(VK_RETURN) & 0x8000)
	{
		if (m_gameState == GameState::Title)
		{
			m_gameState = GameState::Select;
		}
	}
	// リザルト画面
	// そのままセレクトステージへ
	if (GetAsyncKeyState('R') & 0x8000)
	{
		m_pPlayer->SetPos(0, 0);
		m_pPlayer->SetHP(m_pPlayer->GetMAXHP());
		m_pPlayer->SetAFlg(true);
		m_bTransScene = false;
		m_alpha = 0.0f;
		m_sceneTransCnt = 0;
		if (m_gameState == GameState::Game)
		{
			m_gameState = GameState::Result;
		}
		m_pBossManager->SetBoss(0);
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

			SetGameState(GameState::Game);
		}
	}
}
