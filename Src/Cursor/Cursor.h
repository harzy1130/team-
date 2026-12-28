#pragma once
#include"Constants/Constants.h"
class C_Cursor
{
public:

    Math::Vector2 GetMousePos();
    int GetMouseWheel();  

	bool MouseLeftButtonClick();
	bool MouseRightButtonClick();

    C_Cursor(const C_Cursor&) = delete;
    C_Cursor& operator=(const C_Cursor&) = delete;
    C_Cursor(C_Cursor&&) = delete;
    C_Cursor& operator=(C_Cursor&&) = delete;

    static C_Cursor& GetInstance()
    {
        static C_Cursor instance;
        return instance;
    }

	E_CursorMode GetCursorMode() { return m_mode; } 
	void SetCursorMode(E_CursorMode mode) {m_mode = mode;}

private:
    C_Cursor() {};
    ~C_Cursor() {};

    Math::Vector2 m_pos;

	E_CursorMode m_mode = E_CursorMode::normal;
	bool m_bLeftButtonPressed = false;
	bool m_bRightButtonPressed = false;

};

