#pragma once
#include"Map/Map.h"
#include <algorithm>

class C_Map;
class C_Camera {
public:
	C_Camera() = default;
	~C_Camera() = default;


	void Update();
	void Init(C_Map* a_pMap);

	void Shake(float a_power, int a_time) { S_ShakeData shakeData = { a_power, a_time }; m_shakeDatas.push_back(shakeData); }
	void Zoom(float a_destZoomSize) {m_zoomMode = ZoomMode::AutoMode; m_destZoomSize = a_destZoomSize; }
	void Zoom(ZoomMode a_zoomMode, float a_destZoomSize, float a_parm);
	//セッター
	void SelectTarget(Math::Vector2* a_targetPos) { m_pTarget = a_targetPos; }

	//ゲッター
	Math::Vector2 GetPos() { return m_pos; }
	// 演出側からも使える汎用の位置操作・通常追従先の取得。
	void SetPos(const Math::Vector2& position) { m_pos = position; }
	Math::Vector2 GetFollowPosition() const
	{
		if (m_pTarget == nullptr) return m_pos;
		return {
			std::max(m_range.second.x, std::min(m_pTarget->x, m_range.first.x)),
			std::max(m_range.second.y, std::min(m_pTarget->y, m_range.first.y))};
	}

	float GetZoomSize() { return m_zoomSize; }
	float GetDestZoomSize() { return m_destZoomSize; }
	Math::Vector2 GetCameraMaxPos() { return m_range.first; }
	Math::Vector2 GetCameraMinPos() { return m_range.second; }

private:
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