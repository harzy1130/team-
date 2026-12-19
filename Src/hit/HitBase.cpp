#include "Pch.h"
#include "HitBase.h"
#include"hit.h"

namespace
{
    // ローカル座標の矩形を指定位置のワールド座標へ変換し、整数の RECT として返す。
    RECT WorldRect(const RECT& rect, const Math::Vector2& pos)
    {
        return RECT{static_cast<LONG>(pos.x + rect.left),
            static_cast<LONG>(pos.y + rect.top),
            static_cast<LONG>(pos.x + rect.right),
            static_cast<LONG>(pos.y + rect.bottom)};
    }

    // 小数の位置を保ったまま二つの矩形の重なりを判定する。辺の接触だけでは衝突としない。
    bool Overlaps(const RECT& a, const Math::Vector2& ap,
        const RECT& b, const Math::Vector2& bp)
    {
        // Compare in floating point so subpixel positions are preserved.
        const float left = std::max(ap.x + a.left, bp.x + b.left);
        const float right = std::min(ap.x + a.right, bp.x + b.right);
        const float bottom = std::max(ap.y + a.bottom, bp.y + b.bottom);
        const float top = std::min(ap.y + a.top, bp.y + b.top);
        return left < right && bottom < top;
    }
}

void HitBase::DrawHitBox()
{
	float zoom = 1.0f;
	if (m_pCamera)zoom = m_pCamera->GetZoomSize();
    Math::Color color = { 1.0, 1.0, 0, 1.0 };
	//キャラクタの中心点
    SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
    SHADER.m_spriteShader.DrawCircle(m_draw.x, m_draw.y, 5 * zoom, &color);
	//キャラクタの地形判定矩形
    SHADER.m_spriteShader.DrawBox(m_draw.x, m_draw.y, m_rect.right * zoom, m_rect.top * zoom, &color, false);
	//キャラクタの矩形の当たっている辺の描画
	color = {0, 1, 0, 1};
	if (m_bHitRect.bottom)SHADER.m_spriteShader.DrawTriangle(m_draw.x, m_draw.y - 15 * zoom, m_draw.x + 5 * zoom, m_draw.y - 5 * zoom, m_draw.x - 5 * zoom, m_draw.y - 5 * zoom, &color, true);
	if (m_bHitRect.top)SHADER.m_spriteShader.DrawTriangle(m_draw.x, m_draw.y + 15 * zoom, m_draw.x + 5 * zoom, m_draw.y - 5 * zoom, m_draw.x - 5 * zoom, m_draw.y - 5 * zoom, &color, true);
	if (m_bHitRect.right)SHADER.m_spriteShader.DrawTriangle(m_draw.x + 15 * zoom, m_draw.y, m_draw.x + 5 * zoom, m_draw.y - 5 * zoom, m_draw.x + 5 * zoom, m_draw.y + 5 * zoom, &color, true);
	if (m_bHitRect.left)SHADER.m_spriteShader.DrawTriangle(m_draw.x - 15 * zoom, m_draw.y, m_draw.x - 5 * zoom, m_draw.y - 5 * zoom, m_draw.x - 5 * zoom, m_draw.y + 5 * zoom, &color, true);
    color = { 0,1,1,1 };
	//キャラクタの最低判定円
	SHADER.m_spriteShader.DrawCircle(m_draw.x, m_draw.y, m_hitRange * zoom, &color, false);
    color = { 1.0, 0, 0, 1.0 };
	//登録されている円形当たり判定
    for (int i = 0; i < m_circleObjects.size(); i++)
    {
		S_CircleObjects hitCircle = GetCircleObjects(i);
		hitCircle.gap = (hitCircle.gap - m_pos) * zoom + m_draw;
        SHADER.m_spriteShader.DrawCircle(
            hitCircle.gap.x, 
            hitCircle.gap.y, 
            hitCircle.radius * zoom,&color,false);
    }
	for (auto const hitRect : m_rectObjects)
	{
		int lr = GetSign(m_scale.x);
		Math::Vector2 pos = { m_draw.x + hitRect.gap.x * lr, m_draw.y + hitRect.gap.y };
		SHADER.m_spriteShader.DrawLine((pos.x + hitRect.rect.left) * zoom, (pos.y + hitRect.rect.top) * zoom, (pos.x + hitRect.rect.right) * zoom, (pos.y + hitRect.rect.top) * zoom, &color);
		SHADER.m_spriteShader.DrawLine((pos.x + hitRect.rect.left) * zoom, (pos.y + hitRect.rect.bottom) * zoom,  (pos.x + hitRect.rect.right) * zoom, (pos.y + hitRect.rect.bottom) * zoom, &color);
		SHADER.m_spriteShader.DrawLine((pos.x + hitRect.rect.right) * zoom, (pos.y + hitRect.rect.top) * zoom,     (pos.x + hitRect.rect.right) * zoom, (pos.y + hitRect.rect.bottom) * zoom, &color);
		SHADER.m_spriteShader.DrawLine((pos.x + hitRect.rect.left) * zoom, (pos.y + hitRect.rect.top) * zoom,     (pos.x + hitRect.rect.left) * zoom, (pos.y + hitRect.rect.bottom) * zoom, &color);

	}
	for (int i = 0; i < m_obbObjects.size(); i++)
	{
		S_ObbObjects obb = GetObbObjects(i);
		obb.center = (obb.center - m_pos) * zoom + m_draw;
		DrawObb(obb.center, obb.halfSize * zoom, obb.angle, &color);
	}
}

