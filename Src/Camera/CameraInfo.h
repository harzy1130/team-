#pragma once
#include "Constants/Constants.h"
#include <algorithm>
#include <vector>

class C_Map;
//シングルトン化予定
class C_CameraInfo
{
public:

	//セッター
	void Shake(float a_power, int a_time) { S_ShakeData shakeData = { a_power, a_time }; m_shakeDatas.push_back(shakeData); }
	void Zoom(float a_destZoomSize) { m_zoomMode = ZoomMode::AutoMode; m_destZoomSize = a_destZoomSize; }
	void Zoom(ZoomMode a_zoomMode, float a_destZoomSize, float a_parm);
	
	void SelectTarget(Math::Vector2* a_targetPos) { m_pTarget = a_targetPos; }

	//ゲッター
	Math::Vector2 GetPos() { return m_pos; }
	Math::Vector2 ToDrawPos(const Math::Vector2& a_pos) { return (a_pos - m_pos) * m_zoomSize; }
	Math::Vector2 ToWorldPos(const Math::Vector2& a_pos) { return (Math::Vector2(a_pos / m_zoomSize) + m_pos); }
	// 演出側からも使える汎用の位置操作・通常追従先の取得。
	void SetPos(const Math::Vector2& position) { m_pos = position; }
	Math::Vector2 GetFollowPosition() const
	{
		if (m_pTarget == nullptr) return m_pos;
		return {
			std::max(m_range.second.x, std::min(m_pTarget->x, m_range.first.x)),
			std::max(m_range.second.y, std::min(m_pTarget->y, m_range.first.y)) };
	}

	float GetZoomSize() { return m_zoomSize; }
	float GetDestZoomSize() { return m_destZoomSize; }
	Math::Vector2 GetCameraMaxPos() { return m_range.first; }
	Math::Vector2 GetCameraMinPos() { return m_range.second; }



	static C_CameraInfo& GetInstance()
	{
		static C_CameraInfo instance;
		return instance;
	}
private:

	void Update();
	void Init(C_Map* a_pMap);

	friend class C_Camera;
	C_CameraInfo() {};
	~C_CameraInfo() {};
	void ShakeUpdate();
	void ZoomUpdate();
	C_Map* m_pMap = nullptr;
	std::vector<S_ShakeData> m_shakeDatas;
	Math::Vector2 m_pos;
	Math::Vector2 m_target;
	Math::Vector2* m_pTarget = nullptr;
	//firstが最大、secondが最少
	std::pair<Math::Vector2, Math::Vector2> m_range;
	float m_shakePower = 0;
	int m_shakeTime = 0;
	float m_zoomSize = 1.0f;
	float m_destZoomSize = 1.0f;
	float m_zoomVelocity = 0.0f;
	static constexpr float ZOOM_SMOOTH_FRAMES = 10.0f;
	ZoomMode m_zoomMode = ZoomMode::AutoMode;
	int m_zoomTime = 0;
	float m_zoomStep = 0.0f;
	float m_zoomSpeed = 0.0f;

};

#define CAMERA_INFO C_CameraInfo::GetInstance()