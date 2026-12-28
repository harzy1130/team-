#pragma once

class Scene;
//このクラスはシングルトン化します！！！
class C_KeyInput
{
public:
	bool GetKeyPress(int a_keyCode);
	bool GetKeyPressOnce(int a_keyCode);
	bool GetKeyRelease(int a_keyCode);
	bool GetKeyLongPress(int a_keyCode, int a_time);
	bool GetKeyTap(int a_keyCode, int a_time);

	static C_KeyInput& GetInstance()
	{
		static C_KeyInput instance;
		return instance;
	}

private:
	C_KeyInput() {};
	~C_KeyInput() {};

	friend class Scene;
	void Update();

	bool m_bKeyFlg[256] = { false };
	bool m_bBeforeKeyFlg[256] = { false };
	int m_KeyPressTime[256] = { 0 };
};

#define KEY C_KeyInput::GetInstance()