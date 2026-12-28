#include "KeyInput.h"

bool C_KeyInput::GetKeyPress(int a_keyCode)
{
	if (GetAsyncKeyState(a_keyCode) & 0x8000)
	{
		m_bKeyFlg[a_keyCode] = true;
		return true;
	}
	else m_bKeyFlg[a_keyCode] = false;
	return false;
}

bool C_KeyInput::GetKeyPressOnce(int a_keyCode)
{
	if (GetAsyncKeyState(a_keyCode) & 0x8000)
	{
		if (!m_bBeforeKeyFlg[a_keyCode])
		{
			m_bKeyFlg[a_keyCode] = true;
			return true;
		}
	}
	else m_bKeyFlg[a_keyCode] = false;
	return false;
}

bool C_KeyInput::GetKeyRelease(int a_keyCode)
{
	if (GetAsyncKeyState(a_keyCode) & 0x8000) m_bKeyFlg[a_keyCode] = true;
	else if(m_bBeforeKeyFlg[a_keyCode])
	{
		m_bKeyFlg[a_keyCode] = false;
		return true;
	}
	return false;
}

bool C_KeyInput::GetKeyLongPress(int a_keyCode, int a_time)
{
	if (GetAsyncKeyState(a_keyCode) & 0x8000)
	{
		m_bKeyFlg[a_keyCode] = true;
		if (m_KeyPressTime[a_keyCode] >= a_time)
		{
			return true;
		}
	}
	else
	{
		m_bKeyFlg[a_keyCode] = false;
	}
	return false;
}

bool C_KeyInput::GetKeyTap(int a_keyCode, int a_time)
{
	if (GetAsyncKeyState(a_keyCode) & 0x8000)
	{
		m_bKeyFlg[a_keyCode] = true;
	}
	else if (m_bBeforeKeyFlg[a_keyCode])
	{
		m_bKeyFlg[a_keyCode] = false;
		if (m_KeyPressTime[a_keyCode] <= a_time)
		{
			return true;
		}
	}
	else
	{
		m_bKeyFlg[a_keyCode] = false;
	}
	return false;
}



void C_KeyInput::Update()
{
	for (int i = 0; i < 256; i++)
	{
		m_bBeforeKeyFlg[i] = m_bKeyFlg[i];
		if(m_bKeyFlg[i]) m_KeyPressTime[i]++;
		else m_KeyPressTime[i] = 0;
		m_bKeyFlg[i] = false;
	}
}
