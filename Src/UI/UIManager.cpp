#include"UIManager.h"

void C_UIManager::Init(C_PlayerBase* a_pPlayerBase, C_Camera* a_pCamera, const EnemyManager* enemies, C_BossManager* a_pBossManager)
{
    m_titleUI.Init();
	m_hintUI.Init(a_pPlayerBase, a_pCamera, enemies);
	m_dialogueManager.Init(a_pPlayerBase, a_pCamera);
	std::string path = "Src/UI/Texture/NumberUI/";
	m_numberTex.Load(path + "number.png");
	m_numberFrameTex.Load(path + "numberFrame.png");
	m_damageUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	m_effectDmgUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	m_recoveryUI.Init(&m_numberTex, &m_numberFrameTex, a_pCamera);
	m_playerUI.Init(a_pPlayerBase, this);
	for (int i = 0; i < m_maxNumberUI; i++)
	{
		m_numberUI[i].Init(a_pCamera);
		m_numberUI[i].SetNumberTexture(&m_numberTex);
		m_numberUI[i].SetFrameTexture(&m_numberFrameTex);
	}
	for (int i = 0; i < m_maxGearStatusUI; i++)
	{
		m_gearStatusUI[i].Init(a_pCamera);
		m_gearStatusUI[i].SetNumberTexture(&m_numberTex);
		m_gearStatusUI[i].SetFrameTexture(&m_numberFrameTex);
	}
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
	m_damageUI.Update();
	m_effectDmgUI.Update();
	m_recoveryUI.Update();
	for (int i = 0; i < m_maxNumberUI; i++)
	{
		if (!m_numberUI[i].GetDrawFlg()) continue;
		m_numberUI[i].UpdateDecimal();
	}
	for (int i = 0; i < m_maxGearStatusUI; i++)
	{

		if (!m_gearStatusUI[i].GetDrawFlg()) continue;
		m_gearStatusUI[i].UpdateLeftAlignment();
	}
}

void C_UIManager::Draw()
{
    if (m_currentState == GameState::Title) { m_titleUI.Draw(); return; }
	m_effectDmgUI.Draw();
	m_recoveryUI.Draw();
	m_damageUI.Draw();
	m_playerUI.Draw();
	m_bossUI.Draw();
	m_hintUI.Draw();
	for (int i = 0; i < m_maxNumberUI; i++)
	{
		if (!m_numberUI[i].GetDrawFlg()) continue;
		m_numberUI[i].DrawDecimal();
	}
	m_dialogueManager.Draw();
}

void C_UIManager::ArmoryUIDraw()
{
	for (int i = 0; i < m_maxGearStatusUI; i++)
	{
		if (!m_gearStatusUI[i].GetDrawFlg()) continue;
		m_gearStatusUI[i].DrawDecimal();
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
	m_damageUI.Release();
	m_effectDmgUI.Release();
	m_recoveryUI.Release();
	m_aoeUI.Release();
	m_bossUI.Release();
}

//ダメージUI生成(値を渡すだけ)
void C_UIManager::CreateDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical, bool a_backstab)
{
	m_damageUI.CreateDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical, a_backstab);
}

void C_UIManager::CreateEnemyDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	m_damageUI.CreateEnemyDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical);
}

void C_UIManager::CreateGearDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical)
{
	m_damageUI.CreateGearDamageUI(a_Damage, a_Pos, a_movingDirectionX, a_critical);
}

void C_UIManager::CreatePoisonDamageUI(float a_Damage, Math::Vector2 a_Pos)
{
	m_effectDmgUI.CreatePoisonDamageUI(a_Damage, a_Pos);
}

void C_UIManager::CreateFlameDamageUI(float a_Damage, Math::Vector2 a_Pos)
{
	m_effectDmgUI.CreateFlameDamageUI(a_Damage, a_Pos);
}

void C_UIManager::CreateRecoveryUI(float a_Recovery, Math::Vector2 a_Pos)
{
	m_recoveryUI.CreateRecoveryUI(a_Recovery, a_Pos);
}

void C_UIManager::CreateNumberUI(float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag)
{
	for (int i = 0; i < m_maxNumberUI; i++)
	{
		if (!m_numberUI[i].GetDrawFlg())
		{
			m_numberUI[i].GenerateDecimal(a_number, a_pos, { 0,0 }, a_size, 0.0f, a_color, a_frameColor, a_lifespan, true, a_floatFlag,false);
			return;
		}
	}
}

void C_UIManager::CreateGearStatusUI(float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag, bool a_percent)
{
	for (int i = 0; i < m_maxGearStatusUI; i++)
	{
		if (!m_gearStatusUI[i].GetDrawFlg())
		{
			m_gearStatusUI[i].GenerateDecimal(a_number, a_pos, { 0,0 }, a_size, 0.0f, a_color, a_frameColor, a_lifespan, true, a_floatFlag,a_percent);
			return;
		}
	}
}

void C_UIManager::AddPlayerStatusChip(string a_tag, KdTexture* a_pTex, float* a_maxTime, float* a_time)
{
	m_playerUI.AddStatusChip(a_tag, a_pTex, a_maxTime, a_time);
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
