#pragma once
class C_Cursor;
class C_CursorDraw
{
public:
    C_CursorDraw() {};
    ~C_CursorDraw(){};

	void Init(C_Cursor& cursor);
    void Draw();

private:
	C_Cursor* m_pCursor = nullptr;
	KdTexture m_CursorTex[4];
};
