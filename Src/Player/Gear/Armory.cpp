#include "Armory.h"
#include"Player/PlayerBase.h"
#include"Cursor/Cursor.h"

void C_Armory::Init(C_PlayerBase* a_pPlayer, C_Cursor* a_pCursor)
{
	m_pPlayer = a_pPlayer;
	m_pCursor = a_pCursor;
	std::string path= "Src/Player/Gear/ArmoryTexture/";
	m_ArmoryBackTex.Load(path + "armory.png");
	m_gearNullTex.Load(path + "gearNull.png");
	m_gearFrameTex.Load(path + "gearFrame.png");
	m_playerTex.Load(path + "player1.png");
	m_armoryPos = { 0,0 };
	for (int i = 1; i < m_GearNum; i++)
	{
		m_bGearOpen[i] = false;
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
	m_bGearOpen[1] = true;
	m_bGearOpen[2] = true;
}

void C_Armory::Update()
{
	DisplayArmory();
	MouseModeUpdate();
	MouseSetGear();
	m_mousePos = m_pCursor->GetMousePos();
	if (!m_bArmoryOpen)return;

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

	//ギアA
	if (!m_bGearOpen[m_gearAIndex]|| m_gearAIndex < 0 || m_gearAIndex >= m_GearNum) {
		SHADER.m_spriteShader.SetMatrix(m_gearAMat);
		srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
	}
	else
	{
		SHADER.m_spriteShader.SetMatrix(m_gearAMat);
		srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearTex[m_gearAIndex], 0, 0, &srcRect, &color);
	}
	//ギアAの枠
	SHADER.m_spriteShader.SetMatrix(m_gearAMat);
	srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
	if (m_mouseMode == SetGearA)color = { 1,1,0,1 };
	else color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_gearFrameTex	, 0, 0, &srcRect, &color);
	color = { 1,1,1,1 };

	//ギアB
	if (!m_bGearOpen[m_gearBIndex]|| m_gearBIndex < 0 || m_gearBIndex >= m_GearNum) {
		SHADER.m_spriteShader.SetMatrix(m_gearBMat);
		srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearNullTex, 0, 0, &srcRect, &color);
	}
	else
	{
		SHADER.m_spriteShader.SetMatrix(m_gearBMat);
		srcRect = { 0, 0, 56, 56 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(&m_gearTex[m_gearBIndex], 0, 0, &srcRect, &color);
	}
	//ギアBの枠
	SHADER.m_spriteShader.SetMatrix(m_gearBMat);
	srcRect = { 0, 0, 64, 64 };	//テクスチャ座標
	if (m_mouseMode == SetGearB)color = { 1,1,0,1 };
	else color = { 1,1,1,1 };
	SHADER.m_spriteShader.DrawTex(&m_gearFrameTex, 0, 0, &srcRect, &color);
	color = { 1,1,1,1 };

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

	//マウスカーソル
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
}

void C_Armory::DisplayArmory()
{
	m_keyDownCount++;
	if (GetAsyncKeyState(VK_TAB) & 0x8000 && !m_kyDown) {
		if (m_bArmoryOpen) {
			ReflectGear();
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
	//ギアAの装備
	switch (m_gearAIndex)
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
	default:
		break;
	}
	

	//ギアBの装備
	switch (m_gearBIndex)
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
	default:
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

	//ギアA用
	m_transMat = Math::Matrix::CreateTranslation(
		m_gearAPos.x, m_gearAPos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
	m_gearAMat = m_scaleMat * m_transMat;

	//ギアB用
	m_transMat = Math::Matrix::CreateTranslation(
		m_gearBPos.x, m_gearBPos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
	m_gearBMat = m_scaleMat * m_transMat;

	//ギア選択用
	for (int i = 0; i < m_GearNum; i++)
	{
		m_transMat = Math::Matrix::CreateTranslation(
			m_gearPos[i].x, m_gearPos[i].y, 0);
		m_scaleMat = Math::Matrix::CreateScale(1.0, 1.0, 1.0f);
		m_gearMat[i] = m_scaleMat * m_transMat;
	}
}

void C_Armory::MouseModeUpdate()
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {}else m_bMouseDown = false;
	if(m_mouseMode == Normal)
	{
		//通常時の処理
		if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown)
		{
			if(ButtonCheck(m_gearAPos, {64, 64}))
			{
				m_mouseMode = SetGearA;
				m_bMouseDown = true;
			}
			else if (ButtonCheck(m_gearBPos, { 64, 64 }))
			{
				m_mouseMode = SetGearB;
				m_bMouseDown = true;
			}
		}
	}
	else if(m_mouseMode == SetGearA)
	{
		//ギアA設定時の処理
		if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown)
		{
			if (ButtonCheck(m_gearAPos, { 64, 64 }))
			{
				m_mouseMode = Normal;
				m_bMouseDown = true;
			}
			else if (ButtonCheck(m_gearBPos, { 64, 64 }))
			{
				m_mouseMode = SetGearB;
				m_bMouseDown = true;
				//入れ替え
				int a = m_gearBIndex;
				m_gearBIndex = m_gearAIndex;
				m_gearAIndex = a;
			}
		}

	}
	else if(m_mouseMode == SetGearB)
	{
		//ギアB設定時の処理
		if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown)
		{
			if (ButtonCheck(m_gearAPos, { 64, 64 }))
			{
				m_mouseMode = SetGearA;
				m_bMouseDown = true;
				//入れ替え
				int a = m_gearBIndex;
				m_gearBIndex = m_gearAIndex;
				m_gearAIndex = a;
				
			}
			else if (ButtonCheck(m_gearBPos, { 64, 64 }))
			{
				m_mouseMode = Normal;
				m_bMouseDown = true;
			}
		}
	}
}

void C_Armory::MouseSetGear()
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000 && !m_bMouseDown) {
		m_bMouseDown = true;
		if (m_mouseMode == SetGearA)
		{
			//ギアA設定時の処理
			for (int i = 1; i < m_GearNum; i++)
			{	
				if(i == m_gearBIndex) continue;
				if (ButtonCheck(m_gearPos[i], { 64, 64 }))
				{
					m_gearAIndex = i;
					m_mouseMode = Normal;
					break;
				}
			}

		}
		else if (m_mouseMode == SetGearB)
		{
			//ギアB設定時の処理
			for (int i = 1; i < m_GearNum; i++)
			{
				if(i == m_gearAIndex) continue;
				if (ButtonCheck(m_gearPos[i], { 64, 64 }))
				{
					m_gearBIndex = i;
					m_mouseMode = Normal;
					break;
				}
			}
		}
	}
}

void C_Armory::GearSetCheck()
{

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



