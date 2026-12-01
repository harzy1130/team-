#pragma once
#include"GearBase.h"
#include"Gear0.h"
#include"Gear1.h"
#include"Gear2.h"

enum E_MouseMode
{
	Normal,
	SetGearA,
	SetGearB
};

class C_Cursor;
class C_PlayerBase;
class C_Armory
{
public:
	C_Armory() {};
	~C_Armory() {};

	void Init(C_PlayerBase* a_pPlayer, C_Cursor* a_pCursor);
	void Update();
	void Draw();
	void Release();

	void DisplayArmory();

	//ギアの装備
	void ReflectGear();

	void MatrixUpdate();
		
	bool GetArmoryOpen() { return m_bArmoryOpen; }
	//ギアのインデックス取得
	int GetGearAIndex() { return m_gearAIndex; }
	int GetGearBIndex() { return m_gearBIndex; }

private:
	
	bool m_bArmoryOpen = false;
	bool m_kyDown = false;
	int m_keyDownCount = 0;

	//装備画面
	Math::Vector2 m_armoryPos;
	KdTexture m_ArmoryBackTex;
	KdTexture m_gearFrameTex;
	Math::Matrix m_transMat;
	Math::Matrix m_scaleMat;
	Math::Matrix m_Mat;

	//装備管理
	static const int m_GearNum = 20;
	bool m_bGearOpen[m_GearNum];
	KdTexture m_gearTex[m_GearNum];
	KdTexture m_gearNullTex;

	//ギアの描画位置
	Math::Vector2 m_gearPos[m_GearNum];
	Math::Matrix m_gearMat[m_GearNum];

	//プレイヤー情報
	Math::Matrix m_playerMat;
	Math::Vector2 m_playerPos = { -250, 50 };
	KdTexture m_playerTex;
	//ギアA
	int m_gearAIndex = 0;
	Math::Matrix m_gearAMat;
	Math::Vector2 m_gearAPos = { -380, 120 };
	std::unique_ptr<C_GearBase> m_pGearA;
	//ギアB
	int m_gearBIndex = 0;
	Math::Matrix m_gearBMat;
	Math::Vector2 m_gearBPos = { -380, 20 };
	std::unique_ptr<C_GearBase> m_pGearB;

	

	//装備画面管理


	//参照クラスポインタ
	C_PlayerBase* m_pPlayer = nullptr;
	C_Cursor* m_pCursor = nullptr;

	//マウス
	Math::Vector2 m_mousePos = { 0, 0 };
	E_MouseMode m_mouseMode = Normal;
	void MouseModeUpdate();
	void MouseSetGear();
	bool m_bMouseDown = false;

	//ギアの重複装備防止
	void GearSetCheck();

	//判定用
	bool ButtonCheck(Math::Vector2 a_pos, Math::Vector2 a_size);
};
