#pragma once
#include"PlayerUI.h"
#include"NumberUI.h"
//#include"DamageUI.h"
//#include"EffectDmgUI.h"
//#include"RecoveryUI.h"
#include "AoE.h"
#include "HintUI.h"
#include "TitleUI.h"
#include "DialogueManager.h"
#include "BossUI.h"
#include "Constants/Constants.h"

class C_PlayerUI;
class C_NumberUI;
class C_BossUI;
class C_UIManager
{
public:
	C_UIManager() {};
	~C_UIManager() {};

	void Init(C_PlayerBase* a_pPlayerBase, C_Camera* a_pCamera, const EnemyManager* enemies = nullptr, C_BossManager* a_pBossManager = nullptr);
	void Update(GameState gameState, int stage);
	void Draw();
    TitleUI::Action ConsumeTitleAction() { return m_titleUI.ConsumeAction(); }
    void ShowTitleMessage(const std::string& message) { m_titleUI.ShowMessage(message); }
	void DrawAoE() { m_aoeUI.Draw(); };
	void UpdateDialogueCamera();
    void DrawTalkPrompt(const Math::Vector2& worldPosition) const;
	DialogueManager& GetDialogueManager() { return m_dialogueManager; }

	C_NumberUI* GetNumberUIMap(string a_key);
	void ArmoryUIDraw();

	void Release();

	// 会話UIの表示要求をまとめて受け取る。
	void ShowDialogue(const std::string& message, const std::string& speaker = "",
		const KdTexture* portrait = nullptr);
	// 画像パスを渡すだけで、話者への注目と顔画像の表示を開始する。
	bool ShowDialogueFor(const HitBase& actor, const std::string& message,
		const std::string& speaker = "", const std::string& portraitPath = "",
		float zoom = 1.8f);
	void CloseDialogue();
	bool IsDialogueOpen() const { return m_dialogueManager.IsOpen(); }


	//ダメージUI生成
	void CreateDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical, bool a_backstab = false);
	//敵ダメージUI生成
	void CreateEnemyDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical);
	//装備追加のダメージUI生成
	void CreateGearDamageUI(float a_Damage, Math::Vector2 a_Pos, bool a_movingDirectionX, bool a_critical);

	//エフェクトダメージUI生成
	void CreatePoisonDamageUI(float a_Damage, Math::Vector2 a_Pos);
	void CreateFlameDamageUI(float a_Damage, Math::Vector2 a_Pos);

	//回復UI生成
	void CreateRecoveryUI(float a_Recovery, Math::Vector2 a_Pos);

	//数字UI生成
	void CreateNumberUI(string a_key ,float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag);
	void CreateGearStatusUI(string a_key, float a_number, Math::Vector2 a_pos, Math::Vector2 a_size, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_floatFlag, bool a_percent);

	//プレイヤーステータスバーのステータスチップ生成と削除
	void AddPlayerStatusChip(string a_tag, KdTexture* a_pTex, float* a_maxTime, float* a_time, int* a_cnt = nullptr);
	void RemovePlayerStatusChip(string a_tag) { m_playerUI.RemoveStatusChip(a_tag); }
	void ClearPlayerStatusChips() { m_playerUI.ClearStatusChips(); }

	void CreateAoE(Math::Vector2 a_pos, Math::Vector2 a_size, AoEType a_type, float a_timer) { m_aoeUI.AddAoE(a_pos, a_size, a_type, a_timer); }
	void CreateAoE(int a_id, Math::Vector2 a_pos, Math::Vector2 a_size, AoEType a_type) { m_aoeUI.AddAoE(a_id, a_pos, a_size, a_type); }
	void RemoveAoE(int a_id) { m_aoeUI.RemoveAoE(a_id); }

private:
    TitleUI m_titleUI;
    GameState m_currentState = GameState::Title;
	HintUI m_hintUI;
	DialogueManager m_dialogueManager;
	C_PlayerUI m_playerUI;
	//C_DamageUI m_damageUI;
	//C_EffectDmgUI m_effectDmgUI;
	//C_RecoveryUI m_recoveryUI;
	C_BossUI m_bossUI;

	//数字UI用
	//static const int m_maxNumberUI = 10;
	//C_NumberUI m_numberUI[m_maxNumberUI];
	////装備画面用
	//static const int m_maxGearStatusUI = 30;
	//C_NumberUI m_gearStatusUI[m_maxGearStatusUI];

	//数字UI
	vector<C_NumberUI> m_numberUIList;
	map<string, C_NumberUI> m_numberUIMap;
	map<string, C_NumberUI> m_numberUIArmoryMap;
	C_NumberUI m_tempNumberUI;

	//AoEUI用
	C_AoEUI m_aoeUI;
	//画像
	KdTexture m_numberTex;
	KdTexture m_numberFrameTex;
	KdTexture m_criticalTex;
	KdTexture m_poisonTex;
	KdTexture m_flameTex;
	KdTexture m_recoveryTex;

	//参照するクラスのポインタ
	C_Camera* m_pCamera;
};
