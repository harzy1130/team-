#include "Armory.h"
#include "Gear9.h"
#include"Player/PlayerBase.h"
#include"Cursor/Cursor.h"
#include"UI/UIManager.h"
#include"Pch.h"
#include"Application/keyinput.h"

void C_Armory::Init(C_PlayerBase* a_pPlayer, C_Cursor* a_pCursor,C_UIManager* a_pUIManager)
{
	m_pPlayer = a_pPlayer;
	m_pCursor = a_pCursor;
	m_pUIManager = a_pUIManager;
	m_tmpTex.CreateRenderTarget(1280, 720, DXGI_FORMAT_R8G8B8A8_UNORM);
	std::string path= "Src/Player/Gear/ArmoryTexture/";
	m_ArmoryBackTex.Load(path + "amm.png");
	m_gearNullTex.Load(path + "gearNull.png");
	m_gearRockTex.Load(path + "gearRock.png");
	m_gearFrameTex.Load(path + "gearFrame.png");
	m_gearFrameGTex.Load(path + "gearFrameG.png");
	m_playerTex.Load(path + "player1.png");
	m_QUiTex.Load(path + "QUi.png");
	m_EUiTex.Load(path + "EUi.png");
	m_gearExplanationBoxTex.Load(path + "gearExplanationBox.png");
	m_gearExpIconStetusBackTex.Load(path + "gearExpIconStetusBack.png");
	m_gearNameTestTex.Load(path + "gear.Name.png");
	m_starDustTex.Load(path + "stardust.png");
	m_starDustBackTex.Load(path + "stardustBack.png");
	m_unlockTex.Load(path + "unlock.png");
	m_scrollBarTex.Load(path + "scrollBar.png");

	for (int i = 0; i < m_GearStatusNum; i++)
	{
		m_StatusExplanationTex[i].Load(path + "statusExplain" + std::to_string(i + 1) + ".png");
	}

	m_armoryPos = { 0,0 };
	m_bMouseLongPressGear[0] = false;
	m_gearPosGap = { 0, 0 };
	int j = 0;
	int w = 0;
	for (int i = 1; i < m_GearNum; i++)
	{
		m_bGearOpen[i] = true;
		m_bMouseLongPressGear[i] = false;
		m_gearTex[i].Load(path + "gear" + std::to_string(i) + ".png");
		m_gearPos[i] = { (float)(105 + j * 85), (float)(210 - w * 70) }; // 位置設定
		m_gearPosBase[i] = m_gearPos[i];
		j++;
		if (j >= 6) {
			j = 0;
			w++;
		}
	}
	
	for(int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		static int j = 0;
		static int w = 0;
		//m_playerGear[i].bGearOpen = false;
		m_playerGear[i].index = 0;
		m_playerGearPrice[i] = 50 * (i + 1);
		if (i < 2) {
			m_playerGear[i].pos.x = m_playerPos.x - 130;
			m_playerGear[i].size = { 1.5f, 1.5f };
		}
		else if (i < 5) {
			m_playerGear[i].pos.x = m_playerPos.x + 170;
			m_playerGear[i].size = { 1.0f, 1.0f };
		}
		else if (i < 8){
			m_playerGear[i].pos.x = m_playerPos.x + 250;
			m_playerGear[i].size = { 1.0f, 1.0f };
		}
		m_playerGear[i].pos = { (m_playerGear[i].pos.x), (float)(180 - j * 75*m_playerGear[i].size.y)}; //位置設定
		m_playerGear[i].PricePos = { (m_playerGear[i].pos.x), (float)(m_playerGear[i].pos.y + 75*m_playerGear[i].size.y) }; // 仮の位置設定
		m_bMouseLongPressPlayerGear[i] = false;
		j++;
		if (i == 1||i==4||i==7) {	
			j = 0;
			w++;
		}
	}

	//デバックギアロック確認用
	//m_playerGear[0].bGearOpen = true;
	//m_playerGear[1].bGearOpen = true;
	//m_playerGear[2].bGearOpen = true;
	//m_playerGear[3].bGearOpen = true;
	//m_playerGear[4].bGearOpen = true;
	//m_playerGear[5].bGearOpen = true;

	for (int i = 0; i < m_GearStatusNum; i++)
	{
		static int j = 0;
		static int w = 0;
		m_gearStatusPos[i] = { (float)(-380)+w*258, (float)(-58 - j * 48)	}; // 位置設定
		//ステータスUIの初期化
		m_iconPos[i] = { (m_gearStatusPos[i].x - 132), (m_gearStatusPos[i].y) }; // 位置設定
		m_gearStatusTex[i].Load(path + "status" + std::to_string(i+1) + ".png");
		j++;
		if (j >= 5) {
			j = 0;
			w++;
		}
	}
	//ギア説明UIの初期化
	m_gearExplanationBoxIndex = 3;
}

void C_Armory::Update()
{
	DisplayArmory();
	StarDustManagement();
	
	if (!m_bArmoryOpen)return;
	m_mousePos = m_pCursor->GetMousePos();
	MouseModeUpdate();
	//MouseSetGear();
	GearScrollUpdate();
	GearUnlockUpdate();
	//CreateGearStatusUI();
	ChangeGearExplanationBoxIndex();
	//CreateGearExplanationUI();

	MouseLongPressCheckUpdate();

	MatrixUpdate();
}

