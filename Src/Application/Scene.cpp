#include "main.h"
#include "Scene.h"
#include "SE/SE.h"

void Scene::Draw2D()
{
	const bool inGame = m_game.GetGameState() == GameState::Game;
	const bool inSelect = m_game.GetGameState() == GameState::Select;
	m_backgroundManager.Draw(static_cast<GameState>(m_game.GetGameState()));
	m_game.Draw();
	if (inSelect || inGame)
	{
		m_map.Draw();
		if (inGame)
		{
			m_bossManager.Draw();
			m_enemies.Draw();
            m_event.Draw();
			m_enemies.DrawVision();
		}
		m_particle.BackDrawParticle();
		m_player.Draw();
		m_particle.FrontDrawParticle();
		m_backgroundManager.DrawOverLayer(static_cast<GameState>(m_game.GetGameState()));
		m_ui.Draw();
		m_armory.Draw();
		m_ui.ArmoryUIDraw();
	}
	m_game.SceneTransDraw();
}

void Scene::Update()
{
	const bool inGame   = m_game.GetGameState() == GameState::Game;
	const bool inSelect = m_game.GetGameState() == GameState::Select;

    const bool worldStep = UpdateSlowMotionTest();
    const auto previousPlayerPosition = m_player.GetPos();
	m_backgroundManager.Update();
	if (inSelect)m_armory.Update();
	if (inSelect || inGame)
	{
		m_ui.UpdateDialogueCamera();
		m_map.Update();
		if (!m_armory.GetArmoryOpen()) {
			if (!m_bSlowMotion) {
				m_player.Update();
			}
			else if ((int)m_flame % 2 == 0)
			{
				m_player.Update();
			}
		}

		m_particle.Update();

	}
    // プレイヤーは通常更新のまま。停止中の敵弾への移動接触を毎フレーム調べる。
    if (inGame && m_testSlowMotion.IsActive() && m_player.GetAFlg())
    {
        m_enemies.CheckRealtimePlayerHits(&m_player, previousPlayerPosition);
        if (auto* boss = m_bossManager.GetBoss()) boss->CheckRealtimePlayerHits(previousPlayerPosition);
    }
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
	m_game.Update();
    if (m_game.GetGameState() != GameState::Game || !m_player.GetAFlg()
        || m_slowMotionStage != m_map.GetStageNum()) m_testSlowMotion.Reset();
	m_ui.Update(static_cast<GameState>(m_game.GetGameState()), m_map.GetStageNum());
    m_event.Update(static_cast<GameState>(m_game.GetGameState()), m_map.GetStageNum(),
        m_player.GetAFlg() && !m_armory.GetArmoryOpen());
    const auto gameState = m_game.GetGameState();
    auto* boss = m_bossManager.GetBoss();
    const auto bgmContext = gameState == GameState::Title ? C_SE::BgmContext::Title
        : gameState == GameState::Select ? C_SE::BgmContext::StageSelect
        : gameState == GameState::Game && boss != nullptr && boss->GetAlive()
            ? C_SE::BgmContext::BossBattle : C_SE::BgmContext::Field;
    SE.UpdateBgm(bgmContext, gameState == GameState::Game
        && m_player.GetAFlg() && m_enemies.HasEngagedEnemy());
}

bool Scene::UpdateSlowMotionTest()
{
    const bool inGame = m_game.GetGameState() == GameState::Game && m_player.GetAFlg();
    if (!inGame || m_slowMotionStage != m_map.GetStageNum()) m_testSlowMotion.Reset();
    m_slowMotionStage = m_map.GetStageNum();
    const HWND window = GetActiveWindow();
    const bool focused = window != nullptr && GetForegroundWindow() == window;
    const bool keyDown = (GetAsyncKeyState('G') & 0x8000) != 0;
    const bool guiInput = ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
    if (inGame && focused && !guiInput && keyDown && !m_slowMotionTestKeyWasDown)
        m_testSlowMotion.Start(0.25f, 1.2f);
    m_slowMotionTestKeyWasDown = keyDown;
    return m_testSlowMotion.Update();
}

void Scene::Init()
{
    m_testSlowMotion.Reset();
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
	m_grainTex.Load(path + "grain.png");
	m_atkUpTex.Load(path + "atkUp.png");
	m_defUpTex.Load(path + "defUp.png");
	m_smokeTex.Load(path + "smoke.png");
	m_healTex.Load(path + "heal.png");
	m_burnTex.Load(path + "burn.png");
	m_map.SetTexture(&m_chipTex);
	m_player.SetTex(&m_player1Tex);
	m_player.SetAtkTex(&m_playerAtkTex);
	m_player.SetSkillIconTex(&m_skillIconTex);
	m_game.SetTexture(&m_blackTex);
	m_particle.SetTexture(&m_chipTex, &m_grainTex, &m_atkUpTex, &m_defUpTex, &m_smokeTex, &m_healTex, &m_burnTex);
	m_map.Init(&m_camera);
	m_camera.Init(&m_map);
	m_ui.Init(&m_player, &m_camera, &m_enemies);

	m_player.Init(&m_hit,&m_camera, &m_cursor, &m_ui);
	m_armory.Init(&m_player, &m_cursor, &m_ui);
	m_player.SetSceneClass(this);
	m_bossManager.Init(&m_hit, &m_camera, &m_player, 0);
    m_hit.Init(&m_map, &m_enemies, &m_bossManager, &m_player);
	m_particle.Init(&m_map, &m_player, &m_camera);
    if (!m_enemies.Init(&m_hit, &m_camera, &m_map))
        OutputDebugStringA("Enemy manager initialization failed.\n");
	m_player.SelectCameraTarget();
    m_event.Init(&m_ui, &m_player, &m_camera, &m_map);
}

void Scene::Release()
{
    m_event.Release();
    m_testSlowMotion.Reset();
    m_slowMotionTestKeyWasDown = false;
	m_backTex.Release();
	m_chipTex.Release();
	m_playerTex.Release();
	m_player1Tex.Release();
	m_playerAtkTex.Release();
	m_enemies.Release();
	m_blackTex.Release();
	m_skillIconTex.Release();
	m_ui.Release();
	m_bossManager.Release();
	m_grainTex.Release();
	m_atkUpTex.Release();
	m_defUpTex.Release();
	m_smokeTex.Release();
	m_backgroundManager.Release();
	m_healTex.Release();
	m_burnTex.Release();
	m_armory.Release();
}

void Scene::ImGuiUpdate()
{
	m_gui.Draw(m_player, m_enemies, m_game, m_map);
} 


