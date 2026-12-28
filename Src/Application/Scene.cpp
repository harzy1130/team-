#include "main.h"
#include "Scene.h"
#include "SE/SE.h"
#include "Particle/ParticleManager.h"

void Scene::Draw2D()
{
	const bool inGame = m_game.GetGameState() == GameState::Game;
	const bool inSelect = m_game.GetGameState() == GameState::Select;
	m_backgroundManager.Draw(static_cast<GameState>(m_game.GetGameState()));
	m_game.Draw();
	if (inSelect || inGame)
	{
		PARTICLE.BackDrawParticle();
		m_map.Draw();
		m_ui.DrawAoE();
		PARTICLE.MiddleDrawParticle();
		m_player.DrawBackLayer();
		if (inGame)
		{
			
			m_bossManager.Draw();
			m_enemies.Draw();
            m_event.Draw();
			m_enemies.DrawVision();
		}
		m_player.Draw();
		PARTICLE.FrontDrawParticle();
		m_backgroundManager.DrawOverLayer(static_cast<GameState>(m_game.GetGameState()));
		m_ui.Draw();
		m_armory.Draw();
		m_ui.ArmoryUIDraw();
	}
    if (m_game.GetGameState() == GameState::Title) m_ui.Draw();
	m_cursorDraw.Draw();
	m_game.SceneTransDraw();
}

void Scene::Update()
{
	const bool inGame   = m_game.GetGameState() == GameState::Game;
	const bool inSelect = m_game.GetGameState() == GameState::Select;
	const bool transScene = m_game.GetTransScene();

    const bool worldStep = UpdateSlowMotion();
    const auto previousPlayerPosition = m_player.GetPos();
	m_backgroundManager.Update();
	if (inSelect)m_armory.Update();
	if (inSelect || inGame)
	{
		m_ui.UpdateDialogueCamera();
		m_map.Update();
		if (!m_armory.GetArmoryOpen() && !transScene) {
			if (!m_bSlowMotion) {
				m_player.Update();
			}
			else if ((int)m_flame % 2 == 0)
			{
				m_player.Update();
			}
		}

		PARTICLE.Update();

	}
    // Dash 中も毎フレーム確認し、プレイヤーが動いて敵弾を横切った場合を検出する。
    if (inGame && (m_slowMotion.IsActive() || m_player.IsDashing()) && m_player.GetAFlg())
    {
        m_enemies.CheckRealtimePlayerHits(&m_player, previousPlayerPosition);
		for(int i = 0; i < m_bossManager.GetBossCount(); i++)
        {
            if (auto* boss = m_bossManager.GetBoss(i)) boss->CheckRealtimePlayerHits(previousPlayerPosition);
        }
    }
	if(!transScene)
	{
		if (worldStep && !m_bSlowMotion)
		{
			m_enemies.Update(m_player.GetAFlg() ? &m_player : nullptr, inGame);
			m_bossManager.Update();
		}
		else if (worldStep && (int)m_flame % 2 == 0)
		{
			m_enemies.Update(m_player.GetAFlg() ? &m_player : nullptr, inGame);
			m_bossManager.Update();
		}
	}
	m_game.Update();
	m_player.MatrixUpdate();
    if (m_game.GetGameState() != GameState::Game || !m_player.GetAFlg()
        || m_slowMotionStage != m_map.GetStageNum()) m_slowMotion.Reset();
	m_ui.Update(static_cast<GameState>(m_game.GetGameState()), m_map.GetStageNum());
    m_event.Update(static_cast<GameState>(m_game.GetGameState()), m_map.GetStageNum(),
        m_player.GetAFlg() && !m_armory.GetArmoryOpen());
	const auto gameState = m_game.GetGameState();

	C_SE::BgmContext bgmContext = C_SE::BgmContext::Field;
	if (gameState == GameState::Title)       bgmContext = C_SE::BgmContext::Title;
	else if (gameState == GameState::Select) bgmContext = C_SE::BgmContext::StageSelect;
	else if (gameState == GameState::Game)
	{
		for (int i = 0; i < m_bossManager.GetBossCount(); i++)
		{
			auto* boss = m_bossManager.GetBoss(i);
			if (boss != nullptr && boss->GetAlive())
			{
				bgmContext = C_SE::BgmContext::BossBattle;
				break;
			}
		}
	}
	SE.UpdateBgm(bgmContext, gameState == GameState::Game
		&& m_player.GetAFlg() && m_enemies.HasEngagedEnemy());
	//この処理はキー入力の不具合を防ぐためのもの。絶対に一番下に置くこと。
	KeyUpdate(KEY);
}