void C_Armory::Draw()
{
	if(!m_bArmoryOpen) return;
	//枠
	SHADER.m_spriteShader.SetMatrix(m_Mat);
	Math::Rectangle srcRect = { 0,0,1280,720 };	//テクスチャ座標
	Math::Color color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_ArmoryBackTex, 0, 0, &srcRect, &color);

	//星屑（通貨）
	Math::Vector2 size = { 0.5f,0.5f };
	DrawTexFromTex(&m_starDustBackTex, { m_starDustPos.x + 35, m_starDustPos.y }, { 0.8f, 0.6f }, 0, color);
	DrawTexFromTex(&m_starDustTex, { m_starDustPos.x, m_starDustPos.y }, size, 0, color);
	m_pUIManager->CreateGearStatusUI("starDust",m_starDust, { m_starDustPos.x + 70, m_starDustPos.y }, size, { 1., 0., 1., 1. }, { 0, 0, 0, 1 }, 2.0f, false, false);
	if (m_pUIManager->GetNumberUIMap("starDust") != nullptr) {
		m_pUIManager->GetNumberUIMap("starDust")->Draw();
	}
	//プレイヤー
	SHADER.m_spriteShader.SetMatrix(m_playerMat);
	srcRect =  { 0, 600, 600, 600 };	//テクスチャ座標
	color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_playerTex, 0, 0, &srcRect, &color);

	//ギア(プレイヤーが装備している)
	for (int i = 0; i < PLAYER_GEAR_NUM; i++) {
		if (!m_pPlayer->GetPlayerGearOpen(i)) {
			SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
			srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
			SHADER.m_spriteShader.DrawTex(&m_gearRockTex, 0, 0, &srcRect, &color);
		}
		else if (m_playerGear[i].index <= 0 || m_playerGear[i].index > m_GearNum)
		{
			//SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
			//srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
			//SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
			DrawTexFromTex(&m_gearNullTex, { m_playerGear[i].pos.x, m_playerGear[i].pos.y }, m_playerGear[i].size, 0, color);
		}
		else
		{
			//ギアの描画(発動のみサイズ変更予定)
			if (i < 2) {
				DrawTexFromTex(&m_gearTex[m_playerGear[i].index], { m_playerGear[i].pos.x, m_playerGear[i].pos.y }, m_playerGear[i].size, 0, color);
			}
			else {
				SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
				srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
				SHADER.m_spriteShader.DrawTex(&m_gearTex[m_playerGear[i].index], 0, 0, &srcRect, &color);
			}
		}
		//ギアの枠
		SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
		srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
		if (i == 0|| i == 1) {
			//SHADER.m_spriteShader.DrawTex(&m_gearFrameGTex, 0, 0, &srcRect, &color);
			DrawTexFromTex(&m_gearFrameGTex, { m_playerGear[i].pos.x, m_playerGear[i].pos.y }, m_playerGear[i].size, 0, color);
		}
		else
		{
			SHADER.m_spriteShader.DrawTex(&m_gearFrameTex, 0, 0, &srcRect, &color);
		}
		color = { 1 ,1 ,1 ,1 };
		if(i==0)DrawTexFromTex(&m_QUiTex, {m_playerGear[i].pos.x, m_playerGear[i].pos.y+36*m_playerGear[i].size.y}, m_playerGear[i].size, 0, color);
		if(i==1)DrawTexFromTex(&m_EUiTex, {m_playerGear[i].pos.x, m_playerGear[i].pos.y+36*m_playerGear[i].size.y}, m_playerGear[i].size, 0, color);
		color = { 1,1,1,1 };
	}


	//ギアのアンロック描画
	for (int i = 0; i < PLAYER_GEAR_NUM; i++) {
		if (m_bUnlockPlayerGear[i]) {
			DrawTexFromTex(&m_unlockTex, { m_playerGear[i].PricePos.x, m_playerGear[i].PricePos.y }, 1.0, 0, color);
			SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
			//SHADER.m_spriteShader.DrawBox(m_playerGear[i].pos.x-33, m_playerGear[i].pos.y-25, 28, 10, &color, true);
			//SHADER.m_spriteShader.DrawBox(m_playerGear[i].pos.x+33, m_playerGear[i].pos.y-25, 28, 10, &color, true);
			//星屑(解放費用)
			Math::Vector2 size = { 0.8f,0.8f };
			//DrawTexFromTex(&m_starDustBackTex, { m_playerGear[i].pos.x, m_playerGear[i].pos.y }, { 0.8f, 0.6f }, 0, color);
			DrawTexFromTex(&m_starDustTex, { m_playerGear[i].PricePos.x - 40, m_playerGear[i].PricePos.y + 15 }, size, 0, color);
			m_pUIManager->CreateGearStatusUI("playerGearPrice",m_playerGearPrice[i], { m_playerGear[i].PricePos.x + 40, m_playerGear[i].PricePos.y + 15 }, size, { 1., 0., 1., 1. }, { 0, 0, 0, 1 }, 2.0f, false, false);
			if (m_pUIManager->GetNumberUIMap("playerGearPrice") != nullptr) {
				m_pUIManager->GetNumberUIMap("playerGearPrice")->Draw();
			}
		}
	}

	////ギア選択用
	//color = { 1,1,1,1 };
	//for (int i = 1; i < m_GearNum; i++)
	//{
	//	SHADER.m_spriteShader.SetMatrix(m_gearMat[i]);
	//	srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
	//	
	//	if(m_bGearOpen[i])
	//	{
	//		SHADER.m_spriteShader.DrawTex(&m_gearTex[i], 0, 0, &srcRect, &color);
	//	}
	//	else
	//	{
	//		SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
	//	}
	//	srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
	//	SHADER.m_spriteShader.DrawTex(&m_gearFrameTex, 0, 0, &srcRect, &color);
	//}

	DynamicDraw2D();
	srcRect = { 0, 114, 1280, 321 };	//テクスチャ座標
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	SHADER.m_spriteShader.DrawTex(&m_tmpTex, 0, static_cast<int>(SCREEN_HEIGHT / 2 - srcRect.y - srcRect.height / 2), &srcRect, &color);
	//DrawTexFromTex(&m_tmpTex, { 0, 0 }, 1.0, 0, { 1, 1, 1, 1 });

	//ギアステータスUI
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		SHADER.m_spriteShader.SetMatrix(m_gearStatusMat[i]);
		srcRect = { 0, 0, 34, 34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearStatusTex[i], 0, 0, &srcRect, &color);
		if (ButtonCheck(m_iconPos[i], { 34, 34 }))
		{
			DrawTexFromTex(&m_StatusExplanationTex[i], { m_iconPos[i].x, m_iconPos[i].y+34 }, 1.0, 0, color);
		}
	}
	CreateGearStatusUI();

	//ギア説明UI
	color = { 1 , 1 , 1 ,1 };
	srcRect = { 0, 0, 600, 300 };
	SHADER.m_spriteShader.SetMatrix(m_gearExplanationBoxMat);
	//SHADER.m_spriteShader.DrawBox(m_gearDescriptionPos.x, m_gearDescriptionPos.y, 250, 100, &color, true);
	SHADER.m_spriteShader.DrawTex(&m_gearExplanationBoxTex, 0, 0, &srcRect, &color);
	//ギア説明UIのステータス背景描画
	//SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	//SHADER.m_spriteShader.DrawBox(m_gearExpIconStetusBackPos.x, m_gearExpIconStetusBackPos.y, 65, 70, &color, true);
	DrawTexFromTex(&m_gearExpIconStetusBackTex, { m_gearExpIconStetusBackPos.x, m_gearExpIconStetusBackPos.y }, { 1.0, 0.85 }, 0, color);
	//ギア名の描画
	DrawTexFromTex(&m_gearNameTestTex, { m_gearNamePos.x, m_gearNamePos.y }, 1.0, 0, color);
	//ギア説明UIのアイコン描画
	size = { 1.8, 1.8 };
	DrawTexFromTex(&m_gearTex[m_gearExplanationBoxIndex], { m_gearExpIconPos.x, m_gearExpIconPos.y }, size, 0, color);
	DrawTexFromTex(&m_gearFrameTex, { m_gearExpIconPos.x, m_gearExpIconPos.y }, size, 0, color);
	//ギア説明UIステータスUIのアイコン描画
	size = { 1.0, 1.0 };
	int count = 0;
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		if (m_gearStatusIconDrowFlg[i])
		{
			DrawTexFromTex(&m_gearStatusTex[i], { m_gearStatusIconPos[count].x, m_gearStatusIconPos[count].y }, size, 0, color);
			count++;
		}
	}
	CreateGearExplanationUI();

	//スクロールバーの描画
	DrawTexFromTex(&m_scrollBarTex, { m_scrollBarPos.x, m_scrollBarPos.y }, 1.0, 0, { 1, 1, 1, 1 });
	//DrawTexFromTex(&m_ArmoryBackTex, { (m_scrollBarPosTop.x + m_scrollBarPosBottom.x) / 2, (m_scrollBarPosTop.y + m_scrollBarPosBottom.y) / 2 }, 1.0, 0, { 1, 1, 1, 1 });


	//マウスカーソル
	if (m_bMouseLongPress) {
		for (int i = 0;i < m_GearNum;i++)
		{
			if (m_bMouseLongPressGear[i])
			{
				for (int j = 0; j < PLAYER_GEAR_NUM; j++) {
					if (ButtonCheck(m_playerGear[j].pos, { 64, 64 }))
					{
						color = { 1,1,1,0.6 };
						DrawTexFromTex(&m_gearTex[i], { m_playerGear[j].pos.x, m_playerGear[j].pos.y }, m_playerGear[j].size,0,color);
						goto MouseDrawEND;
					}
				}
				srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
				color = { 1,1,1,0.6 };
				SHADER.m_spriteShader.SetMatrix(m_mouseLongPressMat);
				SHADER.m_spriteShader.DrawTex(&m_gearTex[i], 0, 0, &srcRect, &color);
				goto MouseDrawEND;
			}
		}
		for(int i=0;i<PLAYER_GEAR_NUM;i++)
		{
			if (m_bMouseLongPressPlayerGear[i]) {
				for (int j = 0; j < PLAYER_GEAR_NUM; j++) {
					if (ButtonCheck(m_playerGear[j].pos, { 64, 64 }))
					{
						color = { 1,1,1,0.6 };
						DrawTexFromTex(&m_gearTex[m_playerGear[i].index], { m_playerGear[j].pos.x, m_playerGear[j].pos.y }, 1.0, 0, color);
						goto MouseDrawEND;
					}
				}
				srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
				color = { 1,1,1,0.6 };
				SHADER.m_spriteShader.SetMatrix(m_mouseLongPressMat);
				SHADER.m_spriteShader.DrawTex(&m_gearTex[m_playerGear[i].index], 0, 0, &srcRect, &color);
				goto MouseDrawEND;
			}
		}
	}
