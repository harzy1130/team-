#include "Armory.h"
#include"Player/PlayerBase.h"
#include"Cursor/Cursor.h"
#include"UI/UIManager.h"
#include"Pch.h"

void C_Armory::Init(C_PlayerBase* a_pPlayer, C_Cursor* a_pCursor,C_UIManager* a_pUIManager)
{
	m_pPlayer = a_pPlayer;
	m_pCursor = a_pCursor;
	m_pUIManager = a_pUIManager;
	std::string path= "Src/Player/Gear/ArmoryTexture/";
	m_ArmoryBackTex.Load(path + "armory.png");
	m_gearNullTex.Load(path + "gearNull.png");
	m_gearFrameTex.Load(path + "gearFrame.png");
	m_gearFrameGTex.Load(path + "gearFrameG.png");
	m_playerTex.Load(path + "player1.png");
	m_QUiTex.Load(path + "QUi.png");
	m_EUiTex.Load(path + "EUi.png");	
	m_armoryPos = { 0,0 };
	for (int i = 1; i < m_GearNum; i++)
	{
		m_bGearOpen[i] = true;
		m_bMouseLongPressGear[i] = false;
		m_gearTex[i].Load(path + "gear" + std::to_string(i) + ".png");
		static int j = 0;
		static int w = 0;
		m_gearPos[i] = { (float)(105 + j * 75), (float)(180 - w * 75) }; // 仮の位置設定
		j++;
		if (j >= 5) {
			j = 0;
			w++;
		}
	}
	
	for(int i = 0; i < m_PlayerGearNum; i++)
	{
		static int j = 0;
		static int w = 0;
		m_playerGear[i].bGearOpen = true;
		m_playerGear[i].index = 0;
		m_playerGear[i].pos = { (float)(-380+w*300), (float)(180-j*75) }; // 仮の位置設定
		m_bMouseLongPressPlayerGear[i] = false;
		j++;
		if (j >= 3) {	
			j = 0;
			w++;
		}
	}

	for (int i = 0; i < m_GearStatusNum; i++)
	{
		static int j = 0;
		static int w = 0;
		m_gearStatusPos[i] = { (float)(-300)+w*128, (float)(-48 - j * 48)	}; // 位置設定
		//ステータスUIの初期化
		m_iconPos[i] = { (m_gearStatusPos[i].x - 82), (m_gearStatusPos[i].y) }; // 位置設定
		m_gearStatusTex[i].Load(path + "status" + std::to_string(i+1) + ".png");
		j++;
		if (j >= 4) {
			j = 0;
			w++;
		}
	}
}

void C_Armory::Update()
{
	DisplayArmory();
	
	if (!m_bArmoryOpen)return;
	m_mousePos = m_pCursor->GetMousePos();
	MouseModeUpdate();
	MouseLongPressCheckUpdate();
	MouseSetGear();
	CreateGearStatusUI();
	MatrixUpdate();
}