void HitBase::DrawObb(Math::Vector2 a_center, Math::Vector2 a_halfSize, float a_angle, Math::Color* a_color)
{
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	SHADER.m_spriteShader.DrawCircle(a_center.x,a_center.y, 3, a_color);
	SHADER.m_spriteShader.DrawLine(
		a_center.x + cosf(ToRadians(a_angle)) * (a_halfSize.x) - (sinf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.y + sinf(ToRadians(a_angle)) * (a_halfSize.x) + (cosf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.x + cosf(ToRadians(a_angle)) * (a_halfSize.x) + (sinf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.y + sinf(ToRadians(a_angle)) * (a_halfSize.x) - (cosf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_color);
	SHADER.m_spriteShader.DrawLine(
		a_center.x + sinf(ToRadians(a_angle)) * (-a_halfSize.y) - (cosf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.y + cosf(ToRadians(a_angle)) * (a_halfSize.y) - (sinf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.x + sinf(ToRadians(a_angle)) * (-a_halfSize.y) + (cosf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.y + cosf(ToRadians(a_angle)) * (a_halfSize.y) + (sinf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_color);
	SHADER.m_spriteShader.DrawLine(
		a_center.x + cosf(ToRadians(a_angle)) * (-a_halfSize.x) - (sinf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.y + sinf(ToRadians(a_angle)) * (-a_halfSize.x) + (cosf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.x + cosf(ToRadians(a_angle)) * (-a_halfSize.x) + (sinf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_center.y + sinf(ToRadians(a_angle)) * (-a_halfSize.x) - (cosf(ToRadians(a_angle)) * (a_halfSize.y)),
		a_color);
	SHADER.m_spriteShader.DrawLine(
		a_center.x + sinf(ToRadians(a_angle)) * (a_halfSize.y) - (cosf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.y + cosf(ToRadians(a_angle)) * (-a_halfSize.y) - (sinf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.x + sinf(ToRadians(a_angle)) * (a_halfSize.y) + (cosf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_center.y + cosf(ToRadians(a_angle)) * (-a_halfSize.y) + (sinf(ToRadians(a_angle)) * (a_halfSize.x)),
		a_color);
}

Math::Matrix HitBase::CalcDrawMatrix()
{
	Math::Matrix mat, sMat, rMat, tMat;
	float x, y;
	x = GetSign(m_scale.x);
	y = GetSign(m_scale.y);
	Math::Vector2 scale = m_scale;
	Math::Vector2 gap = m_gap;
	gap *= { x, y };
	if (m_pCamera != nullptr)
	{
		m_draw = (m_pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
		gap *= m_pCamera->GetZoomSize();
		scale *= m_pCamera->GetZoomSize();
	}
	sMat = Math::Matrix::CreateScale(scale.x, scale.y, 1);
	rMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_angle));
	tMat = Math::Matrix::CreateTranslation(
		m_draw.x + (cosf(ToRadians(m_angle)) * gap.x) - (sinf(ToRadians(m_angle)) * gap.y),
		m_draw.y + (sinf(ToRadians(m_angle)) * gap.x) + (cosf(ToRadians(m_angle)) * gap.y), 0);
	mat = sMat * rMat * tMat;
	return mat;
}

// 中心からの半幅・半高さを指定して、ローカル座標の当たり判定矩形を設定する。
void HitBase::SetRect(long halfWidth, long halfHeight)
{
    halfWidth = std::max(0L, halfWidth);
    halfHeight = std::max(0L, halfHeight);
    m_rect = RECT{-halfWidth, halfHeight, halfWidth, -halfHeight};
}

// 不規則な矩形用。-はつけなくてもよい。
void HitBase::SetRect(long left, long top, long right, long bottom)
{
    left = abs(left);
    top = abs(top);
    right = abs(right);
    bottom = abs(bottom);
    m_rect = { -left, top, right, -bottom };
}

// どこが当たっているかをリセット
void HitBase::ResetHitRect()
{
    m_bHitRect = { false,false,false,false };
}

// 左が壁に当たっている
void HitBase::SetMapHitLeft(float a_x)
{
    m_pos.x = a_x - m_rect.left;
    m_move.x = 0;
    m_bHitRect.left = true;
}

// 上が天井に当たっている
void HitBase::SetMapHitTop(float a_y)
{
    m_pos.y = a_y - m_rect.top;
    m_move.y = 0;
    m_bHitRect.top = true;
}

// 右が壁に当たっている
void HitBase::SetMapHitRight(float a_x)
{
    m_pos.x = a_x - m_rect.right;
    m_move.x = 0;
    m_bHitRect.right = true;
}

// 下が床に触れている
void HitBase::SetMapHitBottom(float a_y)
{
    m_pos.y = a_y - m_rect.bottom;
    m_move.y = 0;
    m_bHitRect.bottom = true;
}

void HitBase::NewCircleObjects(Math::Vector2 a_gap, float a_radius)
{
    S_CircleObjects hitObj = { a_gap,a_radius };
    m_circleObjects.push_back(hitObj);
}

void HitBase::DeleteCircleObjects(std::size_t index)
{
    if (index > m_circleObjects.size())return;
    auto itr = m_circleObjects.begin();
    itr += index;
    itr = m_circleObjects.erase(itr);
    return;
}

void HitBase::NewRectObjects(Math::Vector2 a_gap, RECT a_rect)
{
    S_RectObjects hitObj = { a_gap,a_rect };
    m_rectObjects.push_back(hitObj);
}

void HitBase::DeleteRectObjects(std::size_t index)
{
    if (index > m_rectObjects.size())return;
    auto itr = m_rectObjects.begin();
    itr += index;
    itr = m_rectObjects.erase(itr);
    return;
}

void HitBase::NewObbObjects(Math::Vector2 a_center, long a_halfWidth, long a_halfHeight, float a_angle)
{
	S_ObbObjects hitObj = { a_center,{ float(a_halfWidth),float(a_halfHeight) },a_angle };
	m_obbObjects.push_back(hitObj);
}

void HitBase::DeleteObbObjects(std::size_t index)
{
    if (index > m_obbObjects.size())return;
    auto itr = m_obbObjects.begin();
    itr += index;
    itr = m_obbObjects.erase(itr);
    return;
}

void HitBase::ClearHitObjects()
{
	m_circleObjects.clear();
	m_rectObjects.clear();
	m_obbObjects.clear();
}

S_CircleObjects HitBase::GetCircleObjects(std::size_t index)
{
    if (index > m_circleObjects.size())return S_CircleObjects{ { 0,0 },0 };
    S_CircleObjects hitObj = m_circleObjects[index];
    hitObj.gap.x *= GetSign(m_scale.x);
	hitObj.gap = {
		m_pos.x + cosf(ToRadians(m_angle)) * hitObj.gap.x - sinf(ToRadians(m_angle)) * hitObj.gap.y,
		m_pos.y + sinf(ToRadians(m_angle)) * hitObj.gap.x + cosf(ToRadians(m_angle)) * hitObj.gap.y
	};
	return hitObj;
}

S_RectObjects HitBase::GetRectObjects(std::size_t index)
{
    if (index > m_rectObjects.size())return S_RectObjects{ { 0,0 },{ 0,0,0,0 } };
    S_RectObjects hitObj = m_rectObjects[index];
    hitObj.gap.x *= GetSign(m_scale.x);
    hitObj.gap += m_pos;
    return hitObj;
}

S_ObbObjects HitBase::GetObbObjects(std::size_t index)
{
	if (index > m_obbObjects.size())return S_ObbObjects{ { 0,0 },{ 0,0 },0 };
	S_ObbObjects hitObj = m_obbObjects[index];
	hitObj.halfSize.x = fabsf(hitObj.halfSize.x);
	hitObj.halfSize.y = fabsf(hitObj.halfSize.y);
	hitObj.center.x *= GetSign(m_scale.x);
	hitObj.center = Math::Vector2{
				m_pos.x + cosf(ToRadians(m_angle))* hitObj.center.x - sinf(ToRadians(m_angle)) * hitObj.center.y,
				m_pos.y + sinf(ToRadians(m_angle))* hitObj.center.x + cosf(ToRadians(m_angle)) * hitObj.center.y
	};
	hitObj.angle = GetSign(m_scale.x) < 0 ? 90 - hitObj.angle + 90 : hitObj.angle;
	hitObj.angle += m_angle;
	hitObj.angle -= hitObj.angle > 360 ? 360 : 0;
	hitObj.angle += hitObj.angle <= -360 ? 360 : 0;
	return hitObj;
}

// 当たったオブジェクトリストに引数で指定したHitBaseを持つオブジェクトを追加
void HitBase::SetAlreadyHit(HitBase* a_pHitBase)
{
    m_alreadyHit.push_back(a_pHitBase);
}

void HitBase::SetCircleObjectsGap(Math::Vector2 a_gap, std::size_t index)
{
    if (index > m_circleObjects.size())return;
    m_circleObjects[index].gap = a_gap;
}

// すでに当たっているオブジェクト記録をリセット
void HitBase::ResetAlreadyHit()
{
    m_alreadyHit.clear();
}

// 引数に入れたHitBaseを持つオブジェクトが既に当たっているかを返す。当たっていた場合はtrueを返す。
bool HitBase::GetAlreadyHit(HitBase* a_pHitBase)
{
    for (auto hits : m_alreadyHit)
    {
        if (a_pHitBase == hits)return true;
    }
    return false;
}

// 現在位置での当たり判定矩形を返す。RECT の座標は整数に変換される。
RECT HitBase::GetNowRect() const
{
    return WorldRect(m_rect, m_pos);
}

// 移動後の予測位置での当たり判定矩形を返す。RECT の座標は整数に変換される。
RECT HitBase::GetFutureRect() const
{
    return WorldRect(m_rect, GetFuturePos());
}

RECT HitBase::GetFutureRect(Math::Vector2 a_move) const
{
	return WorldRect(m_rect, m_pos + a_move);
}

void HitBase::SelectCameraTarget()
{
	if (m_pCamera == nullptr)return;
	m_pCamera->SelectTarget(&m_pos);
}

// 現在位置で相手と矩形が重なるかを調べる。辺が接するだけの場合は false を返す。
bool HitBase::IsHit(const HitBase& other) const
{
    return Overlaps(m_rect, m_pos, other.m_rect, other.m_pos);
}

// 双方が移動量を適用した後に、矩形が重なるかどうかを予測する。
bool HitBase::IsFutureHit(const HitBase& other) const
{
    return Overlaps(m_rect, GetFuturePos(), other.m_rect, other.GetFuturePos());
}

// 移動量を現在位置に一度だけ適用し、適用済みの移動量を 0 に戻す。
void HitBase::ApplyMove()
{
    m_pos += m_move;
    m_move = Math::Vector2(0.0f, 0.0f);
}
void HitBase::AddMove()
{
	m_pos += m_move;
}
// ファイル名はHitBase.csvを除いて指定する。例：CapricornHitBox.csv -> "Capricorn"
bool HitBase::LoadHitBox(const std::string& a_filePath)
{
	using namespace std;
	//ifstream・・・ファイル入力を操作するクラス
    ifstream ifs("Src/Hit/HitBox/" + a_filePath + ".hbx");
	//開く
	if (!ifs.is_open())
        return false;
	//1行読み込み
	string lineString;
	while (1)
	{
		if (getline(ifs, lineString))
		{
			istringstream iss(lineString);
			string label;
			if (getline(iss, label, ','))
			{
				if (label == "TexSize")
				{
					string width, height;
					getline(iss, width, ',');
					getline(iss, height, ',');
					m_texWidth = stoi(width);
					m_texHeight = stoi(height);
				}
				if (label == "Gap")
				{
					string gapX, gapY;
					getline(iss, gapX, ',');
					getline(iss, gapY, ',');
					Math::Vector2 gPos = { stof(gapX) * m_scale.x, stof(gapY) * m_scale.y };
					m_gap = gPos;
				}
				if (label == "HitRange")
				{
					string hitRange;
					getline(iss, hitRange, ',');
					m_hitRange = stof(hitRange) * m_scale.x;
				}
				if (label == "MapHitBox")
				{
					string left, top, right, bottom;
					getline(iss, left, ',');
					getline(iss, top, ',');
					getline(iss, right, ',');
					getline(iss, bottom, ',');
					m_rect = {  int(stof(left) * m_scale.x),
                                int(stof(top) * m_scale.y),
                                int(stof(right) * m_scale.x),
                                int(stof(bottom) * m_scale.y) };
				}
				if (label == "Circle")
				{
					string gapX, gapY, radius;
					getline(iss, gapX, ',');
					getline(iss, gapY, ',');
					getline(iss, radius, ',');
					Math::Vector2 gap = { stof(gapX) * m_scale.x, stof(gapY) * m_scale.y };
                    m_circleObjects.push_back({gap, stof(radius) * m_scale.x});
				}
				if (label == "Rect")
				{
					string gapX, gapY, left, top, right, bottom;
					getline(iss, gapX, ',');
					getline(iss, gapY, ',');
					getline(iss, left, ',');
					getline(iss, top, ',');
					getline(iss, right, ',');
					getline(iss, bottom, ',');
					Math::Vector2 gap = { stof(gapX) * m_scale.x, stof(gapY) * m_scale.y };
					Math::Vector2 halfSize = {stof(right) * m_scale.x, stof(bottom) * m_scale.y};
					m_obbObjects.push_back({ gap, halfSize, 0 });
				}
			}
		}
		else break;
	}
	ifs.close();
	return true;
}

void HitBase::MapHitCheck()
{
	m_pHit->MapHitCheck(this); 
}

void HitBase::IfHitEnemy(EnemyBase* a_pEnemy)
{
}

void HitBase::IfHitBoss(C_BossBase* a_pBoss)
{
}

void HitBase::IfHitPlayer(C_PlayerBase* a_pPlayer)
{
}