MouseDrawEND:;
}

void C_Armory::Release()
{
	m_ArmoryBackTex.Release();
	m_playerTex.Release();
	for (int i = 0; i < m_GearNum; i++)
	{
		m_gearTex[i].Release();
	}
	m_gearNullTex.Release();
	m_gearFrameTex.Release();
	m_gearFrameGTex.Release();
	m_playerTex.Release();
	m_QUiTex.Release();
	m_EUiTex.Release();
	m_gearExplanationBoxTex.Release();
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		m_gearStatusTex[i].Release();
	}
	m_gearExpIconStetusBackTex.Release();
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		m_StatusExplanationTex[i].Release();
	}
	m_starDustTex.Release();
	m_starDustBackTex.Release();
	m_unlockTex.Release();
	m_scrollBarTex.Release();
}

void C_Armory::DisplayArmory()
{
	m_keyDownCount++;
	if (GetAsyncKeyState(VK_TAB) & 0x8000 && !m_keyDown) {
		if (m_bArmoryOpen) {
			ReflectGear();
			MouseIndexDelete();
			m_pPlayer->StatusUpdate();
			m_pPlayer->SetHP(m_pPlayer->GetMAXHP());
			m_pCursor->SetCursorMode(E_CursorMode::normal);
			m_pUIManager->ClearPlayerStatusChips();
		}
		else
		{
			for (int i = 0; i < PLAYER_GEAR_NUM; i++) {
				if (m_pPlayer->GetGear(i)->get() != nullptr) m_playerGear[i].index = m_pPlayer->GetGear(i)->get()->GetGearNumber();
				else m_playerGear[i].index = 0;
			}
			m_pUIManager->ClearPlayerStatusChips();
			m_pCursor->SetCursorMode(E_CursorMode::hand);
		}
		m_bArmoryOpen = !m_bArmoryOpen;
		m_keyDown = true;
		m_keyDownCount = 0;
	}
	else if(m_keyDownCount > 10){
		m_keyDown = false;
		//ReflectGear();
	}
}

