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
