#include "Cursor.h"
#include"Application/main.h"

Math::Vector2 C_Cursor::GetMousePos()
{
	POINT mouse;
	GetCursorPos(&mouse);
	ScreenToClient(APP.m_window.GetWndHandle(), &mouse);
	mouse.x -= 640;
	mouse.y -= 360;
	//mouse.x -= 800;
	//mouse.y -= 500;
	mouse.y *= -1;
	Math::Vector2 pos = { static_cast<float>(mouse.x), static_cast<float>(mouse.y) };
	POINT screenMouse = mouse;
	return pos;
}

int C_Cursor::GetMouseWheel()
{
	//マウスホイールの状態を取得
	int val = APP.m_window.GetMouseWheelVal();
	if(val > 0)
	{
		return -1;
	}
	else if(val < 0)
	{
		return 1;
	}
	return 0;
}

bool C_Cursor::MouseLeftButtonClick()
{
	if(GetAsyncKeyState(VK_LBUTTON) & 0x8000)
	{
		if(!m_bLeftButtonPressed)
		{
			m_bLeftButtonPressed = true;
			return false;
		}
	}
	else
	{
		if (m_bLeftButtonPressed)
		{
			m_bLeftButtonPressed = false;
			return true;
		}
		m_bLeftButtonPressed = false;
	}
	return false;
}

bool C_Cursor::MouseRightButtonClick()
{
	if(GetAsyncKeyState(VK_RBUTTON) & 0x8000)
	{
		if(!m_bRightButtonPressed)
		{
			m_bRightButtonPressed = true;
			return false;
		}
	}
	else
	{
		if (m_bRightButtonPressed)
		{
			m_bRightButtonPressed = false;
			return true;
		}
		m_bRightButtonPressed = false;
	}
	return false;
}
