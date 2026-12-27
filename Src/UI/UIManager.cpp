#include"UIManager.h"

void C_UIManager::Init(C_PlayerBase* a_pPlayerBase, C_Camera* a_pCamera, const EnemyManager* enemies, C_BossManager* a_pBossManager)
{
	m_pCamera = a_pCamera;
    m_titleUI.Init();
	m_hintUI.Init(a_pPlayerBase, a_pCamera, enemies);
	m_dialogueManager.Init(a_pPlayerBase, a_pCamera);
	std::string path = "Src/UI/Texture/NumberUI/";
	m_numberTex.Load(path + "number.png");
	m_numberFrameTex.Load(path + "numberFrame.png");
	//アイコンテクスチャの読み込み
	path = "Src/UI/Texture/DamageUI/";
	m_criticalTex.Load(path + "Critical.png");
	m_poisonTex.Load(path + "Poison.png");
	m_flameTex.Load(path + "Flame.png");
	m_recoveryTex.Load(path + "Recovery2.png");
	//m_damageUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	//m_effectDmgUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	//m_recoveryUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	m_playerUI.Init(a_pPlayerBase, this);
	//for (int i = 0; i < m_maxNumberUI; i++)
	//{
	//	//m_numberUI[i].Init(a_pCamera);
	//	m_numberUI[i].SetNumberTexture(&m_numberTex);
	//	m_numberUI[i].SetFrameTexture(&m_numberFrameTex);
	//}
	//for (int i = 0; i < m_maxGearStatusUI; i++)
	//{
	//	//m_gearStatusUI[i].Init(a_pCamera);
	//	m_gearStatusUI[i].SetNumberTexture(&m_numberTex);
	//	m_gearStatusUI[i].SetFrameTexture(&m_numberFrameTex);
	//}
	m_aoeUI.Init(a_pCamera);
	m_bossUI.Init(a_pBossManager, this);
}

void C_UIManager::Update(GameState gameState, int stage)
{
    m_currentState = gameState;
    m_titleUI.Update(gameState == GameState::Title);
	const bool inGame = gameState == GameState::Game;
	m_hintUI.Update(inGame, stage);
	m_dialogueManager.Update(gameState, stage);
	if (!inGame && gameState != GameState::Select) return;
	m_aoeUI.Update();

	m_playerUI.Update();
	m_bossUI.Update();
	//m_damageUI.Update();
	//m_effectDmgUI.Update();
	//m_recoveryUI.Update();
	//for (int i = 0; i < m_maxNumberUI; i++)
	//{
	//	if (!m_numberUI[i].GetDrawFlg()) continue;
	//	m_numberUI[i].UpdateDecimal();
	//}
	//for (int i = 0; i < m_maxGearStatusUI; i++)
	//{

	//	if (!m_gearStatusUI[i].GetDrawFlg()) continue;
	//	m_gearStatusUI[i].UpdateLeftAlignment();
	//}
	for(int i = 0; i < m_numberUIList.size(); i++)
	{
		if (!m_numberUIList[i].GetDrawFlg()) {
			m_numberUIList[i].Release();
			m_numberUIList.erase(m_numberUIList.begin() + i);
			i--;
			continue;
		}
		m_numberUIList[i].Update();
	}
	for (auto it = m_numberUIMap.begin(); it != m_numberUIMap.end();++it) {
		it->second.Update();
	}
	for (auto it = m_numberUIArmoryMap.begin(); it != m_numberUIArmoryMap.end(); ++it) {
		it->second.Update();
	}
}

void C_UIManager::Draw()
{
    if (m_currentState == GameState::Title) { m_titleUI.Draw(); return; }
	//m_effectDmgUI.Draw();
	//m_recoveryUI.Draw();
	//m_damageUI.Draw();
	m_playerUI.Draw();
	m_bossUI.Draw();
	m_hintUI.Draw();
	//for (int i = 0; i < m_maxNumberUI; i++)
	//{
	//	if (!m_numberUI[i].GetDrawFlg()) continue;
	//	m_numberUI[i].DrawDecimal();
	//}
	m_dialogueManager.Draw();
	for (int i = 0; i < m_numberUIList.size(); i++)
	{
		if (!m_numberUIList[i].GetDrawFlg()) continue;
		m_numberUIList[i].Draw();
	}
	for (auto it = m_numberUIMap.begin(); it != m_numberUIMap.end();++it) {
		it->second.Draw();
	}
}

C_NumberUI* C_UIManager::GetNumberUIMap(string a_key)
{
	if (m_numberUIMap.find(a_key) != m_numberUIMap.end()) {
		return &m_numberUIMap[a_key];
	}
	else if (m_numberUIArmoryMap.find(a_key) != m_numberUIArmoryMap.end()) {
		return &m_numberUIArmoryMap[a_key];
	}
	else
	return nullptr;
}

