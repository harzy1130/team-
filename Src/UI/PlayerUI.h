#pragma once
#include"Pch.h"
#include"Constants/Constants.h"
#include"Player/PlayerBase.h"
#include"Player/Gear/GearBase.h"

using namespace std;
class C_PlayerUI
{
public:
	C_PlayerUI() {};
	~C_PlayerUI() {};
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager);
	void Update();
	void Draw();

	void DrawPlayerHpGauge();
	void UpdatePlayerHpGauge();
	void DrawPlayerSkill();
	void DrawPlayerGear(std::unique_ptr<C_GearBase>& a_pGear, Math::Vector2 a_pos);
	void DrawPlayerStatusBar();
	void AddStatusChip(string a_tag, KdTexture* a_pTex, float* a_maxTime, float* a_time, int* a_cnt);
	void RemoveStatusChip(string a_tag);
	void ClearStatusChips() { m_statusBar.clear(); m_statusBarOrder.clear(); }

	void DrawGrowEffect();
	void UpdateGrowEffect();
	void AddGrowEffect(int a_addres, Math::Vector2 a_pos);

	void Release();
private:
	//PlayerのHPゲージ======================================
	KdTexture m_playerHpFrameTex;
	KdTexture m_playerHpGaugeTex;
	KdTexture m_playerHpHeadTex;
	KdTexture m_playerHpTailTex;
	KdTexture m_playerHpBaseTex;
	KdTexture m_slashTex;
	
	float m_bufDmg = 0;
	float m_bufHeal = 0;
	float m_hpOffset = 0;
	float m_hpHeadOffset = 0;
	int m_hpScaleLine = 20;
	static const int m_hpBorderLine = 100;
	//======================================================
	//PlayerのSkillゲージ===================================
	KdTexture m_playerSkillFrameTex;
	KdTexture m_playerSkillBaseTex;
	KdTexture m_playerSkillCDTex;
	KdTexture m_playerSkillGaugeTex;
	KdTexture* m_pPlayerSkillIconTex;
	KdTexture m_playerSkillQKeyUITex;
	KdTexture m_playerSkillEKeyUITex;
	KdTexture m_playerSkillShiftKeyUITex;
	//======================================================
	//Playerのステータスバー================================
	map<string, S_StatusChip> m_statusBar;
	vector<string> m_statusBarOrder;
	// =====================================================
	//レンダーテクスチャ====================================
	KdTexture m_renderTex;
	//======================================================
	//発光エフェクト用の変数================================
	KdTexture m_growTex;
	
	map<int, S_Grow> m_grow;
	//座標変数==============================================
	Math::Vector2 m_hpGaugePos{ -235.0f, -340.0f };
	Math::Vector2 m_skillGaugePos{ 0, -325 };
	Math::Vector2 m_gearAPos{ -70, -325 };
	Math::Vector2 m_gearBPos{ 70, -325 };
	Math::Vector2 m_gearCPos{ 210., -325 };
	Math::Vector2 m_gearDPos{ 280, -325 };
	Math::Vector2 m_gearEPos{ 350, -325 };
	Math::Vector2 m_gearFPos{ 420, -325 };
	Math::Vector2 m_gearGPos{ 490, -325 };
	Math::Vector2 m_gearHPos{ 560, -325 };
	Math::Vector2 m_gearPosArray[PLAYER_GEAR_NUM] = 
	{
		m_gearAPos, 
		m_gearBPos, 
		m_gearCPos, 
		m_gearDPos, 
		m_gearEPos, 
		m_gearFPos, 
		m_gearGPos, 
		m_gearHPos 
	};

	Math::Vector2 m_statusBarHeadPos{ -350, -310 };


	//======================================================
	//参照する別クラスのポインタ
	C_PlayerBase* m_pPlayer;
	C_UIManager* m_pUIManager;
};