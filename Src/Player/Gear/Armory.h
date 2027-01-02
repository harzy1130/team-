#pragma once
#include"Constants/Constants.h"
#include"GearBase.h"
#include"GearManager.h"
//#include"Gear0.h"
//#include"Gear1.h"
//#include"Gear2.h"
//#include"Gear3.h"
//#include"Gear4.h"
//#include"Gear5.h"
//#include"Gear6.h"
//#include"Gear7.h"
//#include"Gear8.h"
//#include"Gear10.h"
//#include"Gear11.h"
//#include"Gear12.h"
//#include"Gear13.h"
//#include"Gear14.h"
//#include"Gear15.h"
//#include"Gear16.h"
//#include"Gear17.h"
//#include"Gear18.h"
//#include"Gear19.h"
//#include"Gear20.h"
//#include"Gear21.h"
//#include"Gear22.h"
//#include"Gear23.h"
//#include"Gear24.h"
//#include"Gear25.h"
//#include"Gear26.h"
//#include"Gear27.h"
//#include"Gear28.h"
//#include"Gear29.h"
//#include"Gear30.h"
//#include"Gear32.h"
//#include"Gear33.h"

// 装備を追加するときはCreateGearExplanationUIとReflectGear関数に追加すること
enum E_MouseMode
{
	Normal=-1,
	SetGearA=0,
	SetGearB,
	SetGearC,
	SetGearD,
	SetGearE,
	SetGearF
};

enum E_StatusUI
{
	maxHp,
	hpRegene,
	atk,
	def,
	sukillHaste,
	increasedASP,
	crtRate,
	lifStl,
	msUP,
	skillDamageIncreaseP,
};

struct S_PlayerGear
{
	//bool bGearOpen;
	int index;
	Math::Matrix matrix;
	Math::Vector2 pos;
	Math::Vector2 PricePos;
	Math::Vector2 size;
	std::unique_ptr<C_GearBase> p_gear;
};

class C_Cursor;
class C_PlayerBase;
class C_Armory
{
public:
	C_Armory() {};
	~C_Armory() {};

	void Init(C_PlayerBase* a_pPlayer, C_Cursor* a_pCursor,C_UIManager* a_pUIManager);
	void Update();
	void Draw();
	void Release();

	
		
	bool GetArmoryOpen() { return m_bArmoryOpen; }
	//ギアのインデックス取得
	int GetGearAIndex() { return m_playerGear[0].index; }
	int GetGearBIndex() { return m_playerGear[1].index; }

private:
	
	void DisplayArmory();

	//ギアの装備
	void ReflectGear();

	void MatrixUpdate();


	//星屑（通貨）
	int m_starDust = 9999;
	Math::Vector2 m_starDustPos = { -120, 250 };
	KdTexture m_starDustTex;
	KdTexture m_starDustBackTex;

	//管理用
	bool m_bArmoryOpen = false;
	bool m_keyDown = false;
	int m_keyDownCount = 0;
	KdTexture m_unlockTex;

	//装備画面
	Math::Vector2 m_armoryPos;
	KdTexture m_ArmoryBackTex;
	KdTexture m_gearFrameTex;
	KdTexture m_gearFrameGTex;
	KdTexture m_QUiTex;
	KdTexture m_EUiTex;
	Math::Matrix m_transMat;
	Math::Matrix m_scaleMat;
	Math::Matrix m_Mat;

	//装備管理
	static const int m_GearNum = 48 + 1;//ギアの種類数(＋ギア０)
	bool m_bGearOpen[m_GearNum];
	bool m_bMouseLongPressGear[m_GearNum];
	KdTexture m_gearTex[m_GearNum];
	KdTexture* m_pGearNameTex[m_GearNum];
	KdTexture* m_pGearEffectExplanationTex[m_GearNum];
	KdTexture m_gearNullTex;
	KdTexture m_gearRockTex;

	//ギアの描画位置
	Math::Vector2 m_gearPos[m_GearNum];
	Math::Vector2 m_gearPosBase[m_GearNum];
	Math::Vector2 m_gearPosGap;
	static const int m_gearScrollSpeed = 15;
	static const int m_scrollMaxTop = 210;
	static const int m_scrollMaxBottom = -40;
	Math::Matrix m_gearMat[m_GearNum];

	//プレイヤー情報
	Math::Matrix m_playerMat;
	Math::Vector2 m_playerPos = { -380, 120 };
	KdTexture m_playerTex;
	