void C_UIManager::ArmoryUIDraw()
{
	//for (int i = 0; i < m_maxGearStatusUI; i++)
	//{
	//	if (!m_gearStatusUI[i].GetDrawFlg()) continue;
	//	m_gearStatusUI[i].DrawDecimal();
	//}
	for (auto it = m_numberUIArmoryMap.begin(); it != m_numberUIArmoryMap.end(); ++it) {
		it->second.Draw();
	}
}

void C_UIManager::Release()
{
    m_titleUI.Release();
	m_hintUI.Release();
	m_dialogueManager.Release();
	m_numberTex.Release();
	m_numberFrameTex.Release();
	m_playerUI.Release();
	//m_damageUI.Release();
	//m_effectDmgUI.Release();
	//m_recoveryUI.Release();
	m_aoeUI.Release();
	m_bossUI.Release();
	//アイコンテクスチャの解放
	m_criticalTex.Release();
	m_poisonTex.Release();
	m_flameTex.Release();
	m_recoveryTex.Release();
}

//ダメージUI生成(値を渡すだけ)
void C_UIManager::CreateDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical, bool a_backstab)
{
	Math::Vector2 m_moveSpeed = { 4.0f, 3.0f };//ダメージUIの移動速度
	Math::Vector2 m_UIsize = { 0.6f, 0.6f };//UIの大きさノーマル（生成時）
	Math::Vector2 m_cUIsize = { 0.8f, 0.8f };//UIの大きさクリティカル（生成時）
	//m_damageUI.CreateDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical, a_backstab);
	//m_damageUIs[i].Generate(a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, m_dmgColor, m_frameColor, m_UiTime, a_movingDirectionX);
	if (a_critical)
	{
		m_numberUIList.push_back(C_NumberUI());
		m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, { 4.0f,3.0f }, m_cUIsize, 0.0f, { 1,0.27f,0,1 }, { 0,0,0,1 }, 50.0f,
			a_movingDirectionX, false, false, E_iconTypeNUI::drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::dmgNUI, E_CameraModeNUI::inGameNUI, &m_numberTex, &m_numberFrameTex, &m_criticalTex);
	}
	else
	{
		m_numberUIList.push_back(C_NumberUI());
		m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, { 4.0f,3.0f }, m_UIsize, 0.0f, { 1.0f,0.847f,0.0f,1 }, { 0,0,0,1 }, 40.0f,
			a_movingDirectionX, false, false, E_iconTypeNUI::dont_drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::dmgNUI, E_CameraModeNUI::inGameNUI, &m_numberTex, &m_numberFrameTex,nullptr);
	}
}

void C_UIManager::CreateEnemyDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	Math::Vector2 m_moveSpeed = { 4.0f, 3.0f };//ダメージUIの移動速度
	Math::Vector2 m_UIsize = { 0.6f, 0.6f };//UIの大きさノーマル（生成時）
	//m_damageUI.CreateEnemyDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical);
	m_numberUIList.push_back(C_NumberUI());
	m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, { 0.724f,0,0,1 }, { 0,0,0,1 }, 40.0f,
		a_movingDirectionX, false, false, E_iconTypeNUI::dont_drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::dmgNUI, E_CameraModeNUI::inGameNUI, 
		&m_numberTex, &m_numberFrameTex, nullptr);
}

void C_UIManager::CreateGearDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	Math::Vector2 m_moveSpeed = { 4.0f, 3.0f };//ダメージUIの移動速度
	Math::Vector2 m_UIsize = { 0.6f, 0.6f };//UIの大きさノーマル（生成時）
	//m_damageUI.CreateGearDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical);
	m_numberUIList.push_back(C_NumberUI());
	m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, { 0.333f,0.866f,0.960f,1 }, { 0,0,0,1 }, 40.0f,
		a_movingDirectionX, false, false, E_iconTypeNUI::dont_drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::dmgNUI, E_CameraModeNUI::inGameNUI,
		&m_numberTex, &m_numberFrameTex, nullptr);
}

void C_UIManager::CreatePoisonDamageUI(float a_Damage, Math::Vector2 a_Pos)
{
	////m_effectDmgUI.CreatePoisonDamageUI(a_Damage, a_Pos);
	Math::Vector2 m_UIsize = { 0.5f, 0.5f };//UIの大きさ（生成時）
	float m_UiTime = 50.0f;//表示時間
	Math::Vector2 m_moveSpeed = { 5.0f, 3.0f };//ダメージUIの移動速度
	m_numberUIList.push_back(C_NumberUI());
	m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, { 0.333f,0.519f,0.184f,1 }, { 0,0,0,1 }, m_UiTime,
		true, false, false, E_iconTypeNUI::drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::badEffectNUI, E_CameraModeNUI::inGameNUI,
		&m_numberTex, &m_numberFrameTex, &m_poisonTex);
}