//ギアの変更結果をプレイヤーに反映させる
void C_Armory::ReflectGear()
{
	//ギアの装備
	for (int i = 0; i < PLAYER_GEAR_NUM; i++) {

		//装備が同じなら処理を飛ばす
		auto& gear = *m_pPlayer->GetGear(i);
		if(gear&&gear->GetGearNumber() == m_playerGear[i].index) continue;

		switch (m_playerGear[i].index)
		{
		case C_Gear0::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear0>());
			break;
		case C_Gear1::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear1>());
			break;
		case C_Gear2::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear2>());
			break;
		case C_Gear3::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear3>());
			break;
		case C_Gear4::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear4>());
			break;
		case C_Gear5::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear5>());
			break;
		case C_Gear6::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear6>());
			break;
		case C_Gear7::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear7>());
			break;
		case C_Gear8::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear8>());
			break;
		case C_Gear9::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear9>());
			break;
		case C_Gear10::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear10>());
			break;
		case C_Gear11::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear11>());
			break;
		case C_Gear12::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear12>());
			break;
		case C_Gear13::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear13>());
			break;
		case C_Gear14::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear14>());
			break;
		case C_Gear15::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear15>());
			break;
		case C_Gear16::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear16>());
			break;
		case C_Gear17::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear17>());
			break;
		case C_Gear18::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear18>());
			break;
		case C_Gear19::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear19>());
			break;
		case C_Gear20::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear20>());
			break;
		case C_Gear21::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear21>());
			break;
		case C_Gear22::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear22>());
			break;
		case C_Gear23::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear23>());
			break;
		case C_Gear24::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear24>());
			break;
		case C_Gear25::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear25>());
			break;
		case C_Gear26::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear26>());
			break;
		case C_Gear27::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear27>());
			break;
		case C_Gear28::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear28>());
			break;
		case C_Gear29::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear29>());
			break;
		case C_Gear30::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear30>());
			break;
		case C_Gear32::Number:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear32>());
			break;
		default:
			m_pPlayer->SetPlayerGear(i, std::make_unique<C_Gear0>());
			break;
		}
	}
	
}

void C_Armory::MatrixUpdate()
{
	//行列合成
	//枠用
	m_transMat = Math::Matrix::CreateTranslation(
		m_armoryPos.x, m_armoryPos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
	m_Mat = m_scaleMat * m_transMat;

	//プレイヤー用
	m_transMat = Math::Matrix::CreateTranslation(
		m_playerPos.x, m_playerPos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0 / 2.5, 1.0 / 2.5, 1.0f);
	m_playerMat = m_scaleMat * m_transMat;

	//マウスカーソル用
	m_transMat = Math::Matrix::CreateTranslation(
		m_mousePos.x, m_mousePos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
	m_mouseLongPressMat = m_scaleMat * m_transMat;


	//ギア(プレイヤーが装備している)
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		m_transMat = Math::Matrix::CreateTranslation(
			m_playerGear[i].pos.x, m_playerGear[i].pos.y, 0);
		m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
		m_playerGear[i].matrix = m_scaleMat * m_transMat;
	}	

	//ギア選択用
	for (int i = 0; i < m_GearNum; i++)
	{
		m_transMat = Math::Matrix::CreateTranslation(
			m_gearPos[i].x, m_gearPos[i].y, 0);
		m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
		m_gearMat[i] = m_scaleMat * m_transMat;
	}

	//ギアステータスUI用
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		Math::Vector2 size = { 1.0f, 1.0f };
		m_transMat = Math::Matrix::CreateTranslation(
			m_iconPos[i].x, m_iconPos[i].y, 0);
		m_scaleMat = Math::Matrix::CreateScale(size.x, size.y, 1.0f);
		m_gearStatusMat[i] = m_scaleMat * m_transMat;
	}

	//ギア説明UI用
	m_transMat = Math::Matrix::CreateTranslation(
		m_gearDescriptionPos.x, m_gearDescriptionPos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
	m_gearExplanationBoxMat = m_scaleMat * m_transMat;

}

void C_Armory::MouseModeUpdate()
{
	//if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {}else m_bMouseDown = false;

	////ギアどうしを入れ替える処理
	//if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown) {
	//	if (m_mouseMode != Normal) {
	//		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	//		{
	//			if (i == m_mouseMode) continue;
	//			if (ButtonCheck(m_playerGear[i].pos, { 64, 64 }))
	//			{
	//				m_bMouseDown = true;
	//				//std::swap(m_playerGear[i].index, m_playerGear[j].index);
	//				int tempIndex = m_playerGear[i].index;
	//				m_playerGear[i].index = m_playerGear[m_mouseMode].index;
	//				m_playerGear[m_mouseMode].index = tempIndex;
	//				m_mouseMode = Normal;
	//				break;
	//			}

	//		}
	//	}
	//}

	//マウスモードの切り替え
	//if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown) {
	//	m_bMouseDown = true;
	//	if (ButtonCheck(m_playerGear[0].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearA;
	//		goto END;
	//	}
	//	else if (ButtonCheck(m_playerGear[1].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearB;
	//		goto END;
	//	}
	//	else if (ButtonCheck(m_playerGear[2].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearC;
	//		goto END;
	//	}
	//	else if (ButtonCheck(m_playerGear[3].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearD;
	//		goto END;
	//	}
	//	else if (ButtonCheck(m_playerGear[4].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearE;
	//		goto END;
	//	}
	//	else if (ButtonCheck(m_playerGear[5].pos, { 64, 64 }))
	//	{
	//		m_mouseMode = SetGearF;
	//		goto END;
	//	}

	//	for (int i = 0; i < m_GearNum; i++) {
	//		if (ButtonCheck(m_gearPos[i], { 64, 64 }))
	//		{
	//			goto END;
	//		}
	//	}

	//	m_mouseMode = Normal;
	//	
	//END:;
	//}
	
}

//ギアの長押し処理
void C_Armory::MouseLongPressCheckUpdate()
{
	if (m_bUnlockPGear)return;
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) 
	{
		for(int i = 1; i < m_GearNum; i++)
		{
			if(!m_bMouseLongPressGear[i]&&!m_bMouseLongPress)
			{
				//ギアの長押し判定
				if (ButtonCheck(m_gearPos[i], { 64, 64 })&&m_mousePos.y<=m_scrollMaxTop+32&&m_mousePos.y>=m_scrollMaxBottom-32)
				{
					m_bMouseLongPressGear[i] = true;
					m_bMouseLongPress = true;
					m_pCursor->SetCursorMode(E_CursorMode::grasp);
					return;
				}
			}
		}
		for(int i = 0; i < PLAYER_GEAR_NUM; i++)
		{
			if(!m_bMouseLongPressPlayerGear[i]&&!m_bMouseLongPress&&m_playerGear[i].index != 0)
			{
				//ギアの長押し判定
				if (ButtonCheck(m_playerGear[i].pos, { 64*m_playerGear[i].size.x, 64*m_playerGear[i].size.y }))
				{
					m_bMouseLongPressPlayerGear[i] = true;
					m_bMouseLongPress = true;
					m_pCursor->SetCursorMode(E_CursorMode::grasp);
					return;
				}
			}
		}
	}
	else
	{
		for (int i = 0; i < m_GearNum; i++)
		{
			if (m_bMouseLongPressGear[i])
			{
				for (int j = 0; j < PLAYER_GEAR_NUM; j++) {
					if (ButtonCheck(m_playerGear[j].pos, { 64*m_playerGear[j].size.x, 64*m_playerGear[j].size.y })&&m_pPlayer->GetPlayerGearOpen(j))
					{
						for (int t = 0; t < PLAYER_GEAR_NUM; t++)
						{
							if (m_playerGear[t].index == i) {
								std::swap(m_playerGear[t].index, m_playerGear[j].index);
								m_playerGear[j].index = i;
								ReflectGear();
								m_bMouseLongPressGear[i] = false;
								m_bMouseLongPress = false;
								m_pCursor->SetCursorMode(E_CursorMode::hand);
								return;
							}
						}
						m_playerGear[j].index = i;
						m_bMouseLongPressGear[i] = false;
						m_bMouseLongPress = false;
						m_pCursor->SetCursorMode(E_CursorMode::hand);
						ReflectGear();
						return;
					}
				}
				m_bMouseLongPressGear[i] = false;
				m_bMouseLongPress = false;
				m_pCursor->SetCursorMode(E_CursorMode::hand);
			}
		}
		//プレイヤーが装備しているギアの長押し処理
		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
		{
			if (m_bMouseLongPressPlayerGear[i]) {
				if(ButtonCheck(m_playerGear[i].pos, { 64*m_playerGear[i].size.x, 64*m_playerGear[i].size.y }))
				{
					m_bMouseLongPressPlayerGear[i] = false;
					m_bMouseLongPress = false;
					m_pCursor->SetCursorMode(E_CursorMode::hand);
					return;
				}
				else
				{
					for(int j = 0; j < PLAYER_GEAR_NUM; j++)
					{
						if (ButtonCheck(m_playerGear[j].pos, { 64*m_playerGear[j].size.x, 64*m_playerGear[j].size.y })&&m_pPlayer->GetPlayerGearOpen(j)) {
							//プレイヤーが装備しているギア同士の入れ替え
							std::swap(m_playerGear[i].index, m_playerGear[j].index);
							m_bMouseLongPressPlayerGear[i] = false;
							m_bMouseLongPress = false;
							m_pCursor->SetCursorMode(E_CursorMode::hand);
							return;
						}
					}
					m_playerGear[i].index = 0;
					m_bMouseLongPressPlayerGear[i] = false;
					m_bMouseLongPress = false;
					m_pCursor->SetCursorMode(E_CursorMode::hand);
					ReflectGear();
					return;
				}
			}
		}
	}
}