void Scene::StartDodgeSlowMotion()
{
    if (m_game.GetGameState() != GameState::Game || !m_player.GetAFlg()
        || m_armory.GetArmoryOpen()) return;
    m_slowMotion.Start(DodgeSlowTimeScale, DodgeSlowDurationSeconds);
}

void Scene::KeyUpdate(C_KeyInput& a_keyInput)
{
	a_keyInput.Update();
}

bool Scene::UpdateSlowMotion()
{
    const bool inGame = m_game.GetGameState() == GameState::Game && m_player.GetAFlg();
    if (!inGame || m_slowMotionStage != m_map.GetStageNum()) m_slowMotion.Reset();
    m_slowMotionStage = m_map.GetStageNum();
    const HWND window = GetActiveWindow();
    const bool focused = window != nullptr && GetForegroundWindow() == window;
    const bool keyDown = (GetAsyncKeyState('G') & 0x8000) != 0;
    const bool guiInput = ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
    if (inGame && focused && !guiInput && keyDown && !m_slowMotionTestKeyWasDown)
        m_slowMotion.Start(DodgeSlowTimeScale, DodgeSlowDurationSeconds);
    m_slowMotionTestKeyWasDown = keyDown;
    return m_slowMotion.Update();
}

void Scene::Init()
{
    m_slowMotion.Reset();
    m_slowMotionTestKeyWasDown = false;
    m_slowMotionStage = -1;
	m_backgroundManager.Init(&m_camera, &m_map);
	m_game.Init(&m_map, &m_player, &m_bossManager, &m_ui, &m_camera, &m_backgroundManager, &m_enemies, &m_event);
	std::string path = "Texture/";
	m_backTex.Load(path + "back1.png");
	m_chipTex.Load(path + "MapChip.png");
	m_playerTex.Load(path + "Chara.png");
	m_player1Tex.Load(path + "Player1.png");
	m_playerAtkTex.Load(path + "atk1.png");
	m_blackTex.Load(path + "black.png");
	m_skillIconTex.Load(path + "SkillIcon.png");
	m_map.SetTexture(&m_chipTex);
	m_player.SetTex(&m_player1Tex);
	m_player.SetAtkTex(&m_playerAtkTex);
	//m_player.SetSkillIconTex(&m_skillIconTex);
	m_game.SetTexture(&m_blackTex);
	m_map.Init(&m_camera);
	m_camera.Init(&m_map);
	m_ui.Init(&m_player, &m_camera, &m_enemies, &m_bossManager);
	m_cursorDraw.Init(m_cursor);

	m_player.Init(&m_hit,&m_camera, &m_cursor, &m_ui);
	m_armory.Init(&m_player, &m_cursor, &m_ui);
	m_player.SetSceneClass(this);
	m_bossManager.Init(&m_hit, &m_camera, &m_player, &m_ui, &m_enemies, 0);
    m_hit.Init(&m_map, &m_enemies, &m_bossManager, &m_player);
	PARTICLE.Init(&m_game, &m_map, &m_player, &m_camera);
    if (!m_enemies.Init(&m_player, &m_hit, &m_camera, &m_map, &m_ui))
        OutputDebugStringA("Enemy manager initialization failed.\n");
	m_player.SelectCameraTarget();
    m_event.Init(&m_ui, &m_player, &m_camera, &m_map);
}

void Scene::Release()
{
    m_event.Release();
    m_slowMotion.Reset();
    m_slowMotionTestKeyWasDown = false;
	m_backTex.Release();
	m_chipTex.Release();
	m_playerTex.Release();
	m_player1Tex.Release();
	m_playerAtkTex.Release();
	m_enemies.Release();
	m_blackTex.Release();
	m_skillIconTex.Release();
	// ギアの破棄時にステータスアイコンを外すため、UI より先に解放する。
	for (int i = 0; i < PLAYER_GEAR_NUM; ++i) m_player.GetGear(i)->reset();
	m_ui.Release();
	m_bossManager.Release();
	m_backgroundManager.Release();
	m_armory.Release();
}

void Scene::ImGuiUpdate()
{
	m_game.GetStageGUI();
	m_game.TestAddBoss();
	m_gui.Draw(m_player, m_enemies, m_game, m_map);
} 


