#pragma once
class C_Cursor
{
public:

    Math::Vector2 GetMousePos();

    C_Cursor(const C_Cursor&) = delete;
    C_Cursor& operator=(const C_Cursor&) = delete;
    C_Cursor(C_Cursor&&) = delete;
    C_Cursor& operator=(C_Cursor&&) = delete;

    static C_Cursor& GetInstance()
    {
        static C_Cursor instance;
        return instance;
    }

private:
    C_Cursor() {};
    ~C_Cursor() {};

    Math::Vector2 m_pos;
};