void C_Armory::DynamicDraw2D()
{
	//描画先を黒でクリア
	m_tmpTex.ClearRenerTarget(Math::Color(0, 0, 0, 0));
	//描画先をレンダーターゲット用テクスチャへ切り替え
	m_tmpTex.SetRenderTarget();
	//ギア選択用
	Math::Color color = { 1,1,1,1 };
	for (int i = 1; i < m_GearNum; i++)
	{
		SHADER.m_spriteShader.SetMatrix(m_gearMat[i]);
		Math::Rectangle srcRect = { 0, 0, 56, 56 };	//テクスチャ座標

		if (m_bGearOpen[i])
		{
			SHADER.m_spriteShader.DrawTex(&m_gearTex[i], 0, 0, &srcRect, &color);
		}
		else
		{
			SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
		}
		srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearFrameTex, 0, 0, &srcRect, &color);
	}
	//描画先をバックバッファに切り替え
	D3D.SetBackBuffer();
}

//void C_Armory::MouseSetGear()
//{
//	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 ) {
//		m_bMouseDown = true;
//		//ギア設定時の処理
//		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
//		{
//			if (i != m_mouseMode)continue;
//			for (int j = 1; j < m_GearNum; j++)
//			{
//				if (ButtonCheck(m_gearPos[j], { 64, 64 }))
//				{	
//					for(int t = 0; t < PLAYER_GEAR_NUM; t++)
//					{
//						if (m_playerGear[t].index == j) {
//							std::swap(m_playerGear[t].index, m_playerGear[i].index);
//							m_mouseMode = Normal;
//							return;
//						}
//					}
//					m_playerGear[i].index = j;
//					m_mouseMode = Normal;
//					ReflectGear();
//					break;
//				}
//			}
//		}
//	}
//
//	
//}

void C_Armory::GearSetCheck()
{

}

void C_Armory::MouseIndexDelete()
{
	for (int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		if (m_bMouseLongPressPlayerGear[i]) {
			m_playerGear[i].index = 0;
			m_bMouseLongPressPlayerGear[i] = false;
			m_bMouseLongPress = false;
			return;
		}
	}
	for(int i = 0; i < m_GearNum; i++)
	{
		if (m_bMouseLongPressGear[i]) {
			m_playerGear[i].index = 0;
			m_bMouseLongPressGear[i] = false;
			m_bMouseLongPress = false;
			return;
		}
	}
}

bool C_Armory::ButtonCheck(Math::Vector2 a_pos, Math::Vector2 a_size)
{
	if (m_mousePos.x > a_pos.x - a_size.x / 2 && m_mousePos.x < a_pos.x + a_size.x / 2 &&
		m_mousePos.y > a_pos.y - a_size.y / 2 && m_mousePos.y < a_pos.y + a_size.y / 2)
	{
		return true;
	}

	return false;
}