void C_UIManager::CreateFlameDamageUI(float a_Damage, Math::Vector2 a_Pos)
{
	//m_effectDmgUI.CreateFlameDamageUI(a_Damage, a_Pos);
	Math::Vector2 m_UIsize = { 0.5f, 0.5f };//UIの大きさ（生成時）
	float m_UiTime = 50.0f;//表示時間
	Math::Vector2 m_moveSpeed = { 5.0f, 3.0f };//ダメージUIの移動速度
	m_numberUIList.push_back(C_NumberUI());
	m_numberUIList.back().Init(m_pCamera, a_Damage, a_Pos, m_moveSpeed, m_UIsize, 0.0f, { 1.0f,0.5f,0.0f,1 }, { 0,0,0,1 }, m_UiTime,
		true, false, false, E_iconTypeNUI::drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::badEffectNUI, E_CameraModeNUI::inGameNUI,
		&m_numberTex, &m_numberFrameTex, &m_flameTex);
}

void C_UIManager::CreateRecoveryUI(float a_Recovery, Math::Vector2 a_Pos)
{
	//m_recoveryUI.CreateRecoveryUI(a_Recovery, a_Pos);
	Math::Vector2 m_UIsize = { 0.5f, 0.5f };//回復UIの大きさ（生成時）
	float m_UiTime = 50.0f;//表示時間
	Math::Vector2 m_moveSpeed = { 5.0f, 4.5f };//回復UIの移動速度
	m_numberUIList.push_back(C_NumberUI());
	m_numberUIList.back().Init(m_pCamera, a_Recovery, a_Pos, m_moveSpeed, m_UIsize, 0.0f, { 0.0f,1.0f,0.0f,1 }, { 0,0,0,1 }, m_UiTime,
		true, false, false, E_iconTypeNUI::drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::upNUI, E_CameraModeNUI::inGameNUI,
		&m_numberTex, &m_numberFrameTex, &m_recoveryTex);
}

void C_UIManager::CreateNumberUI(string a_key, float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag)
{
	//for (int i = 0; i < m_maxNumberUI; i++)
	//{
	//	if (!m_numberUI[i].GetDrawFlg())
	//	{
	//		m_numberUI[i].GenerateDecimal(a_number, a_pos, { 0,0 }, a_size, 0.0f, a_color, a_frameColor, a_lifespan, true, a_floatFlag,false);
	//		return;
	//	}
	//}
	//m_numberUIMap[a_key]=C_NumberUI();
	m_numberUIMap[a_key].Init(m_pCamera, a_number, a_pos, {0,0}, a_size, 0.0f, a_color, a_frameColor, 10,
		true, a_floatFlag, false, E_iconTypeNUI::dont_drawNUI, E_DrawModeNUI::normalNUI, E_MoveModeNUI::DntMoveNUI, E_CameraModeNUI::screenNUI,
		&m_numberTex, &m_numberFrameTex, nullptr);
}

void C_UIManager::CreateGearStatusUI(string a_key, float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag, bool a_percent)
{
	//for (int i = 0; i < m_maxGearStatusUI; i++)
	//{
	//	if (!m_gearStatusUI[i].GetDrawFlg())
	//	{
	//		m_gearStatusUI[i].GenerateDecimal(a_number, a_pos, { 0,0 }, a_size, 0.0f, a_color, a_frameColor, a_lifespan, true, a_floatFlag,a_percent);
	//		return;
	//	}
	//}
	m_numberUIArmoryMap[a_key].Init(m_pCamera, a_number, a_pos, {0,0}, a_size, 0.0f, a_color, a_frameColor, a_lifespan,
		true, a_floatFlag, a_percent, E_iconTypeNUI::dont_drawNUI, E_DrawModeNUI::RightAlignmentNUI, E_MoveModeNUI::DntMoveNUI, E_CameraModeNUI::screenNUI,
		&m_numberTex, &m_numberFrameTex, nullptr);
}

void C_UIManager::AddPlayerStatusChip(string a_tag, KdTexture* a_pTex, float* a_maxTime, float* a_time, int* a_cnt)
{
	m_playerUI.AddStatusChip(a_tag, a_pTex, a_maxTime, a_time, a_cnt);
}

void C_UIManager::ShowDialogue(const std::string& message, const std::string& speaker, const KdTexture* portrait)
{
	m_dialogueManager.Show(message, speaker, portrait);
}

bool C_UIManager::ShowDialogueFor(const HitBase& actor, const std::string& message,
    const std::string& speaker, const std::string& portraitPath, float zoom)
{
    return m_dialogueManager.ShowFor(actor, message, speaker, portraitPath, zoom);
}

void C_UIManager::CloseDialogue()
{
	m_dialogueManager.Close();
}

void C_UIManager::UpdateDialogueCamera()
{
	m_dialogueManager.UpdateCamera();
}

void C_UIManager::DrawTalkPrompt(const Math::Vector2& worldPosition) const
{
    m_hintUI.DrawTalkPrompt(worldPosition);
}
