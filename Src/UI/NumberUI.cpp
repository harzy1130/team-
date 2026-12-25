#include "NumberUI.h"
#include "Camera/Camera.h"
//#include"Pch.h"

//void C_NumberUI::Init(C_Camera* a_pCamera)
//{
//	m_pCamera = a_pCamera;
//	m_number = 99999;
//	m_pos = { 0,0 };
//	m_size = { 1.0f, 1.0f };
//	m_angle = 0;
//	m_color = { 1,0,0,1 };
//	m_tenGap = { 0,0 };
//	m_oneGap = { 0,0 };
//	m_lifespan = 120;
//	m_drawFlg = false;
//	m_minus = false;
//	m_number = Clamp(m_number, 9999, 1);
//	m_thousand = m_number / 1000;
//	m_hundred = (m_number - m_thousand * 1000) / 100;
//	m_ten = (m_number - m_thousand * 1000 - m_hundred * 100) / 10;
//	m_one = (m_number - m_thousand * 1000 - m_hundred * 100 - m_ten * 10) / 1;
//}

void C_NumberUI::Init(C_Camera* a_pCamera, float a_number, Math::Vector2 a_pos, Math::Vector2 a_moveSpeed, Math::Vector2 a_size, float a_angle,
	Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_movingDirectionX, bool a_floatFlag, bool a_percentFlag,
	E_iconTypeNUI a_iconType, E_DrawModeNUI a_drawMode, E_MoveModeNUI a_moveMode, E_CameraModeNUI a_cameraMode, KdTexture* a_pNumberTex, KdTexture* a_pFrameTex, KdTexture* a_pIconNUITex)
{
	m_pNumberTex = a_pNumberTex;
	m_pFrameTex = a_pFrameTex;
	m_pIconNUITex = a_pIconNUITex;
	if (a_number < 0)
	{
		m_minus = true;
		a_number = abs(a_number);
	}
	else
	{
		m_minus = false;
	}
	m_number = Clamp(a_number, 9999, 0);
	m_decimal = Clamp(a_number, 9999, 0);
	m_thousand = m_number / 1000;
	m_hundred = (m_number - m_thousand * 1000) / 100;
	m_ten = (m_number - m_thousand * 1000 - m_hundred * 100) / 10;
	m_one = (m_number - m_thousand * 1000 - m_hundred * 100 - m_ten * 10) / 1;
	m_decimalOne = (m_decimal - m_thousand * 1000 - m_hundred * 100 - m_ten * 10 - m_one * 1) / 0.1f;

	m_pCamera = a_pCamera;
	m_number = a_number;
	m_pos = a_pos;
	m_moveSpeed = a_moveSpeed;
	m_size = a_size;
	m_angle = a_angle;
	m_color = a_color;
	m_frameColor = a_frameColor;
	m_lifespanTimer = 0;
	m_lifespan = a_lifespan;
	m_movingDirectionX = a_movingDirectionX;
	m_floatFlag = a_floatFlag;
	m_percentFlag = a_percentFlag;
	m_iconType = a_iconType;
	m_drawMode = a_drawMode;
	m_moveMode = a_moveMode;
	m_cameraMode = a_cameraMode;
	m_alpha = 1.0f;
	m_alphaSpeed = 1.0f / m_lifespan;
	m_drawFlg = true;
	std::string path = "Src/UI/Texture/DamageUI/";
	switch (m_cameraMode)
	{
	case screenNUI:
		m_drawPos = m_pos;
		break;
	case inGameNUI:
		m_drawPos = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
		break;
	default:
		break;
	}
	//数字の間隔計算
	switch (m_drawMode)
	{
	case normalNUI:
		UpdateGapNormal();
		break;
	case RightAlignmentNUI:
		UpdateGapRightAlignment();
		break;
	default:
		break;
	}
	UpdateMatrix();
	//switch (m_iconType)
	//{
	//case E_iconTypeNUI::dont_drawNUI:
	//	break;
	//case E_iconTypeNUI::poisonNUI:
	//	m_pIconNUITex.Load(path + "Poison.png");
	//	break;
	//case E_iconTypeNUI::flameNUI:
	//	m_pIconNUITex.Load(path + "Flame.png");
	//	break;
	//case E_iconTypeNUI::recoveryNUI:
	//	m_pIconNUITex.Load(path + "Recovery2.png");
	//	break;
	//case E_iconTypeNUI::crtNUI:
	//	m_pIconNUITex.Load(path + "Critical.png");
	//	break;
	//default:
	//	break;
	//}
}

