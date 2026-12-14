#pragma once
#include "Constants/Constants.h"
#include "Camera/Camera.h"

using namespace std;

class C_Camera;
class C_AoEUI
{
public:
	void Init(C_Camera* a_pCamera);
	void Update();
	void Draw();
	void Release();
	
	void AddAoE(Math::Vector2 a_pos, Math::Vector2 a_size, AoEType a_type, float a_timer)
	{
		Math::Vector2 size = a_size / 100;
		S_AoEData data = { a_pos, a_type, size, a_timer };
		m_aoeDataList.push_back(data);
	}
	void AddAoE(int a_id, Math::Vector2 a_pos, Math::Vector2 a_size, AoEType a_type)
	{
		Math::Vector2 size = a_size / 100;
		S_AoEData data = { a_pos, a_type, size, 60 };
		m_aoeDataMap[a_id] = data;
	}
	void RemoveAoE(int a_id)
	{
		m_aoeDataMap.erase(a_id);
	}
private:
	KdTexture m_circleAoETex;
	
	vector<S_AoEData> m_aoeDataList;
	map<int, S_AoEData> m_aoeDataMap;
	C_Camera* m_pCamera;
};