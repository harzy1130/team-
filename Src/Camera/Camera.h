#pragma once
#include"Map/Map.h"
#include "CameraInfo.h"
#include <algorithm>

class C_Map;
class C_Camera {
public:
	C_Camera() = default;
	~C_Camera() = default;


	void Update() {CAMERA_INFO.Update(); }
	void Init(C_Map* a_pMap) { CAMERA_INFO.Init(a_pMap); }

	void Shake(float a_power, int a_time) { CAMERA_INFO.Shake(a_power, a_time); }
	void Zoom(float a_destZoomSize) { CAMERA_INFO.Zoom(a_destZoomSize); }
	void Zoom(ZoomMode a_zoomMode, float a_destZoomSize, float a_parm) { CAMERA_INFO.Zoom(a_zoomMode, a_destZoomSize, a_parm); }
	//セッター
	void SelectTarget(Math::Vector2* a_targetPos) { CAMERA_INFO.SelectTarget(a_targetPos); }

	//ゲッター
	Math::Vector2 GetPos() { return CAMERA_INFO.GetPos(); }
	// 演出側からも使える汎用の位置操作・通常追従先の取得。
	void SetPos(const Math::Vector2& position) { CAMERA_INFO.SetPos(position); }
	Math::Vector2 GetFollowPosition() const
	{
		return CAMERA_INFO.GetFollowPosition();
	}

	float GetZoomSize() { return CAMERA_INFO.GetZoomSize(); }
	float GetDestZoomSize() { return CAMERA_INFO.GetDestZoomSize(); }
	Math::Vector2 GetCameraMaxPos() { return CAMERA_INFO.GetCameraMaxPos(); }
	Math::Vector2 GetCameraMinPos() { return CAMERA_INFO.GetCameraMinPos(); }

private:
	
};