void C_Armory::CreateGearStatusUI()
{
	m_pPlayer->StatusUpdate();
	m_gearStatusSum = m_pPlayer->GetBaseStatus();
	//装備の増加ステータス表示
	Math::Vector2 size = { 0.9f, 0.9f };
	//MaxHP
	//m_pUIManager->CreateGearStatusUI(m_gearStatusSum.maxHp, m_gearStatusPos[0], size, {0.196, 0.803, 0.196, 1}, {0, 0, 0, 1}, 2.0f, false, false);
	m_pUIManager->CreateGearStatusUI("maxHp",m_gearStatusSum.maxHp, m_gearStatusPos[0], size, m_statusColor[E_StatusUI::maxHp], {0, 0, 0, 1}, 2.0f, false, false);
	m_pUIManager->GetNumberUIMap("maxHp")->Draw();
	//HPRegene
	m_pUIManager->CreateGearStatusUI("hpRegene",m_gearStatusSum.hpRegene, m_gearStatusPos[1], size, m_statusColor[E_StatusUI::hpRegene], {0, 0, 0, 1}	, 2.0f, true, false);
	m_pUIManager->GetNumberUIMap("hpRegene")->Draw();
	//Atk{1, 0.647, 0, 1}
	m_pUIManager->CreateGearStatusUI("atk",m_gearStatusSum.atk, m_gearStatusPos[2], size, m_statusColor[E_StatusUI::atk], {0, 0, 0, 1}	, 2.0f, false, false);
	m_pUIManager->GetNumberUIMap("atk")->Draw();
	//def
	m_pUIManager->CreateGearStatusUI("def",m_gearStatusSum.def, m_gearStatusPos[3], size, m_statusColor[E_StatusUI::def], {0, 0, 0, 1}, 2.0f, false, false);
	m_pUIManager->GetNumberUIMap("def")->Draw();
	//スキルヘイスト
	m_pUIManager->CreateGearStatusUI("skillHaste",m_gearStatusSum.skillHaste, m_gearStatusPos[4], size, m_statusColor[E_StatusUI::sukillHaste], {0, 0, 0, 1}	, 2.0f, false, false);
	m_pUIManager->GetNumberUIMap("skillHaste")->Draw();
	
	//Increased ASP
	if (m_gearStatusSum.increasedASP >= 0)
	{
		m_pUIManager->CreateGearStatusUI("increasedASP", m_gearStatusSum.increasedASP, m_gearStatusPos[5], size, m_statusColor[E_StatusUI::increasedASP], { 0, 0, 0, 1 }, 2.0f, false, true);
	}
	else if (m_gearStatusSum.increasedASP < 0)
	{
		m_pUIManager->CreateGearStatusUI("increasedASP", m_gearStatusSum.increasedASP, m_gearStatusPos[5], size, m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
	}
	m_pUIManager->GetNumberUIMap("increasedASP")->Draw();
	//Critical Rate
	m_pUIManager->CreateGearStatusUI("crtRate",m_gearStatusSum.crtRate, m_gearStatusPos[6], size, m_statusColor[E_StatusUI::crtRate], {0, 0, 0, 1}	, 2.0f, false, true);
	m_pUIManager->GetNumberUIMap("crtRate")->Draw();
	//Life Steal { 1,0.27f,0,1 }
	m_pUIManager->CreateGearStatusUI("lifStl",m_gearStatusSum.lifStl, m_gearStatusPos[7], size, m_statusColor[E_StatusUI::lifStl], { 0, 0, 0, 1 }, 2.0f, false, true);
	m_pUIManager->GetNumberUIMap("lifStl")->Draw();
	//移動速度UP{0.876, 1, 1, 1}
	if (m_gearStatusSum.msUP >= 0)
	{
		m_pUIManager->CreateGearStatusUI("msUP", m_gearStatusSum.msUP, m_gearStatusPos[8], size, m_statusColor[E_StatusUI::msUP], { 0, 0, 0, 1 }, 2.0f, false, true);
	}
	else if (m_gearStatusSum.msUP < 0)
	{
		m_pUIManager->CreateGearStatusUI("msUP", m_gearStatusSum.msUP, m_gearStatusPos[8], size, m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
	}
	m_pUIManager->GetNumberUIMap("msUP")->Draw();
	
	//状態異常耐性は未実装
	//m_pUIManager->CreateGearStatusUI(m_gearStatusSum.effectResistance, m_gearStatusPos[9], size, { 0.549, 0.458, 0.788, 1 }, { 0, 0, 0, 1 }, 2.0f, false, true);
	//ドロップ率UPは未実装
	//m_pUIManager->CreateGearStatusUI(m_gearStatusSum.dropRateBoostP, m_gearStatusPos[10], size, { 0.443, 0.172, 0.411, 1 }, { 0, 0, 0, 1 }, 2.0f, false, true);
	//ドロップ率UP
	m_pUIManager->CreateGearStatusUI("skillDamageBoostP",m_gearStatusSum.skillDamageIncreaseP, m_gearStatusPos[9], size, m_statusColor[E_StatusUI::skillDamageIncreaseP], { 0, 0, 0, 1 }, 2.0f, false, true);
	m_pUIManager->GetNumberUIMap("skillDamageBoostP")->Draw();
}

void C_Armory::CreateGearExplanationUI()
{
	if (m_gearExplanationBoxIndex > m_GearNum)return;
	//ギアステータス確認用ギアポインタ生成
	m_pGearExplanationIcon.reset();
	m_pGearExplanationIcon = nullptr;
	switch (m_gearExplanationBoxIndex)
	{
	case C_Gear0::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear0>();
		break;
	case C_Gear1::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear1>();
		break;
	case C_Gear2::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear2>();
		break;
	case C_Gear3::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear3>();
		break;
	case C_Gear4::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear4>();
		break;
	case C_Gear5::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear5>();
		break;
	case C_Gear6::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear6>();
		break;
	case C_Gear7::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear7>();
		break;
	case C_Gear8::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear8>();
		break;
	case C_Gear9::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear9>();
		break;
	case C_Gear10::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear10>();
		break;
	case C_Gear11::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear11>();
		break;
	case C_Gear12::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear12>();
		break;
	case C_Gear13::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear13>();
		break;
	case C_Gear14::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear14>();
		break;
	case C_Gear15::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear15>();
		break;
	case C_Gear16::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear16>();
		break;
	case C_Gear17::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear17>();
		break;
	case C_Gear18::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear18>();
		break;
	case C_Gear19::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear19>();
		break;
	case C_Gear20::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear20>();
		break;
	case C_Gear21::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear21>();
		break;
	case C_Gear22::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear22>();
		break;
	case C_Gear23::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear23>();
		break;
	case  C_Gear24::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear24>();
		break;
	case C_Gear25::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear25>();
		break;
	case C_Gear26::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear26>();
		break;
	case C_Gear27::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear27>();
		break;
	case C_Gear28::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear28>();
		break;
	case C_Gear29::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear29>();
		break;
	case C_Gear30::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear30>();
		break;
	case C_Gear32::Number:
		m_pGearExplanationIcon = std::make_unique<C_Gear32>();
		break;
	default:
		m_pGearExplanationIcon = std::make_unique<C_Gear0>();
		break;
	}

	if (m_pGearExplanationIcon)
	{
		//ギアステータス確認用ギアポインタ初期化
		m_pGearExplanationIcon->Init(m_pPlayer, m_pUIManager);
	}
	else
	{
		//nullptrの場合
		return;
	}

	for (int i = 0; i < m_GearStatusNum; i++)
	{
		m_gearStatusIconDrowFlg[i] = false;
	}

	S_Status gearStatus = m_pGearExplanationIcon->GetGearStatus();
	int stc = 0;
	Math::Vector2 size = { 0.8f, 0.8f };
	float dif = 33.0f;
	float xdif = 90.0f;
	string str = "GearStatusExplanation";
	//MaxHP
	if (gearStatus.maxHp > 0) {
		m_pUIManager->CreateGearStatusUI(str+"maxHp",gearStatus.maxHp, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::maxHp], { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::maxHp] = true;
		m_pUIManager->GetNumberUIMap(str + "maxHp")->Draw();
		stc++;
	}
	else if(gearStatus.maxHp < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "maxHp", gearStatus.maxHp, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::maxHp] = true;
		m_pUIManager->GetNumberUIMap(str + "maxHp")->Draw();
		stc++;
	}
	//HPRegene
	if (gearStatus.hpRegene > 0) {
		m_pUIManager->CreateGearStatusUI(str+"hpRegene",gearStatus.hpRegene, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::hpRegene], { 0, 0, 0, 1 }, 2.0f, true, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::hpRegene] = true;
		m_pUIManager->GetNumberUIMap(str + "hpRegene")->Draw();
		stc++;
	}else if(gearStatus.hpRegene < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "hpRegene", gearStatus.hpRegene, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, true, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::hpRegene] = true;
		m_pUIManager->GetNumberUIMap(str + "hpRegene")->Draw();
		stc++;
	}
	//Attack
	if (gearStatus.atk > 0) {
		m_pUIManager->CreateGearStatusUI(str+"atk",gearStatus.atk, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::atk], { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::atk] = true;
		m_pUIManager->GetNumberUIMap(str + "atk")->Draw();
		stc++;
	}else if(gearStatus.atk < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "atk", gearStatus.atk, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::atk] = true;
		m_pUIManager->GetNumberUIMap(str + "atk")->Draw();
		stc++;
	}
	//Def
	if (gearStatus.def > 0) {
		m_pUIManager->CreateGearStatusUI(str+"def",gearStatus.def, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::def], { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::def] = true;
		m_pUIManager->GetNumberUIMap(str + "def")->Draw();
		stc++;
	}else if(gearStatus.def < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "def", gearStatus.def, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::def] = true;
		m_pUIManager->GetNumberUIMap(str + "def")->Draw();
		stc++;
	}
	//スキルヘイスト
	if (gearStatus.skillHaste > 0) {
		m_pUIManager->CreateGearStatusUI(str+"skillHaste",gearStatus.skillHaste, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::sukillHaste], { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::sukillHaste] = true;
		m_pUIManager->GetNumberUIMap(str + "skillHaste")->Draw();
		stc++;
	}else if(gearStatus.skillHaste < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "skillHaste", gearStatus.skillHaste, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, false);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::sukillHaste] = true;
		m_pUIManager->GetNumberUIMap(str + "skillHaste")->Draw();
		stc++;
	}	
	//Increased ASP
	if (gearStatus.increasedASP > 0) {
		m_pUIManager->CreateGearStatusUI(str+"increasedASP",gearStatus.increasedASP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::increasedASP], { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::increasedASP] = true;
		m_pUIManager->GetNumberUIMap(str + "increasedASP")->Draw();
		stc++;
	}else if(gearStatus.increasedASP < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "increasedASP", gearStatus.increasedASP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::increasedASP] = true;
		m_pUIManager->GetNumberUIMap(str + "increasedASP")->Draw();
		stc++;
	}
	//Critical Rate
	if (gearStatus.crtRate > 0) {
		m_pUIManager->CreateGearStatusUI(str+"crtRate",gearStatus.crtRate, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::crtRate], { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::crtRate] = true;
		m_pUIManager->GetNumberUIMap(str + "crtRate")->Draw();
		stc++;
	}else if(gearStatus.crtRate < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "crtRate", gearStatus.crtRate, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::crtRate] = true;
		m_pUIManager->GetNumberUIMap(str + "crtRate")->Draw();
		stc++;
	}
	//Life Steal
	if (gearStatus.lifStl > 0) {
		m_pUIManager->CreateGearStatusUI(str+"lifStl",gearStatus.lifStl, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::lifStl], { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::lifStl] = true;
		m_pUIManager->GetNumberUIMap(str + "lifStl")->Draw();
		stc++;
	}else if(gearStatus.lifStl < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "lifStl", gearStatus.lifStl, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::lifStl] = true;
		m_pUIManager->GetNumberUIMap(str + "lifStl")->Draw();
		stc++;
	}
	//移動速度UP
	if (gearStatus.msUP > 0) {
		m_pUIManager->CreateGearStatusUI(str+"msUP",gearStatus.msUP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::msUP], { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::msUP] = true;
		m_pUIManager->GetNumberUIMap(str + "msUP")->Draw();
		stc++;
	}
	else if (gearStatus.msUP < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "msUP", gearStatus.msUP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::msUP] = true;
		m_pUIManager->GetNumberUIMap(str + "msUP")->Draw();
		stc++;
	}
	//スキルダメージ増加
	if (gearStatus.skillDamageIncreaseP > 0) {
		m_pUIManager->CreateGearStatusUI(str+"skillDamageIncreaseP",gearStatus.skillDamageIncreaseP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, m_statusColor[E_StatusUI::skillDamageIncreaseP], { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::skillDamageIncreaseP] = true;
		m_pUIManager->GetNumberUIMap(str + "skillDamageIncreaseP")->Draw();
		stc++;
	}else if(gearStatus.skillDamageIncreaseP < 0)
	{
		m_pUIManager->CreateGearStatusUI(str + "skillDamageIncreaseP", gearStatus.skillDamageIncreaseP, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size,m_minusColor, { 0, 0, 0, 1 }, 2.0f, false, true);
		m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
		m_gearStatusIconDrowFlg[E_StatusUI::skillDamageIncreaseP] = true;
		m_pUIManager->GetNumberUIMap(str + "skillDamageIncreaseP")->Draw();
		stc++;
	}
	//m_pUIManager->CreateGearStatusUI(999, m_gearExpIconStetusPos - Math::Vector2{ 0, stc * dif }, size, { 1, 0, 1, 1 }, { 0, 0, 0, 1 }, 2.0f, false, true);
	//m_gearStatusIconPos[stc] = m_gearExpIconStetusPos - Math::Vector2{ xdif, stc * dif };
	//m_gearStatusIconDrowFlg[E_StatusUI::dopRateBoostP] = true;
}