	//ギア(プレイヤーが装備している)
	bool m_bMouseLongPressPlayerGear[PLAYER_GEAR_NUM];
	int m_playerGearPrice[PLAYER_GEAR_NUM];
	S_PlayerGear m_playerGear[PLAYER_GEAR_NUM];
	bool m_bUnlockPlayerGear[PLAYER_GEAR_NUM];
	bool m_bUnlockPGear = false;

	
	//装備の増加ステータス表示
	static const int m_GearStatusNum = 10;
	Math::Vector2 m_gearStatusPos[m_GearStatusNum]; //= {-368, -48};
	Math::Vector2 m_iconPos[m_GearStatusNum];//12/08
	Math::Matrix m_gearStatusMat[m_GearStatusNum];
	KdTexture m_gearStatusTex[m_GearStatusNum];
	S_Status m_gearStatusSum;
	

	//装備説明UI
	KdTexture m_gearNameTex[m_GearNum];
	KdTexture m_gearNameTestTex;
	//説明UIの位置
	int m_gearExplanationBoxIndex = 0;
	KdTexture m_gearExplanationBoxTex;
	KdTexture m_gearExpIconStetusBackTex;
	Math::Matrix m_gearExplanationBoxMat;
	Math::Vector2 m_gearDescriptionPos = { 318,-190 };
	Math::Vector2 m_gearNamePos = { m_gearDescriptionPos.x - 115, m_gearDescriptionPos.y + 70 };
	Math::Vector2 m_gearExpIconPos = { m_gearDescriptionPos.x - 180, m_gearDescriptionPos.y - 20 };
	Math::Vector2 m_gearExpIconStetusPos = { m_gearDescriptionPos.x , m_gearDescriptionPos.y + 26 };
	Math::Vector2 m_gearExpIconStetusBackPos = { m_gearDescriptionPos.x - 48 , m_gearDescriptionPos.y - 25 };
	Math::Vector2 m_gearEffectExplanation = { m_gearDescriptionPos.x, m_gearDescriptionPos.y };
	std::unique_ptr<C_GearBase> m_pGearExplanationIcon;
	//ギアステータスUIのアイコン位置
	Math::Vector2 m_gearStatusIconPos[m_GearStatusNum];
	bool m_gearStatusIconDrowFlg[m_GearStatusNum];

	//参照クラスポインタ
	C_PlayerBase* m_pPlayer = nullptr;
	C_Cursor* m_pCursor = nullptr;
	C_UIManager* m_pUIManager = nullptr;

	//マウス
	Math::Vector2 m_mousePos = { 0, 0 };
	Math::Matrix m_mouseLongPressMat;
	//E_MouseMode m_mouseMode = Normal;
	void MouseModeUpdate();
	void MouseLongPressCheckUpdate();
	//void MouseSetGear();
	bool m_bMouseDown = false;
	bool m_bMouseLongPress = false;
	//KdTexture m_mouseLongPressTex;
	//KdTexture m_mouseHandTex;
	//int m_scrollSpeed = 8;
	//スクロール用
	KdTexture m_scrollBarTex;
	Math::Vector2 m_scrollBarPosTop = { 577+6, 227-15 };
	Math::Vector2 m_scrollBarPosBottom = { 577+6, -58+14 };
	Math::Vector2 m_scrollBarPos = { 577+6, 227-15 };
	bool m_bMouseLongPressScrollBar = false;


	//ギアレンダーターゲット用
	KdTexture m_tmpTex;//レンダーターゲット用
	//テクスチャへの描画処理
	void DynamicDraw2D();

	//ステータスカラー
	Math::Color m_statusColor[m_GearStatusNum] = {
		{ 0.196, 0.803, 0.196, 1 },//maxHp
		{ 0, 1, 0, 1 },//hpRegene
		{ 1, 0.647, 0, 1 },//atk
		{ 0, 0.749, 1, 1 },//def
		{ 0.345, 0.635, 0.760, 1 },//sukillHaste
		{ 1, 0.945, 0.559, 1 },//increasedASP
		{ 1,0.27f,0,1 },//crtRate
		{ 0.56, 0.16, 0.274, 1 },//lifStl
		{ 0.876, 1, 1, 1 },//msUP
		{ 0.925,0.368,0.792, 1 }//dopRateBoostP
	};
	Math::Color m_minusColor = { 1, 0, 0, 1 };

	//ステータス説明UI
	KdTexture m_StatusExplanationTex[m_GearStatusNum];

	//ギアマネージャー
	C_GearManager m_gearManager;

	//ギアの重複装備防止
	void GearSetCheck();

	//mouseのインデックス削除
	void MouseIndexDelete();

	//判定用
	bool ButtonCheck(Math::Vector2 a_pos, Math::Vector2 a_size);

	//ギアステータスUIの生成
	void CreateGearStatusUI();

	//ギア説明UIの生成
	void CreateGearExplanationUI();

	//ギアの説明UIのインデックス変更
	void ChangeGearExplanationBoxIndex();

	//星屑（通貨）管理
	void StarDustManagement();

	//プレイヤーのギアアンロック
	//void PlayerGearUnlock();

	//ギアのアンロック
	void GearUnlockUpdate();

	//Giarスクロール処理
	void GearScrollUpdate();
	void GearScrollBar();
};