void C_NumberUI::Update()
{
	if(!m_drawFlg) return;
	switch (m_cameraMode)
	{
	case screenNUI:
		m_drawPos = m_pos;
		break;
	case inGameNUI:
		m_drawPos = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
		break;
	default:
		break;
	}
	//寿命の更新
	m_lifespanTimer += 1;
	if (m_lifespanTimer >= m_lifespan)
	{
		//寿命が尽きた場合の処理
		m_drawFlg = false;
	}

	//動きの更新
	switch (m_moveMode)
	{
	case DntMoveNUI:
		break;
	case badEffectNUI:
		MoveEffectDamage();
		break;
	case upNUI:
		MoveRecovery();
		break;
	case dmgNUI:
		MoveDamage();
		break;
	default:
		break;
	}

	//数字の間隔計算
	switch (m_drawMode)
	{
	case normalNUI:
		UpdateGapNormal();
		break;
	case RightAlignmentNUI:
		UpdateGapRightAlignment();
		break;
	default:
		break;
	}

	UpdateMatrix();
}

void C_NumberUI::UpdateDecimal()
{
	m_drawPos = m_pos;

	m_lifespanTimer += 1;

	if (m_lifespanTimer >= m_lifespan)
	{
		//寿命が尽きた場合の処理
		m_drawFlg = false;
	}

	//数字の間隔計算
	//千の位がある場合
	if (m_thousand > 0) {
		m_thousandGap = { 0,0 };
		m_hundredGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.y };
		m_tenGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.y };
		m_oneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.y };
		m_decimalGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 4 * m_size.x - (3) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 4 * m_size.y };
		m_decimalOneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 5 * m_size.x - (m_numbersTexWidth - 6) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 5 * m_size.y };
	}

	//百の位からの場合
	if (m_thousand <= 0 && m_hundred > 0) {
		m_hundredGap = { 0,0 };
		m_tenGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.y };
		m_oneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.y };
		m_decimalGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.x - (3) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.y };
		m_decimalOneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 4 * m_size.x - (m_numbersTexWidth - 6) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 4 * m_size.y };
	}

	//十の位からの場合
	if (m_thousand <= 0 && m_hundred <= 0 && m_ten > 0)
	{
		m_tenGap = { 0,0 };
		m_oneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.y };
		m_decimalGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.x - (3) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.y };
		m_decimalOneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.x - (m_numbersTexWidth - 6) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 3 * m_size.y };
	}

	//一の位からの場合
	if (m_thousand <= 0 && m_hundred <= 0 && m_ten <= 0 && m_one >= 0)
	{
		m_oneGap = { 0,0 };
		m_decimalGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.x - (3) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * m_size.y };
		m_decimalOneGap = { cosf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.x - (m_numbersTexWidth - 6) * m_size.x,sinf(DirectX::XMConvertToRadians(m_angle)) * m_numbersTexWidth * 2 * m_size.y };

	}

	//マイナスの場合
	if (m_minus)
	{
		m_minusGap = { 0.0f, 0.0f };
		m_thousandGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_hundredGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_tenGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_oneGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_decimalGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_decimalOneGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
	}

	UpdateMatrix();
}