void C_Armory::ChangeGearExplanationBoxIndex()
{
	//if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
	if (m_bMouseLongPress)return;
	if (KEY.GetKeyPress(VK_LBUTTON)) {
		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
		{
			if (m_playerGear[i].index <= 0 || !m_pPlayer->GetPlayerGearOpen(i)) continue;
			if (ButtonCheck(m_playerGear[i].pos, { 64*m_playerGear[i].size.x, 64*m_playerGear[i].size.y })) {
				m_gearExplanationBoxIndex = m_playerGear[i].index;
				return;
			}
		}
		for (int i = 1; i < m_GearNum; i++)
		{
			if (ButtonCheck(m_gearPos[i], { 64, 64 }) && m_mousePos.y <= m_scrollMaxTop + 32 && m_mousePos.y >= m_scrollMaxBottom - 32) {
				m_gearExplanationBoxIndex = i;
				return;
			}
		}
	}
}

void C_Armory::StarDustManagement()
{
	m_starDust = Clamp(m_starDust, 0, 9999);
}


void C_Armory::GearUnlockUpdate()
{
	if (m_bMouseLongPress)return;
	if (m_bUnlockPGear) goto NEXT;
	if (KEY.GetKeyRelease(VK_LBUTTON)) {
		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
		{
			if (m_pPlayer->GetPlayerGearOpen(i)) continue;

			if (ButtonCheck(m_playerGear[i].pos, { 64*m_playerGear[i].size.x, 64*m_playerGear[i].size.y })) {
				//m_starDust -= m_playerGearPrice[i];
				//m_playerGear[i].bGearOpen = true;
				m_bUnlockPlayerGear[i] = true;
				m_bUnlockPGear = true;
				break;
			}

		}
	}
NEXT:
	if (KEY.GetKeyRelease(VK_LBUTTON)) {
		for (int i = 0; i < PLAYER_GEAR_NUM; i++)
		{
			if (m_bUnlockPlayerGear[i])
			{
				//SHADER.m_spriteShader.DrawBox(m_playerGear[i].pos.x - 33, m_playerGear[i].pos.y - 25, 28, 10, &color, true);
				//SHADER.m_spriteShader.DrawBox(m_playerGear[i].pos.x + 33, m_playerGear[i].pos.y - 25, 28, 10, &color, true);
				if (ButtonCheck({ m_playerGear[i].PricePos.x - 33, m_playerGear[i].PricePos.y - 25 }, { 56, 20 }))
				{
					if (m_starDust >= m_playerGearPrice[i]) {
						m_starDust -= m_playerGearPrice[i];
						m_pPlayer->SetPlayerGearOpen(i);
						m_bUnlockPlayerGear[i] = false;
						m_bUnlockPGear = false;
						return;
					}
				}
				if (ButtonCheck({ m_playerGear[i].PricePos.x + 33, m_playerGear[i].PricePos.y - 25 }, { 56, 20 }))
				{
					m_bUnlockPlayerGear[i] = false;
					m_bUnlockPGear = false;
					return;
				}
			}
		}
	}
}