void C_Armory::Draw()
{
	if(!m_bArmoryOpen) return;
	//枠
	SHADER.m_spriteShader.SetMatrix(m_Mat);
	Math::Rectangle srcRect = { 0,0,960,576 };	//テクスチャ座標
	Math::Color color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_ArmoryBackTex, 0, 0, &srcRect, &color);

	//プレイヤー
	SHADER.m_spriteShader.SetMatrix(m_playerMat);
	srcRect =  { 0, 600, 600, 600 };	//テクスチャ座標
	color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_playerTex, 0, 0, &srcRect, &color);

	//ギア(プレイヤーが装備している)
	for (int i = 0; i < m_PlayerGearNum; i++) {
		if (!m_playerGear[i].bGearOpen || m_playerGear[i].index <= 0 || m_playerGear[i].index > m_GearNum) {
			SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
			srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
			SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
		}
		else
		{
			SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
			srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
			SHADER.m_spriteShader.DrawTex(&m_gearTex[m_playerGear[i].index], 0, 0, &srcRect, &color);
		}
		//ギアの枠
		SHADER.m_spriteShader.SetMatrix(m_playerGear[i].matrix);
		srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
		if (m_mouseMode == i)color = { 1,1,0,1 };
		else color = { 1,1,1,1 };
		if (i == 0|| i == 1) {
			SHADER.m_spriteShader.DrawTex(&m_gearFrameGTex, 0, 0, &srcRect, &color);
		}
		else
		{
			SHADER.m_spriteShader.DrawTex(&m_gearFrameTex, 0, 0, &srcRect, &color);
		}
		color = { 1 ,1 ,1 ,1 };
		if(i==0)DrawTexFromTex(&m_QUiTex, {m_playerGear[i].pos.x, m_playerGear[i].pos.y+36}, 1.0, 0, color);
		if(i==1)DrawTexFromTex(&m_EUiTex, {m_playerGear[i].pos.x, m_playerGear[i].pos.y+36}, 1.0, 0, color);
		color = { 1,1,1,1 };
	}
	
	//ギア選択用
	color = { 1,1,1,1 };
	for (int i = 1; i < m_GearNum; i++)
	{
		SHADER.m_spriteShader.SetMatrix(m_gearMat[i]);
		srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
		
		if(m_bGearOpen[i])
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

	//ギアステータスUI
	for (int i = 0; i < m_GearStatusNum; i++)
	{
		SHADER.m_spriteShader.SetMatrix(m_gearStatusMat[i]);
		srcRect = { 0, 0, 34, 34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearStatusTex[i], 0, 0, &srcRect, &color);
	}

	//マウスカーソル
	if (m_bMouseLongPress) {
		for (int i = 0;i < m_GearNum;i++)
		{
			if (m_bMouseLongPressGear[i])
			{
				for (int j = 0; j < m_PlayerGearNum; j++) {
					if (ButtonCheck(m_playerGear[j].pos, { 64, 64 }))
					{
						color = { 1,1,1,0.6 };
						DrawTexFromTex(&m_gearTex[i], { m_playerGear[j].pos.x, m_playerGear[j].pos.y }, 1.0,0,color);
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
		for(int i=0;i<m_PlayerGearNum;i++)
		{
			if (m_bMouseLongPressPlayerGear[i]) {
				for (int j = 0; j < m_PlayerGearNum; j++) {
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
MouseDrawEND:
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	if(m_mouseMode == Normal)
	{
		color = { 1,0,0,1 };
	}
	else if (m_mouseMode == SetGearA)
	{
		color = { 0,1,0,1 };
	}
	else if (m_mouseMode == SetGearB)
	{
		color = { 0,0,1,1 };
	}
	else
	{

	}
	SHADER.m_spriteShader.DrawCircle(m_mousePos.x, m_mousePos.y, 5, &color);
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
}

void C_Armory::DisplayArmory()
{
	m_keyDownCount++;
	if (GetAsyncKeyState(VK_TAB) & 0x8000 && !m_kyDown) {
		if (m_bArmoryOpen) {
			ReflectGear();
			MouseIndexDelete();
			m_pPlayer->StatusUpdate();
			m_pPlayer->SetHP(m_pPlayer->GetMAXHP());
		}
		else
		{
			if(m_pPlayer->GetGearA()->get() != nullptr) m_playerGear[0].index = m_pPlayer->GetGearA()->get()->GetGearNumber();
			else m_playerGear[0].index = 0;
			if(m_pPlayer->GetGearB()->get() != nullptr) m_playerGear[1].index = m_pPlayer->GetGearB()->get()->GetGearNumber();
			else m_playerGear[1].index = 0;
			if(m_pPlayer->GetGearC()->get() != nullptr) m_playerGear[2].index = m_pPlayer->GetGearC()->get()->GetGearNumber();
			else m_playerGear[2].index = 0;
			if(m_pPlayer->GetGearD()->get() != nullptr) m_playerGear[3].index = m_pPlayer->GetGearD()->get()->GetGearNumber();
			else m_playerGear[3].index = 0;
			if(m_pPlayer->GetGearE()->get() != nullptr) m_playerGear[4].index = m_pPlayer->GetGearE()->get()->GetGearNumber();
			else m_playerGear[4].index = 0;
			if(m_pPlayer->GetGearF()->get() != nullptr) m_playerGear[5].index = m_pPlayer->GetGearF()->get()->GetGearNumber();
			else m_playerGear[5].index = 0;
			m_mouseMode = Normal;
			m_pUIManager->ClearPlayerStatusChips();
		}
		m_bArmoryOpen = !m_bArmoryOpen;
		m_kyDown = true;
		m_keyDownCount = 0;
	}
	else if(m_keyDownCount > 10){
		m_kyDown = false;
		//ReflectGear();
	}
}

//ギアの変更結果をプレイヤーに反映させる
void C_Armory::ReflectGear()
{
	//ギアの装備
	switch (m_playerGear[0].index)
	{
	case 0:
		m_pPlayer->SetGearA(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearA(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearA(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearA(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearA(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearA(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearA(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearA(std::make_unique<C_Gear0>());
		break;
	}

	//ギアBの装備
	switch (m_playerGear[1].index)
	{
	case 0:
		m_pPlayer->SetGearB(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearB(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearB(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearB(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearB(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearB(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearB(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearB(std::make_unique<C_Gear0>());
		break;
	}

	//ギアCの装備
	switch (m_playerGear[2].index)
	{
	case 0:
		m_pPlayer->SetGearC(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearC(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearC(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearC(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearC(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearC(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearC(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearC(std::make_unique<C_Gear0>());
		break;
	}

	//ギアDの装備
	switch (m_playerGear[3].index)
	{
	case 0:
		m_pPlayer->SetGearD(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearD(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearD(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearD(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearD(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearD(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearD(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearD(std::make_unique<C_Gear0>());
		break;
	}

	//ギアEの装備
	switch (m_playerGear[4].index)
	{
	case 0:
		m_pPlayer->SetGearE(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearE(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearE(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearE(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearE(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearE(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearE(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearE(std::make_unique<C_Gear0>());
		break;
	}

	//ギアFの装備
	switch (m_playerGear[5].index)
	{
	case 0:
		m_pPlayer->SetGearF(std::make_unique<C_Gear0>());
		break;
	case 1:
		m_pPlayer->SetGearF(std::make_unique<C_Gear1>());
		break;
	case 2:
		m_pPlayer->SetGearF(std::make_unique<C_Gear2>());
		break;
	case 3:
		m_pPlayer->SetGearF(std::make_unique<C_Gear3>());
		break;
	case 4:
		m_pPlayer->SetGearF(std::make_unique<C_Gear4>());
		break;
	case 5:
		m_pPlayer->SetGearF(std::make_unique<C_Gear5>());
		break;
	case 6:
		m_pPlayer->SetGearF(std::make_unique<C_Gear6>());
		break;
	default:
		m_pPlayer->SetGearF(std::make_unique<C_Gear0>());
		break;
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
	for (int i = 0; i < m_PlayerGearNum; i++)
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
}

void C_Armory::MouseModeUpdate()
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {}else m_bMouseDown = false;

	//ギアどうしを入れ替える処理
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown) {
		if (m_mouseMode != Normal) {
			for (int i = 0; i < m_PlayerGearNum; i++)
			{
				if (i == m_mouseMode) continue;
				if (ButtonCheck(m_playerGear[i].pos, { 64, 64 }))
				{
					m_bMouseDown = true;
					//std::swap(m_playerGear[i].index, m_playerGear[j].index);
					int tempIndex = m_playerGear[i].index;
					m_playerGear[i].index = m_playerGear[m_mouseMode].index;
					m_playerGear[m_mouseMode].index = tempIndex;
					m_mouseMode = Normal;
					break;
				}

			}
		}
	}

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
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) 
	{
		for(int i = 0; i < m_GearNum; i++)
		{
			if(!m_bMouseLongPressGear[i]&&!m_bMouseLongPress)
			{
				//ギアの長押し判定
				if (ButtonCheck(m_gearPos[i], { 64, 64 }))
				{
					m_bMouseLongPressGear[i] = true;
					m_bMouseLongPress = true;
					return;
				}
			}
		}
		for(int i = 0; i < m_PlayerGearNum; i++)
		{
			if(!m_bMouseLongPressPlayerGear[i]&&!m_bMouseLongPress&&m_playerGear[i].index != 0)
			{
				//ギアの長押し判定
				if (ButtonCheck(m_playerGear[i].pos, { 64, 64 }))
				{
					m_bMouseLongPressPlayerGear[i] = true;
					m_bMouseLongPress = true;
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
				for (int j = 0; j < m_PlayerGearNum; j++) {
					if (ButtonCheck(m_playerGear[j].pos, { 64, 64 }))
					{
						for (int t = 0; t < m_PlayerGearNum; t++)
						{
							if (m_playerGear[t].index == i) {
								std::swap(m_playerGear[t].index, m_playerGear[j].index);
								m_playerGear[j].index = i;
								ReflectGear();
								m_bMouseLongPressGear[i] = false;
								m_bMouseLongPress = false;
								return;
							}
						}
						m_playerGear[j].index = i;
						ReflectGear();
						return;
					}
				}
				m_bMouseLongPressGear[i] = false;
				m_bMouseLongPress = false;
			}
		}
		//プレイヤーが装備しているギアの長押し処理
		for (int i = 0; i < m_PlayerGearNum; i++)
		{
			if (m_bMouseLongPressPlayerGear[i]) {
				if(ButtonCheck(m_playerGear[i].pos, { 64, 64 }))
				{
					m_bMouseLongPressPlayerGear[i] = false;
					m_bMouseLongPress = false;
					m_mouseMode = Normal;
					return;
				}
				else
				{
					for(int j = 0; j < m_PlayerGearNum; j++)
					{
						if (ButtonCheck(m_playerGear[j].pos, { 64, 64 })) {
							std::swap(m_playerGear[i].index, m_playerGear[j].index);
							m_bMouseLongPressPlayerGear[i] = false;
							m_bMouseLongPress = false;
							m_mouseMode = Normal;
							return;
						}
					}
					m_playerGear[i].index = 0;
					m_bMouseLongPressPlayerGear[i] = false;
					m_bMouseLongPress = false;
					m_mouseMode = Normal;
					return;
				}
			}
		}
	}
}

void C_Armory::MouseSetGear()
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 ) {
		m_bMouseDown = true;
		//ギア設定時の処理
		for (int i = 0; i < m_PlayerGearNum; i++)
		{
			if (i != m_mouseMode)continue;
			for (int j = 1; j < m_GearNum; j++)
			{
				if (ButtonCheck(m_gearPos[j], { 64, 64 }))
				{	
					for(int t = 0; t < m_PlayerGearNum; t++)
					{
						if (m_playerGear[t].index == j) {
							std::swap(m_playerGear[t].index, m_playerGear[i].index);
							m_mouseMode = Normal;
							return;
						}
					}
					m_playerGear[i].index = j;
					m_mouseMode = Normal;
					ReflectGear();
					break;
				}
			}
		}
	}

	
}

void C_Armory::GearSetCheck()
{

}

void C_Armory::MouseIndexDelete()
{
	for (int i = 0; i < m_PlayerGearNum; i++)
	{
		if (m_bMouseLongPressPlayerGear[i]) {
			m_playerGear[i].index = 0;
			m_bMouseLongPressPlayerGear[i] = false;
			m_bMouseLongPress = false;
			m_mouseMode = Normal;
			return;
		}
	}
	for(int i = 0; i < m_GearNum; i++)
	{
		if (m_bMouseLongPressGear[i]) {
			m_playerGear[i].index = 0;
			m_bMouseLongPressGear[i] = false;
			m_bMouseLongPress = false;
			m_mouseMode = Normal;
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
	m_gearStatusSum = { 0,0,0,0,0,0,0,0,0,0,0,0 };
	
	if(m_pPlayer->GetGearA()->get())m_gearStatusSum += m_pPlayer->GetGearA()->get()->GetGearStatus();
	if(m_pPlayer->GetGearB()->get())m_gearStatusSum += m_pPlayer->GetGearB()->get()->GetGearStatus();
	if(m_pPlayer->GetGearC()->get())m_gearStatusSum += m_pPlayer->GetGearC()->get()->GetGearStatus();
	if(m_pPlayer->GetGearD()->get())m_gearStatusSum += m_pPlayer->GetGearD()->get()->GetGearStatus();
	if(m_pPlayer->GetGearE()->get())m_gearStatusSum += m_pPlayer->GetGearE()->get()->GetGearStatus();
	if(m_pPlayer->GetGearF()->get())m_gearStatusSum += m_pPlayer->GetGearF()->get()->GetGearStatus();

	//装備の増加ステータス表示
	Math::Vector2 size = { 0.6f, 0.6f };
	//MaxHP
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.maxHp, m_gearStatusPos[0], size, {0.196, 0.803, 0.196, 1}, {0, 0, 0, 1}, 2.0f, false, false);
	//Atk
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.atk, m_gearStatusPos[1], size, {1, 0.647, 0, 1}, {0, 0, 0, 1}	, 2.0f, false, false);
	//Def
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.def, m_gearStatusPos[2], size, {0, 0.749, 1, 1}, {0, 0, 0, 1}	, 2.0f, false, false);
	//HPRegene
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.hpRegene, m_gearStatusPos[4], size, {0, 1, 0, 1}, {0, 0, 0, 1}	, 2.0f, true, false);
	//msUP
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.msUP, m_gearStatusPos[3], size, {0.876, 1, 1, 1}, {0, 0, 0, 1}	, 2.0f, false, true);
	//Increased ASP
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.increasedASP, m_gearStatusPos[5], size, {1, 0.945, 0.559, 1}, {0, 0, 0, 1}	, 2.0f, false, true);
	//Critical Rate
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.crtRate, m_gearStatusPos[6], size, { 1,0.27f,0,1 }, {0, 0, 0, 1}	, 2.0f, false, true);
	//Critical Damage
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.crtDmgP, m_gearStatusPos[7], size, { 1,0.27f,0,1 }, {0, 0, 0, 1}	, 2.0f, false, true);
	//Life Steal
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.lifStl, m_gearStatusPos[8], size, {0.56, 0.16, 0.274, 1}, {0, 0, 0, 1}	, 2.0f, false, true);
	//状態異常耐性は未実装
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.effectResistance, m_gearStatusPos[9], size, { 0.549, 0.458, 0.788, 1 }, { 0, 0, 0, 1 }, 2.0f, false, true);
	//ドロップ率UPは未実装
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.dropRateBoostP, m_gearStatusPos[10], size, { 0.443, 0.172, 0.411, 1 }, { 0, 0, 0, 1 }, 2.0f, false, true);
	//スキルヘイスト
	m_pUIManager->CreateGearStatusUI(m_gearStatusSum.skillHaste, m_gearStatusPos[11], size, {0.345, 0.635, 0.760, 1}, {0, 0, 0, 1}, 2.0f, false, false);

}



