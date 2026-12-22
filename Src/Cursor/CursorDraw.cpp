#include "CursorDraw.h"
#include "Cursor.h"
#include"Pch.h"

void C_CursorDraw::Init(C_Cursor& cursor)
{
	m_pCursor = &cursor;
	std::string path = "Src/Cursor/CursorTexture/";
	m_CursorTex[E_CursorMode::normal].Load(path + "cursor.png");
	m_CursorTex[E_CursorMode::hand].Load(path + "mouseHand.png");
	m_CursorTex[E_CursorMode::grasp].Load(path + "mouseLongPress.png");
	m_CursorTex[E_CursorMode::inGame].Load(path + "mouseSword.png");
}

void C_CursorDraw::Draw()
{
	Math::Color color{ 1.0f,1.0f,1.0f,1.0f };
	switch (m_pCursor->GetCursorMode())
	{
	case E_CursorMode::normal:
		DrawTexFromTex(&m_CursorTex[E_CursorMode::normal], m_pCursor->GetMousePos(), {1.0,1.0}, 0, color);
		//DrawTexFromTex(&m_gearTex[m_playerGear[i].index], { m_playerGear[i].pos.x, m_playerGear[i].pos.y }, { 1.0, 1.0 }, 0, color);
		break;
	case E_CursorMode::hand:
		DrawTexFromTex(&m_CursorTex[E_CursorMode::hand], m_pCursor->GetMousePos(), {1.0,1.0}, 0, color);
		break;
	case E_CursorMode::grasp:
		DrawTexFromTex(&m_CursorTex[E_CursorMode::grasp], m_pCursor->GetMousePos(), {1.0,1.0}, 0, color);
		break;
	case E_CursorMode::inGame:
		DrawTexFromTex(&m_CursorTex[E_CursorMode::inGame], m_pCursor->GetMousePos(), {1.0,1.0}, 0, color);
		break;
	default:
		break;
	}
}