void C_NumberUI::UpdateLeftAlignment()
{
	m_drawPos = m_pos;

	m_lifespanTimer += 1;

	if (m_lifespanTimer >= m_lifespan)
	{
		//寿命が尽きた場合の処理
		m_drawFlg = false;
	}

	

	UpdateMatrix();
}

void C_NumberUI::Draw()
{
	if (!m_drawFlg)return;
	if(m_iconType != E_iconTypeNUI::dont_drawNUI)
	{
		Math::Color color = {1, 1, 1, m_alpha};
		SHADER.m_spriteShader.SetMatrix(m_iconMat);
		Math::Rectangle srcRect = { 0,0,34,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pIconNUITex, 0, 0, &srcRect, &color);
	}

	if (m_minus)
	{
		SHADER.m_spriteShader.SetMatrix(m_minusMat);
		Math::Rectangle srcRect = { 0,34,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}

	if (m_thousand > 0)
	{
		SHADER.m_spriteShader.SetMatrix(m_thousandMat);
		Math::Rectangle srcRect = { 28 * (m_thousand),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}

	if (m_thousand > 0 || m_hundred > 0)
	{
		SHADER.m_spriteShader.SetMatrix(m_hundredMat);
		Math::Rectangle srcRect = { 28 * (m_hundred),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
	if (m_thousand > 0 || m_hundred > 0 || m_ten > 0)
	{
		SHADER.m_spriteShader.SetMatrix(m_tenMat);
		Math::Rectangle srcRect = { 28 * (m_ten),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
	SHADER.m_spriteShader.SetMatrix(m_oneMat);
	Math::Rectangle srcRect = { 28 * (m_one),0,28,34 };	//テクスチャ座標
	SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
	SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);

	if (m_percentFlag)
	{
		//パーセントの描画
		SHADER.m_spriteShader.SetMatrix(m_percentMat);
		Math::Rectangle srcRect = { 56,34,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}

	//小数点の描画
	if (m_floatFlag) {
		SHADER.m_spriteShader.SetMatrix(m_decimalMat);
		srcRect = { 28,34,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		//SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);

		//小数点以下の十の位の描画
		SHADER.m_spriteShader.SetMatrix(m_decimalOneMat);
		srcRect = { 28 * (m_decimalOne),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
}

void C_NumberUI::DrawDecimal()
{
	if (!m_drawFlg)return;
	if (m_minus)
	{
		//マイナスの描画
		SHADER.m_spriteShader.SetMatrix(m_minusMat);
		Math::Rectangle srcRect = { 0,34,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
	if (m_percentFlag)
	{
		//パーセントの描画
		SHADER.m_spriteShader.SetMatrix(m_percentMat);
		Math::Rectangle srcRect = { 56,34,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}

	if (m_thousand > 0)
	{
		//千の位の描画
		SHADER.m_spriteShader.SetMatrix(m_thousandMat);
		Math::Rectangle srcRect = { 28 * (m_thousand),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}

	if (m_thousand > 0 || m_hundred > 0)
	{
		//百の位の描画
		SHADER.m_spriteShader.SetMatrix(m_hundredMat);
		Math::Rectangle srcRect = { 28 * (m_hundred),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
	if (m_thousand > 0 || m_hundred > 0 || m_ten > 0)
	{
		//十の位の描画
		SHADER.m_spriteShader.SetMatrix(m_tenMat);
		Math::Rectangle srcRect = { 28 * (m_ten),0,28,34 };	//テクスチャ座標
		SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
		SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
	}
	//一の位の描画
	SHADER.m_spriteShader.SetMatrix(m_oneMat);
	Math::Rectangle srcRect = { 28 * (m_one),0,28,34 };	//テクスチャ座標
	SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
	SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);

	//小数点の描画
	if (m_decimal > 1 || !m_floatFlag)return;
	SHADER.m_spriteShader.SetMatrix(m_decimalMat);
	srcRect = { 28,34,28,34 };	//テクスチャ座標
	SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
	//SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);

	//小数点以下の十の位の描画
	SHADER.m_spriteShader.SetMatrix(m_decimalOneMat);
	srcRect = { 28 * (m_decimalOne),0,28,34 };	//テクスチャ座標
	SHADER.m_spriteShader.DrawTex(m_pNumberTex, 0, 0, &srcRect, &m_color);
	SHADER.m_spriteShader.DrawTex(m_pFrameTex, 0, 0, &srcRect, &m_frameColor);
}

void C_NumberUI::Release()
{
	
}

void C_NumberUI::MoveDamage()
{
	if (!m_drawFlg)return;
	m_moveSpeed.x -= 0.1f;
	//m_moveSpeed.y -= 0.1f;
	m_moveAngle = (m_lifespanTimer / m_lifespan * 180.0f)+90;
	if (m_lifespanTimer > m_lifespan / 3 * 2)
	{
		m_alpha -= m_alphaSpeed * 2;
		m_moveSpeed.y += 0.2f;
		m_size.x -= 0.02f;
		m_size.y -= 0.02f;
	}
	if (m_lifespanTimer <= m_lifespan / 3)
	{
		m_moveSpeed.x += 0.1f;
		m_size.x += 0.01f;
		m_size.y += 0.01f;
	}
	m_color = { m_color.R(), m_color.G(), m_color.B(), m_alpha };
	m_frameColor = { m_frameColor.R(), m_frameColor.G(), m_frameColor.B(), m_alpha };
	if (m_moveAngle >= 360.0f) 
	{
		m_moveAngle = 0.0f;
	}
	if(m_movingDirectionX)
	{
		m_pos.x -= cosf(DirectX::XMConvertToRadians(m_moveAngle)) * m_moveSpeed.x;
	}
	else
	{
		m_pos.x += cosf(DirectX::XMConvertToRadians(m_moveAngle)) * m_moveSpeed.x;
	}
	m_pos.y += sinf(DirectX::XMConvertToRadians(m_moveAngle)) * m_moveSpeed.y;

}

void C_NumberUI::MoveEffectDamage()
{
	if (!m_drawFlg)return;
	m_moveAngle = (m_lifespanTimer / m_lifespan * 180.0f) + 120;
	if (m_lifespanTimer > m_lifespan / 3 * 2)
	{
		m_alpha -= m_alphaSpeed * 2;
		m_size.x -= 0.01f;
		m_size.y -= 0.01f;
	}
	if (m_lifespanTimer <= m_lifespan / 3)
	{
		m_size.x += 0.01f;
		m_size.y += 0.01f;
	}
	m_color = {m_color.R(), m_color.G(), m_color.B(), m_alpha };
	m_frameColor = { m_frameColor.R(), m_frameColor.G(), m_frameColor.B(), m_alpha };
	m_pos.y += sinf(DirectX::XMConvertToRadians(m_moveAngle)) * m_moveSpeed.y;
}

void C_NumberUI::MoveRecovery()
{
	if (!m_drawFlg)return;
	m_moveSpeed.y -= 0.1f;
	m_moveAngle = (m_lifespanTimer / m_lifespan * 90.0f) + 90;
	if (m_lifespanTimer > m_lifespan / 3*2)
	{
		m_alpha -= m_alphaSpeed * 2;
		m_size.x -= 0.01f;
		m_size.y -= 0.01f;
	}
	if(m_lifespanTimer <= m_lifespan / 3)
	{
		m_size.x += 0.01f;
		m_size.y += 0.01f;
	}
	m_color = { m_color.R(), m_color.G(), m_color.B(), m_alpha };
	m_frameColor = { m_frameColor.R(), m_frameColor.G(), m_frameColor.B(), m_alpha };
	m_pos.y += sinf(DirectX::XMConvertToRadians(m_moveAngle)) * m_moveSpeed.y;
}

void C_NumberUI::Generate(int a_number, Math::Vector2 a_pos,Math::Vector2 a_moveSpeed, Math::Vector2 a_size,float a_angle, Math::Color a_color, Math::Color a_frameColor, float a_lifespan,bool a_movingDirectionX)
{
	if (a_number < 0)
	{
		m_minus = true;
		a_number = abs(a_number);
	}
	else
	{
		m_minus = false;
	}
	m_number = Clamp(a_number, 9999, 0);
	m_thousand = m_number / 1000;
	m_hundred = (m_number - m_thousand * 1000) / 100;
	m_ten = (m_number - m_thousand * 1000 - m_hundred * 100) / 10;
	m_one = (m_number - m_thousand * 1000 - m_hundred * 100 - m_ten * 10) / 1;
	m_pos = a_pos;
	m_drawPos = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
	m_size = a_size;
	m_angle = a_angle;
	m_color = a_color;
	m_frameColor = a_frameColor;
	m_lifespan = a_lifespan;
	m_lifespanTimer = 0;
	m_moveSpeed = a_moveSpeed;
	m_movingDirectionX = a_movingDirectionX;
	m_alpha = 1.0f;
	m_alphaSpeed = 1.0f / m_lifespan;
	UpdateMatrix();
	m_drawFlg = true;
}

void C_NumberUI::GenerateDecimal(float a_number, Math::Vector2 a_pos, Math::Vector2 a_moveSpeed, Math::Vector2 a_size, float a_angle, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_movingDirectionX, bool a_floatFlag, bool a_percent)
{
	if (a_number < 0)
	{
		m_minus = true;
		a_number = abs(a_number);
	}
	else
	{
		m_minus = false;
	}
	m_percentFlag = a_percent;
	m_floatFlag = a_floatFlag;
	m_decimal = Clamp(a_number, 9999, 0);
	m_thousand = m_decimal / 1000;
	m_hundred = (m_decimal - m_thousand * 1000) / 100;
	m_ten = (m_decimal - m_thousand * 1000 - m_hundred * 100) / 10;
	m_one = (m_decimal - m_thousand * 1000 - m_hundred * 100 - m_ten * 10) / 1;
	m_decimalOne = (m_decimal - m_thousand * 1000 - m_hundred * 100 - m_ten * 10 - m_one * 1) / 0.1f;
	m_pos = a_pos;
	m_drawPos = m_pos;
	m_size = a_size;
	m_angle = a_angle;
	m_color = a_color;
	m_frameColor = a_frameColor;
	m_lifespan = a_lifespan;
	m_lifespanTimer = 0;
	m_moveSpeed = a_moveSpeed;
	m_movingDirectionX = a_movingDirectionX;
	m_alpha = 1.0f;
	m_alphaSpeed = 1.0f / m_lifespan;
	UpdateMatrix();
	m_drawFlg = true;
}

void C_NumberUI::UpdateMatrix()
{
	//行列合成
	// アイコン用
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_iconGap.x, m_drawPos.y + m_iconGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_iconMat = m_scaleMat * m_rotMat * m_transMat;

	//マイナス(記号用)
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_minusGap.x, m_drawPos.y + m_minusGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_minusMat = m_scaleMat * m_rotMat * m_transMat;

	//パーセント(記号用)
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_percentGap.x, m_drawPos.y + m_percentGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_percentMat = m_scaleMat * m_rotMat * m_transMat;

	//千の位 
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_thousandGap.x, m_drawPos.y + m_thousandGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_thousandMat = m_scaleMat * m_rotMat * m_transMat;

	//百の位
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_hundredGap.x, m_drawPos.y + m_hundredGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_hundredMat = m_scaleMat * m_rotMat * m_transMat;

	//十の位
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_tenGap.x, m_drawPos.y + m_tenGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_tenMat = m_scaleMat * m_rotMat * m_transMat;

	//一の位
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_oneGap.x, m_drawPos.y + m_oneGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_oneMat = m_scaleMat * m_rotMat * m_transMat;

	//小数点
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_decimalGap.x, m_drawPos.y + m_decimalGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_decimalMat = m_scaleMat * m_rotMat * m_transMat;

	//小数点以下の十の位
	m_transMat = Math::Matrix::CreateTranslation(
		m_drawPos.x + m_decimalOneGap.x, m_drawPos.y + m_decimalOneGap.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_size.x, m_size.y, 1);
	m_rotMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	m_decimalOneMat = m_scaleMat * m_rotMat * m_transMat;
}

Math::Vector2 C_NumberUI::NextPos(Math::Vector2 a_pos, float a_angle, float a_distance)
{
	return Math::Vector2(a_pos.x + cosf(DirectX::XMConvertToRadians(a_angle)) * a_distance, a_pos.y + sinf(DirectX::XMConvertToRadians(a_angle)) * a_distance);
}

void C_NumberUI::UpdateGapNormal()
{
	if (m_lifespanTimer >= m_lifespan)
	{
		//寿命が尽きた場合の処理
		m_drawFlg = false;
	}

	//アイコンの間隔計算
	if (m_iconType != E_iconTypeNUI::dont_drawNUI)
	{
		m_iconGap = { 0, 0 };
	}

	//数字の間隔計算
	//千の位がある場合
	if (m_iconType != E_iconTypeNUI::dont_drawNUI)
	{
		if (m_thousand > 0) {
			m_thousandGap = NextPos(m_iconGap, m_angle, m_iconsTexWidth * m_size.x);
			m_hundredGap = NextPos(m_thousandGap, m_angle, m_numbersTexWidth * m_size.x);
			m_tenGap = NextPos(m_hundredGap, m_angle, m_numbersTexWidth * m_size.x);
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}
	else
	{
		if (m_thousand > 0) {
			m_thousandGap = { 0,0 };
			m_hundredGap = NextPos(m_thousandGap, m_angle, m_numbersTexWidth * m_size.x);
			m_tenGap = NextPos(m_hundredGap, m_angle, m_numbersTexWidth * m_size.x);
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}

	//百の位からの場合
	if (m_iconType != E_iconTypeNUI::dont_drawNUI) {
		if (m_thousand <= 0 && m_hundred > 0) {
			m_hundredGap = NextPos(m_iconGap, m_angle, m_iconsTexWidth * m_size.x);
			m_tenGap = NextPos(m_hundredGap, m_angle, m_numbersTexWidth * m_size.x);
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}
	else
	{
		if (m_thousand <= 0 && m_hundred > 0) {
			m_hundredGap = { 0,0 };
			m_tenGap = NextPos(m_hundredGap, m_angle, m_numbersTexWidth * m_size.x);
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}

	//十の位からの場合
	if (m_iconType != E_iconTypeNUI::dont_drawNUI) {
		if (m_thousand <= 0 && m_hundred <= 0 && m_ten > 0) {
			m_tenGap = NextPos(m_iconGap, m_angle, m_iconsTexWidth * m_size.x);
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}
	else
	{
		if (m_thousand <= 0 && m_hundred <= 0 && m_ten > 0)
		{
			m_tenGap = { 0,0 };
			m_oneGap = NextPos(m_tenGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}

	//一の位からの場合
	if (m_iconType != E_iconTypeNUI::dont_drawNUI) {
		if (m_thousand <= 0 && m_hundred <= 0 && m_ten <= 0 && m_one > 0) {
			m_oneGap = NextPos(m_iconGap, m_angle, m_iconsTexWidth * m_size.x);
		}
	}
	else
	{
		if (m_thousand <= 0 && m_hundred <= 0 && m_ten <= 0 && m_one >= 0)
		{
			m_oneGap = { 0,0 };
		}
	}
	//マイナスの場合
	if (m_minus)
	{
		m_thousandGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_hundredGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_tenGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		m_oneGap += { cosf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.x, sinf(DirectX::XMConvertToRadians(m_angle))* m_numbersTexWidth* m_size.y };
		if (m_iconType != E_iconTypeNUI::dont_drawNUI) {
			m_minusGap = NextPos(m_iconGap, m_angle, m_iconsTexWidth * m_size.x);
		}
		else
		{
			m_minusGap = { 0,0 };
		}
	}
	//小数点以下の数字を表示する場合
	if (m_floatFlag)
	{
		m_decimalGap = NextPos(m_oneGap, m_angle, m_numbersTexWidth * m_size.x);
		m_decimalOneGap = NextPos(m_decimalGap, m_angle, m_dotTexWidth * m_size.x);
	}

	//パーセントの場合
	if (m_percentFlag)
	{
		if (m_floatFlag) {
			m_percentGap = NextPos(m_decimalOneGap, m_angle, m_numbersTexWidth * m_size.x);
		}
		else
		{
			m_percentGap = NextPos(m_oneGap, m_angle, m_numbersTexWidth * m_size.x);
		}
	}
}

void C_NumberUI::UpdateGapRightAlignment()
{
	//パーセント表示の場合
	if (m_percentFlag) {
		m_percentGap = { 0,0 };
		if(m_floatFlag)
		{
			m_decimalOneGap= NextPos(m_percentGap, m_angle, -m_numbersTexWidth * m_size.x);
			m_decimalGap = NextPos(m_decimalOneGap, m_angle, -m_dotTexWidth * m_size.x);
			m_oneGap = NextPos(m_decimalGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		else
		{
			m_oneGap = NextPos(m_percentGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
	}
	else
	{
		if(m_floatFlag)
		{
			m_decimalOneGap = { 0,0 };
			m_decimalGap = NextPos(m_decimalOneGap, m_angle, -m_dotTexWidth * m_size.x);
			m_oneGap = NextPos(m_decimalGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		else
		{
			m_oneGap = { 0,0 };
		}
	}
	
	//十の位があるかどうか
	if (m_ten > 0 || m_hundred > 0 || m_thousand > 0)
	{
		m_tenGap = NextPos(m_oneGap, m_angle, -m_numbersTexWidth * m_size.x);
	}

	//百の位があるかどうか
	if (m_hundred > 0 || m_thousand > 0)
	{
		m_hundredGap = NextPos(m_tenGap, m_angle, -m_numbersTexWidth * m_size.x);
	}

	//千の位があるかどうか
	if (m_thousand > 0)
	{
		m_thousandGap = NextPos(m_hundredGap, m_angle, -m_numbersTexWidth * m_size.x);
	}

	//マイナスの場合
	if (m_minus)
	{
		if (m_decimal < 10) {
			m_minusGap = NextPos(m_oneGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 100 && m_decimal >= 10)
		{
			m_minusGap = NextPos(m_tenGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 1000 && m_decimal >= 100)
		{
			m_minusGap = NextPos(m_hundredGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 10000 && m_decimal >= 1000)
		{
			m_minusGap = NextPos(m_thousandGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if(m_iconType != E_iconTypeNUI::dont_drawNUI)
		{
			m_iconGap = NextPos(m_minusGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
	}
	else if(m_iconType != E_iconTypeNUI::dont_drawNUI)
	{
		if (m_decimal < 10) {
			m_iconGap = NextPos(m_oneGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 100 && m_decimal >= 10)
		{
			m_iconGap = NextPos(m_tenGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 1000 && m_decimal >= 100)
		{
			m_iconGap = NextPos(m_hundredGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
		if (m_decimal < 10000 && m_decimal >= 1000)
		{
			m_iconGap = NextPos(m_thousandGap, m_angle, -m_numbersTexWidth * m_size.x);
		}
	}
	
}
