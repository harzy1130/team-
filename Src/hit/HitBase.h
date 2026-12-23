#pragma once
#include"Pch.h"
#include"Camera/Camera.h"
#include"Constants/Constants.h"
using namespace std;

class C_Hit;
class C_Camera;
class EnemyBase;
class C_BossBase;
class C_PlayerBase;
// World coordinates use +Y upwards. m_rect is relative to m_pos.
class HitBase
{
public:
    // 派生クラスのオブジェクトを基底クラス経由でも安全に破棄できるようにする。
    virtual ~HitBase() = default;

    // デバッグ用の矩形表示
    void DrawHitBox();
    void DrawObb(Math::Vector2 a_center, Math::Vector2 a_halfSize, float a_angle, Math::Color* a_color);
	// 画像描画用の行列を計算する。
	Math::Matrix CalcDrawMatrix();
    // 現在のワールド座標を設定する。
    void SetPos(float x, float y) { m_pos = Math::Vector2(x, y); }
    // 次に適用する X・Y 方向の移動量を設定する。
    void SetMove(float x, float y) { m_move = Math::Vector2(x, y); }
    // 中心からの半幅・半高さを指定して、ローカル座標の当たり判定矩形を設定する。
    void SetRect(long halfWidth, long halfHeight);
    // 不規則な矩形用。-はつけなくてもよい。
    void SetRect(long left, long top, long right, long bottom);
    // 中心からの半径で円判定用の円を設定
    void SetRadius(float a_radius) { m_radius = a_radius; }
    // どこが当たっているかをリセット
    void ResetHitRect();
    // 左が壁に当たっている
    void SetMapHitLeft(float a_x);
    // 上が天井に当たっている
    void SetMapHitTop(float a_y);
    // 右が壁に当たっている
    void SetMapHitRight(float a_x);
    // 下が床に触れている
    void SetMapHitBottom(float a_y);
	// どこが当たっているかをセット
	void SetHitRect(S_HitRect a_hitRect) { m_bHitRect = a_hitRect; }
	// 各HitRectの値をセットする
	void SetHitRectLeft(bool a_bHit) { m_bHitRect.left = a_bHit; }
	void SetHitRectRight(bool a_bHit) { m_bHitRect.right = a_bHit; }
	void SetHitRectTop(bool a_bHit) { m_bHitRect.top = a_bHit; }
	void SetHitRectBottom(bool a_bHit) { m_bHitRect.bottom = a_bHit; }
	
    // 当たったオブジェクトリストに引数で指定したHitBaseを持つオブジェクトを追加
    void SetAlreadyHit(HitBase* a_pHitBase);
	void SetHitRange(float a_hitRange) { m_hitRange = a_hitRange; }
    void SetCircleObjectsGap(Math::Vector2 a_gap, std::size_t index);
    // すでに当たっているオブジェクト記録をリセット
    void ResetAlreadyHit();
    // 新しく円を追加
    void NewCircleObjects(Math::Vector2 a_gap, float a_radius);
    // 円を削除
    void DeleteCircleObjects(std::size_t index);
	// 新しく回転矩形を追加。a_centerは物体の中心からの座標、a_halfWidthとa_halfHeightは半幅・半高さ、a_angleは回転角度（度数法）です。
	void NewObbObjects(Math::Vector2 a_center, long a_halfWidth, long a_halfHeight, float a_angle = 0.0f);
	// 回転矩形を削除
	void DeleteObbObjects(std::size_t index);

    // 引数に入れたHitBaseを持つオブジェクトが既に当たっているかを返す。当たっていた場合はtrueを返す。
    bool GetAlreadyHit(HitBase* a_pHitBase);
    // 現在のワールド座標を返す。
    Math::Vector2 GetPos() const { return m_pos; }
	// 描画座標を返す。カメラの位置を引いた座標になる。
	Math::Vector2 GetDrawPos() const { return m_draw; }
    // まだ適用していない移動量を返す。
    Math::Vector2 GetMove() const { return m_move; }
    // 現在位置に移動量を加えた、移動後の予測座標を返す。
    Math::Vector2 GetFuturePos() const { return m_pos + m_move; }
	// 物体の中心位置が画像からどれだけずれているかを返す。画像の中心が物体の中心と同じ場合は (0,0) を返す。
    Math::Vector2 GetGap() const { return m_gap; }
    // 物体の中心を基準としたローカル座標の当たり判定矩形を返す。
    RECT GetRect() const { return m_rect; }
    // 現在位置での当たり判定矩形を返す。RECT の座標は整数に変換される。
    RECT GetNowRect() const;
    // 移動後の予測位置での当たり判定矩形を返す。RECT の座標は整数に変換される。
    RECT GetFutureRect() const;
    RECT GetFutureRect(Math::Vector2 a_move) const;
    // 物体を中心とした円の半径を返す
    float GetRadius()const { return m_radius; }
	// すべての当たり判定を削除する。矩形・円・回転矩形すべてを削除する。
    void ClearHitObjects();
    // 当たり判定用の円を呼び出す
    S_CircleObjects GetCircleObjects(std::size_t index);
    // 当たり判定用の円の総数を呼び出す
    std::size_t GetCircleObjectsCount() { return m_circleObjects.size(); }