void C_Armory::GearScrollUpdate()
{
	GearScrollBar();
	//スクロール範囲の制限
	const float minGap = static_cast<float>(m_scrollMaxTop) - m_gearPosBase[1].y;
	const float maxGap = static_cast<float>(m_scrollMaxBottom) - m_gearPosBase[m_GearNum - 1].y;
	
	//スクロールバーの位置からギアGapの位置を計算
	float sTop = 0;
	float sBottom=(m_scrollBarPosTop.y - m_scrollBarPosBottom.y);
	float sPos = (m_scrollBarPosTop.y - m_scrollBarPos.y);
	m_gearPosGap.y = sPos / sBottom * (maxGap - minGap) + minGap;

	//スクロール処理の実装(ホイール)
	int scroll = C_Cursor::GetInstance().GetMouseWheel();
	m_gearPosGap.y += scroll * m_gearScrollSpeed;

	//スクロールバーの位置を更新
	sTop = 0;
	sBottom = (maxGap - minGap);
	sPos = minGap-m_gearPosGap.y;
	m_scrollBarPos.y = m_scrollBarPosTop.y + sPos / sBottom * (m_scrollBarPosTop.y - m_scrollBarPosBottom.y);

	//スクロールバーの位置を制限
	m_scrollBarPos.y = Clamp(m_scrollBarPos.y, m_scrollBarPosTop.y, m_scrollBarPosBottom.y);
	//スクロール範囲の制限
	if (m_gearPosGap.y < minGap)
	{
		m_gearPosGap.y = minGap;
	}
	if (m_gearPosGap.y > maxGap)
	{
		m_gearPosGap.y = maxGap;
	}

	//ギアの位置を更新
	for(int i = 1; i < m_GearNum; i++)
	{
		m_gearPos[i] = m_gearPosBase[i] + m_gearPosGap;
	}
}

void C_Armory::GearScrollBar()
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
	{
		if (ButtonCheck({ (m_scrollBarPosTop.x + m_scrollBarPosBottom.x) / 2, (m_scrollBarPosTop.y + m_scrollBarPosBottom.y) / 2 }, { 12, m_scrollBarPosTop.y - m_scrollBarPosBottom.y })) {
			m_scrollBarPos.y = m_mousePos.y;
		}
		if(ButtonCheck(m_scrollBarPos,{ 12, 30 }))
		{
			m_bMouseLongPress = true;
			m_bMouseLongPressScrollBar = true;
		}
	}
	else
	{
		m_bMouseLongPress = false;
		m_bMouseLongPressScrollBar = false;
	}
	if(m_bMouseLongPressScrollBar)
	{
		m_scrollBarPos.y = m_mousePos.y;
	}
	m_scrollBarPos.y = Clamp(m_scrollBarPos.y,m_scrollBarPosTop.y, m_scrollBarPosBottom.y);
}
