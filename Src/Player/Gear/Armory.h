#pragma once
#include"Constants/Constants.h"
#include"GearBase.h"
#include"Gear0.h"
#include"Gear1.h"
#include"Gear2.h"
#include"Gear3.h"
#include"Gear4.h"
#include"Gear5.h"
#include"Gear6.h"
#include"Gear10.h" 
#include"Gear12.h"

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

struct S_PlayerGear
{
	bool bGearOpen;
	int index;
	Math::Matrix matrix;
	Math::Vector2 pos;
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

	void DisplayArmory();

	//ギアの装備
	void ReflectGear();

	void MatrixUpdate();
		
	bool GetArmoryOpen() { return m_bArmoryOpen; }
	//ギアのインデックス取得
	int GetGearAIndex() { return m_playerGear[0].index; }
	int GetGearBIndex() { return m_playerGear[1].index; }

private:
	
	bool m_bArmoryOpen = false;
	bool m_kyDown = false;
	int m_keyDownCount = 0;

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
	KdTexture m_gearNullTex;
	KdTexture m_gearRockTex;

	//ギアの描画位置
	Math::Vector2 m_gearPos[m_GearNum];
	Math::Matrix m_gearMat[m_GearNum];

	//プレイヤー情報
	Math::Matrix m_playerMat;
	Math::Vector2 m_playerPos = { -300, 120 };
	KdTexture m_playerTex;
	
	//ギア(プレイヤーが装備している)
	bool m_bMouseLongPressPlayerGear[PLAYER_GEAR_NUM];
	S_PlayerGear m_playerGear[PLAYER_GEAR_NUM];

	//112 336
	//装備の増加ステータス表示
	static const int m_GearStatusNum = 10;
	Math::Vector2 m_gearStatusPos[m_GearStatusNum]; //= {-368, -48};
	Math::Vector2 m_iconPos[m_GearStatusNum];//12/08
	Math::Matrix m_gearStatusMat[m_GearStatusNum];
	KdTexture m_gearStatusTex[m_GearStatusNum];
	S_Status m_gearStatusSum;
	

	//装備画面管理
	

	//参照クラスポインタ
	C_PlayerBase* m_pPlayer = nullptr;
	C_Cursor* m_pCursor = nullptr;
	C_UIManager* m_pUIManager = nullptr;

	//マウス
	Math::Vector2 m_mousePos = { 0, 0 };
	Math::Matrix m_mouseLongPressMat;
	E_MouseMode m_mouseMode = Normal;
	void MouseModeUpdate();
	void MouseLongPressCheckUpdate();
	void MouseSetGear();
	bool m_bMouseDown = false;
	bool m_bMouseLongPress = false;

	//ギアの重複装備防止
	void GearSetCheck();

	//mouseのインデックス削除
	void MouseIndexDelete();

	//判定用
	bool ButtonCheck(Math::Vector2 a_pos, Math::Vector2 a_size);

	//ギアステータスUIの生成
	void CreateGearStatusUI();
};