    S_RectObjects GetRectObjects(std::size_t index);

    std::size_t GetRectObjectsCount() { return m_rectObjects.size(); }

    S_ObbObjects GetObbObjects(std::size_t index);

    std::size_t GetObbObjectsCount() { return m_obbObjects.size(); }

    float GetHitRange() { return m_hitRange; }

    // 現在の当たり判定の上端をワールド座標で返す（Y 軸は上向きが正）。
    float GetHitTop() const { return m_pos.y + m_rect.top; }
    // 現在の当たり判定の下端をワールド座標で返す。
    float GetHitBottom() const { return m_pos.y + m_rect.bottom; }
    // 現在の当たり判定の左端をワールド座標で返す。
    float GetHitLeft() const { return m_pos.x + m_rect.left; }
    // 現在の当たり判定の右端をワールド座標で返す。
    float GetHitRight() const { return m_pos.x + m_rect.right; }
	// どこが当たっているかを返す
	S_HitRect GetHitRect() const { return m_bHitRect; }
    // カメラへのターゲットセットに用いる
    void SelectCameraTarget();
    // Only positive-area overlap counts as a hit; touching edges do not.
    // 現在位置で相手と矩形が重なるかを調べる。辺が接するだけの場合は false を返す。
    bool IsHit(const HitBase& other) const;
    // Predict overlap after both objects apply their pending moves.
    // 双方が移動量を適用した後に、矩形が重なるかどうかを予測する。
    bool IsFutureHit(const HitBase& other) const;
    // Apply once after any collision correction, then clear the pending move.
    // 移動量を現在位置に一度だけ適用し、適用済みの移動量を 0 に戻す。
    void ApplyMove();
	void AddMove();
    // HitBaseを読み込む
	bool LoadHitBox(const std::string& a_filePath);

    //地形判定緊急用
    void MapHitCheck();
    
    // 敵と当たった時に行う処理
    virtual void IfHitEnemy(EnemyBase* a_pEnemy);
    // ボスと当たった時に行う処理
    virtual void IfHitBoss(C_BossBase* a_pBoss);

	virtual void IfHitPlayer(C_PlayerBase* a_pPlayer);

    void SetHitClass(C_Hit* a_pHit) { m_pHit = a_pHit; };
    void SetCameraClass(C_Camera* a_pCamera) { m_pCamera = a_pCamera; };
    C_Hit* GetHitClass() { return m_pHit; };
    C_Camera* GetCameraClass() { return m_pCamera; };

protected:
    RECT m_rect{};
    std::vector<S_CircleObjects> m_circleObjects;
    std::vector<S_RectObjects> m_rectObjects;
	std::vector<S_ObbObjects> m_obbObjects;
    S_HitRect m_bHitRect;
    Math::Vector2 m_pos{ 0.0f, 0.0f };
    Math::Vector2 m_draw{ 0.0f, 0.0f };
    Math::Vector2 m_scale{ 1.0f, 1.0f };
    Math::Vector2 m_move{ 0.0f, 0.0f };
	Math::Vector2 m_gap{ 0.0f, 0.0f };
	float m_angle = 0;
    float m_radius = 0;
	float m_hitRange = 0;
	int m_texWidth = 0;
	int m_texHeight = 0;
    C_Camera* m_pCamera = nullptr;
    C_Hit* m_pHit = nullptr;

private:
    std::vector<HitBase*> m_alreadyHit;
    //矩形判定はOBBに置き換えるため使わないで！！
    void NewRectObjects(Math::Vector2 a_gap, RECT a_rect);
    void DeleteRectObjects(std::size_t index);
};
