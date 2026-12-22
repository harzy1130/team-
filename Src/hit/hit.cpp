#include"Hit.h"
#include"HitBase.h"
#include"Map/Map.h"
#include"Pch.h"
#include "Enemy/EnemyManager.h"
#include "Boss/BossManager.h"
#include "Player/PlayerBase.h"
#include <cmath>

void C_Hit::Init(C_Map* a_pMap, EnemyManager* a_pEnemyManager, C_BossManager* a_pBossManager, C_PlayerBase* a_pPlayer)
{
	SetMapClass(a_pMap);
	SetEnemyManager(a_pEnemyManager);
	SetBossClass(a_pBossManager);
	SetPlayerClass(a_pPlayer);
}

void C_Hit::MapHitCheck(HitBase* a_pHitBase)
{
	//壁に当たっている状態から地面に貫通するとすり抜けるので要修正
	float maxSpeed = std::min(std::min(a_pHitBase->GetRect().right - a_pHitBase->GetRect().left - 1, a_pHitBase->GetRect().top - a_pHitBase->GetRect().bottom - 1), static_cast<long>(CHIP_SIZE - 1));
	maxSpeed = std::max(maxSpeed, 1.0f);
	Math::Vector2 startPos = a_pHitBase->GetPos();
	Math::Vector2 vector = a_pHitBase->GetMove();
	//if (a_pHitBase->GetHitRect().bottom)vector.y = std::max(vector.y, 0.0f);
	//if (a_pHitBase->GetHitRect().top)vector.y = std::min(vector.y, 0.0f);
	//if (a_pHitBase->GetHitRect().left)vector.x = std::max(vector.x, 0.0f);
	//if (a_pHitBase->GetHitRect().right)vector.x = std::min(vector.x, 0.0f);
	Math::Vector2 move = vector;
	a_pHitBase->SetMove(move.x, move.y);
	vector.Normalize();
	a_pHitBase->ResetHitRect();

	Math::Vector2 nowStep{0,0};
	Math::Vector2 nextStep{ 0,0 };
	while(move != Math::Vector2{0,0} && vector != Math::Vector2{0,0})
	{
		vector.Normalize();
		//移動量がmaxSpeedを超えている場合は、maxSpeed分だけ足しこむ。
		bool remainingX = fabsf(move.x) > fabsf(maxSpeed * vector.x);
		bool remainingY = fabsf(move.y) > fabsf(maxSpeed * vector.y);
		if (remainingX || remainingY)
		{
			nextStep += maxSpeed * vector;
			move -= vector * maxSpeed;
		}
		// 移動量がmaxSpeedを超えていない場合は、残りの移動量を足しこむ。
		else 
		{
			nextStep += move;
			move = { 0,0 };
		}

		bool bHit = MapHitCheck(a_pHitBase, nowStep, &nextStep, &vector);
		if (bHit)
		{
			nextStep = a_pHitBase->GetPos() - startPos;
		}
		nowStep = nextStep;
		if (vector.x == 0)move.x = 0;
		if (vector.y == 0)move.y = 0;
		//if (bHit)
		//{
		//	a_pHitBase->SetMove(0, 0);
		//	break;
		//}
	}

	return;
}

bool C_Hit::EnemyHitCheck(HitBase* a_pHitBase)
{
	bool bHit = false;
	for (int en = 0;en < m_pEnemyManager->GetCount();en++) 
	{
		EnemyBase* enemy = m_pEnemyManager->GetEnemy(en);
		if ( !enemy->GetAlive())continue;
		if (a_pHitBase->GetAlreadyHit(enemy))continue;
		//すべての当たり判定をチェック
		bool isHit = CheckHitBox(a_pHitBase, enemy);
		if (isHit)
		{
			a_pHitBase->SetAlreadyHit(enemy);
			a_pHitBase->IfHitEnemy(enemy);
			bHit = true;
		}
	}
	return bHit;
}

bool C_Hit::BossHitCheck(HitBase* a_pHitBase)
{
	bool bHit = false;
	if (m_pBoss == nullptr)return false;
	for (int i = 0; i < m_pBoss->GetBossCount(); i++)
	{
		C_BossBase* boss = m_pBoss->GetBoss(i);
		if (boss == nullptr)continue;
		if (!boss->GetAlive())continue;
		if (a_pHitBase->GetAlreadyHit(boss))continue;
		//すべての当たり判定をチェック
		bool isHit = CheckHitBox(a_pHitBase, boss);
		if (!isHit)
		{
			for (int i = 0; i < boss->GetParentCount(); i++)
			{
				C_BossBase* parent = boss->GetParent(i);
				if (parent == nullptr || !parent->GetAlive()) continue;
				isHit = CheckHitBox(a_pHitBase, parent);
				if (isHit) break;
			}
		}
		if (isHit)
		{
			a_pHitBase->SetAlreadyHit(boss);
			a_pHitBase->IfHitBoss(boss);
			bHit = true;
		}
	}
	return bHit;
}

bool C_Hit::PlayerHitCheck(HitBase* a_pHitBase)
{
	if (m_pPlayer == nullptr)return false;
	if (!m_pPlayer->GetAFlg())return false;
	if (a_pHitBase->GetAlreadyHit(m_pPlayer))return false;
	bool isHit = CheckHitBox(a_pHitBase, m_pPlayer);
	if (isHit)
	{
		a_pHitBase->SetAlreadyHit(m_pPlayer);
		a_pHitBase->IfHitPlayer(m_pPlayer);
		return true;
	}
	return false;
}

bool C_Hit::CircleHit(Math::Vector2 a_pos1, float a_radius1, Math::Vector2 a_pos2, float a_radius2)
{
	float compareDist = a_radius1 + a_radius2;
	if (compareDist > GetDist(a_pos1, a_pos2))return true;
	return false;
}

bool C_Hit::RectCircleHit(Math::Vector2 a_rectPos, RECT a_rect, Math::Vector2 a_circlePos, float a_circleRadius)
{
 	RECT rect = CreateRectPos(a_rect.right + a_circleRadius, a_rect.top, a_rectPos);
	if (RectInPos(rect, a_circlePos))return true;
	rect = CreateRectPos(a_rect.right, a_rect.top + a_circleRadius, a_rectPos);
	if (RectInPos(rect, a_circlePos))return true;
	Math::Vector2 corner;
	corner = { a_rectPos.x + a_rect.right,a_rectPos.y + a_rect.top };
	if (CircleHit(corner,a_circleRadius,a_circlePos,0))return true;
	corner = { a_rectPos.x + a_rect.right,a_rectPos.y + a_rect.bottom };
	if (CircleHit(corner,a_circleRadius,a_circlePos,0))return true;
	corner = { a_rectPos.x + a_rect.left,a_rectPos.y + a_rect.top };
	if (CircleHit(corner,a_circleRadius,a_circlePos,0))return true;
	corner = { a_rectPos.x + a_rect.left,a_rectPos.y + a_rect.bottom };
	if (CircleHit(corner,a_circleRadius,a_circlePos,0))return true;
	return false;
}

bool C_Hit::RectHit(Math::Vector2 a_pos1, RECT a_rect1, Math::Vector2 a_pos2, RECT a_rect2)
{
	RECT rect1 = CreateRectPos(a_rect1.right, a_rect1.top, a_pos1);
	RECT rect2 = CreateRectPos(a_rect2.right, a_rect2.top, a_pos2);
	const float left = std::max(rect1.left, rect2.left);
	const float right = std::min(rect1.right, rect2.right);
	const float bottom = std::max(rect1.bottom, rect2.bottom);
	const float top = std::min(rect1.top, rect2.top);
	return left < right && bottom < top;
}

bool C_Hit::ObbHit(S_ObbObjects a_obb1, S_ObbObjects a_obb2)
{
	Math::Vector2 axis[4]{
		GetAxisX(a_obb1),
		GetAxisY(a_obb1),
		GetAxisX(a_obb2),
		GetAxisY(a_obb2),
	};

	for (int i = 0; i < 4; i++)
	{
		if(!CheckSAT(a_obb1, a_obb2, axis[i])) return false;
	}
	return true;
}

bool C_Hit::ObbCircleHit(S_ObbObjects a_obb, Math::Vector2 a_circlePos, float a_circleRadius)
{
	Math::Vector2 dis = a_circlePos - a_obb.center;
	float localX = dis.x * cosf(ToRadians(a_obb.angle)) + dis.y * sinf(ToRadians(a_obb.angle));
	float localY = -dis.x * sinf(ToRadians(a_obb.angle)) + dis.y * cosf(ToRadians(a_obb.angle));
	float closestX = Clamp(localX, a_obb.halfSize.x, -a_obb.halfSize.x);
	float closestY = Clamp(localY, a_obb.halfSize.y, -a_obb.halfSize.y);
	float dx = localX - closestX;
	float dy = localY - closestY;
	return (dx * dx + dy * dy) < (a_circleRadius * a_circleRadius);
}

Math::Vector2 C_Hit::GetAxisX(const S_ObbObjects& a_obb)
{
	return {
		cosf(ToRadians(a_obb.angle)),
		sinf(ToRadians(a_obb.angle))
	};
}

Math::Vector2 C_Hit::GetAxisY(const S_ObbObjects& a_obb)
{
	return {
		-sinf(ToRadians(a_obb.angle)),
		cosf(ToRadians(a_obb.angle))
	};
}

bool C_Hit::CheckSAT(const S_ObbObjects& a_obb1, const S_ObbObjects& a_obb2, Math::Vector2 axis)
{
	Math::Vector2 axis1X = GetAxisX(a_obb1);
	Math::Vector2 axis1Y = GetAxisY(a_obb1);

	Math::Vector2 axis2X = GetAxisX(a_obb2);
	Math::Vector2 axis2Y = GetAxisY(a_obb2);

	float center1 = axis.Dot(a_obb1.center);
	float center2 = axis.Dot(a_obb2.center);
	float radius1 = a_obb1.halfSize.x * fabsf(axis.Dot(axis1X)) + a_obb1.halfSize.y * fabsf(axis.Dot(axis1Y));
	float radius2 = a_obb2.halfSize.x * fabsf(axis.Dot(axis2X)) + a_obb2.halfSize.y * fabsf(axis.Dot(axis2Y));
	bool hit = fabsf(center1 - center2) < radius1 + radius2;
	return hit;
}

bool C_Hit::MapHitCheck(HitBase* a_pHitBase, Math::Vector2 a_nowStep, Math::Vector2* a_pMove, Math::Vector2* a_pVector)
{
	std::pair<int, int> startChip;
	std::pair<int, int> endChip;
	int start_w, end_w, start_h, end_h;
	bool isHit = false;
	Math::Vector2 basePos = a_pHitBase->GetPos();
	Math::Vector2 stepPos = basePos + a_nowStep;
	Math::Vector2 CorrectionPos = { float(a_pHitBase->GetRect().left + CHIP_RADIUS), float(a_pHitBase->GetRect().top - CHIP_RADIUS) };
	startChip = m_pMap->GetIndex(a_pHitBase->GetPos() + *a_pMove + CorrectionPos);

	CorrectionPos = { float(a_pHitBase->GetRect().right - CHIP_RADIUS),float(a_pHitBase->GetRect().bottom + CHIP_RADIUS) };
	endChip = m_pMap->GetIndex(a_pHitBase->GetPos() + *a_pMove + CorrectionPos);

	start_w = Clamp(startChip.first - 1, m_pMap->GetIdxMaxMin().first, 0);
	end_w = Clamp(endChip.first + 2, m_pMap->GetIdxMaxMin().first, 0);
	start_h = Clamp(startChip.second - 1, m_pMap->GetIdxMaxMin().second, 0);
	end_h = Clamp(endChip.second + 2, m_pMap->GetIdxMaxMin().second, 0);

	//a_pHitBase->ResetHitRect();
	//引数のキャラベースから現在と未来の矩形を取得
	RECT now_Rect = a_pHitBase->GetFutureRect(a_nowStep);
	RECT fut_Rect = a_pHitBase->GetFutureRect(*a_pMove);
	for (int h = start_h;h <= end_h;h++)
		//for(int h = 0;h <= m_pMap->GetIdxMaxMin().second;h++)
	{
		for (int w = start_w;w <= end_w;w++)
			//for(int w = 0; w <= m_pMap->GetIdxMaxMin().first;w++)
		{
			//当たり判定がない場合はスキップ
			if (!m_pMap->GetCollisionFlg(h, w))continue;
			//マップチップの矩形を生成
			RECT chip_Rect = CreateRectPos(CHIP_RADIUS, CHIP_RADIUS, m_pMap->GetPosition(h, w));

			if (now_Rect.top > chip_Rect.bottom &&
				now_Rect.bottom < chip_Rect.top) 
			{
				//右の判定
				if (fut_Rect.right >= chip_Rect.right &&
					fut_Rect.left <= chip_Rect.right &&
					!a_pHitBase->GetHitRect().left) 
				{
					a_pHitBase->SetHitRectLeft(true);
					if(fut_Rect.right > chip_Rect.right &&
						fut_Rect.left < chip_Rect.right)
					{
						a_pHitBase->SetMapHitLeft(chip_Rect.right);
						(*a_pMove) = a_pHitBase->GetPos() - basePos;
						(*a_pVector).x = 0;
						isHit = true;
					}
				}
				//左の判定
				else if (fut_Rect.right >= chip_Rect.left &&
					fut_Rect.left <= chip_Rect.left &&
					!a_pHitBase->GetHitRect().right) 
				{
					a_pHitBase->SetHitRectRight(true);
					if(fut_Rect.right > chip_Rect.left &&
						fut_Rect.left < chip_Rect.left)
					{
						a_pHitBase->SetMapHitRight(chip_Rect.left);
						(*a_pMove) = a_pHitBase->GetPos() - basePos;
						(*a_pVector).x = 0;
						isHit = true;
					}
				}
			}
			else if (now_Rect.right > chip_Rect.left &&
				now_Rect.left < chip_Rect.right) {
				//上の判定
				if (fut_Rect.top >= chip_Rect.top &&
					fut_Rect.bottom <= chip_Rect.top &&
					!a_pHitBase->GetHitRect().bottom) 
				{
					a_pHitBase->SetHitRectBottom(true);
					if (fut_Rect.top > chip_Rect.top &&
						fut_Rect.bottom < chip_Rect.top) 
					{
						a_pHitBase->SetMapHitBottom(chip_Rect.top);
						(*a_pMove) = a_pHitBase->GetPos() - basePos;
						(*a_pVector).y = 0;
						isHit = true;
					}
				}
				//下の判定
				if (fut_Rect.top >= chip_Rect.bottom &&
					fut_Rect.bottom <= chip_Rect.bottom &&
					!a_pHitBase->GetHitRect().top) 
				{
					a_pHitBase->SetHitRectTop(true);
					if (fut_Rect.top > chip_Rect.bottom &&
						fut_Rect.bottom < chip_Rect.bottom) 
					{
						a_pHitBase->SetMapHitTop(chip_Rect.bottom);
						(*a_pMove) = a_pHitBase->GetPos() - basePos;
						(*a_pVector).y = 0;
						isHit = true;
					}
				}
			}
		}
	}
	return isHit;
}

RECT C_Hit::CreateRectPos(float a_halfWidth, float a_halfHeight, Math::Vector2 a_pos)
{
	RECT rect;
	rect.left = a_pos.x - a_halfWidth;
	rect.top = a_pos.y + a_halfHeight;
	rect.right = a_pos.x + a_halfWidth;
	rect.bottom = a_pos.y - a_halfHeight;
	return rect;
}

bool C_Hit::RectInPos(RECT a_rect, Math::Vector2 a_pos)
{
	if (a_rect.left < a_pos.x && a_pos.x < a_rect.right &&
		a_rect.bottom < a_pos.y && a_pos.y < a_rect.top)return true;
	return false;
}

bool C_Hit::CheckHitBox(HitBase* a_pHitBase, HitBase* a_pTarget)
{
	//すでに当たっていた場合はスキップ
	bool alreadyHit = a_pHitBase->GetAlreadyHit(a_pTarget);
	if (a_pTarget == nullptr || alreadyHit)return false;
	//当たり判定範囲外ならスキップ（軽くするため）
	bool checkRange = CircleHit(a_pTarget->GetPos(), a_pTarget->GetHitRange(), a_pHitBase->GetPos(), a_pHitBase->GetHitRange());
	if (!checkRange)return false;
	bool isHit = false;
	for (int i = 0;i < a_pTarget->GetCircleObjectsCount();i++)
	{
		S_CircleObjects hitobj = a_pTarget->GetCircleObjects(i);
		for (int c = 0;c < a_pHitBase->GetCircleObjectsCount();c++) {
			S_CircleObjects cHitobj = a_pHitBase->GetCircleObjects(c);
			isHit = CircleHit(hitobj.gap, hitobj.radius, cHitobj.gap, cHitobj.radius);
			if (isHit)return true;
		}
		for (int r = 0;r < a_pHitBase->GetRectObjectsCount();r++)
		{
			S_RectObjects rHitobj = a_pHitBase->GetRectObjects(r);
			isHit = RectCircleHit(rHitobj.gap, rHitobj.rect, hitobj.gap, hitobj.radius);
			if (isHit)return true;
		}
		// 攻撃側が回転矩形で、相手側が円の場合も判定する。
		for (std::size_t o = 0; o < a_pHitBase->GetObbObjectsCount(); ++o)
		{
			if (ObbCircleHit(a_pHitBase->GetObbObjects(o), hitobj.gap, hitobj.radius))
				return true;
		}
	}
	//for (int i = 0;i < a_pTarget->GetRectObjectsCount();i++)
	//{
	//	S_RectObjects hitobj = a_pTarget->GetRectObjects(i);
	//	for (int c = 0;c < a_pHitBase->GetCircleObjectsCount();c++)
	//	{
	//		S_CircleObjects cHitobj = a_pHitBase->GetCircleObjects(c);
	//		isHit = RectCircleHit(hitobj.gap, hitobj.rect, cHitobj.gap, cHitobj.radius);
	//		if (isHit)return true;
	//	}
	//	for (int r = 0;r < a_pHitBase->GetRectObjectsCount();r++)
	//	{
	//		S_RectObjects rHitobj = a_pHitBase->GetRectObjects(r);
	//		isHit = RectHit(rHitobj.gap, rHitobj.rect, hitobj.gap, hitobj.rect);
	//		if (isHit)return true;
	//	}
	//}
	for(int i = 0; i < a_pTarget->GetObbObjectsCount(); i++)
	{
		S_ObbObjects hitobj = a_pTarget->GetObbObjects(i);
		for (int c = 0;c < a_pHitBase->GetCircleObjectsCount();c++)
		{
			S_CircleObjects cHitobj = a_pHitBase->GetCircleObjects(c);
			isHit = ObbCircleHit(hitobj, cHitobj.gap, cHitobj.radius);
			if (isHit)return true;
		}
		for (int o = 0;o < a_pHitBase->GetObbObjectsCount();o++)
		{
			S_ObbObjects oHitobj = a_pHitBase->GetObbObjects(o);
			isHit = ObbHit(hitobj, oHitobj);
 			if (isHit)return true;
		}
	}
	return false;
}

// 世界座標で矩形同士の水平距離・上下の重なり・指定方向を調べる。
// horizontalReach の境界は含み、上下の辺が触れるだけの場合は命中しない。
bool C_Hit::CheckAttackHit(const HitBase& attacker, const HitBase& target,
    float horizontalReach, int facingDirection) const
{
    if (!std::isfinite(horizontalReach) || horizontalReach < 0.0f) return false;
    const float horizontalGap = std::max(target.GetHitLeft() - attacker.GetHitRight(),
        attacker.GetHitLeft() - target.GetHitRight());
    if (!(horizontalGap <= horizontalReach) || !(attacker.GetHitTop() > target.GetHitBottom()
        && attacker.GetHitBottom() < target.GetHitTop())) return false;
    const float deltaX = target.GetPos().x - attacker.GetPos().x;
    return !(facingDirection > 0 && deltaX < 0.0f)
        && !(facingDirection < 0 && deltaX > 0.0f);
}

bool C_Hit::SearchNearestHitBase(Math::Vector2 a_pos, float a_range, HitBase** a_ppResult)
{
	if (a_ppResult == nullptr) return false;
	HitBase* nearest = nullptr;
	bool ret = false;
	for (int i = 0; i < m_pBoss->GetBossCount(); i++)
	{
		C_BossBase* boss = m_pBoss->GetBoss(i);
		if (boss == nullptr || !boss->GetAlive() || boss->GetHp() <= 0) continue;
		if (GetDist(a_pos, boss->GetPos()) > a_range) continue;
		if (nearest == nullptr || GetDist(a_pos, boss->GetPos()) < GetDist(a_pos, nearest->GetPos()))nearest = boss;
		ret = true;
	}
	for (int i = 0; i < m_pEnemyManager->GetCount(); i++)
	{
		EnemyBase* enemy = m_pEnemyManager->GetEnemy(i);
		if (!enemy->GetAlive()) continue;
		if (GetDist(a_pos, enemy->GetPos()) > a_range) continue;
		if (nearest == nullptr || GetDist(a_pos, enemy->GetPos()) < GetDist(a_pos, nearest->GetPos()))nearest = enemy;
		ret = true;
	}
	*a_ppResult = nearest;
	return ret;
}

bool C_Hit::CheckHitBaseExist(HitBase* a_pHitBase)
{
	if (a_pHitBase == nullptr) return false;
	for(int i = 0; i < m_pEnemyManager->GetCount(); i++)
	{
		EnemyBase* enemy = m_pEnemyManager->GetEnemy(i);
		if (enemy == a_pHitBase) return true;
	}
	for(int i = 0; i < m_pBoss->GetBossCount(); i++)
	{
		C_BossBase* boss = m_pBoss->GetBoss(i);
		if (boss == a_pHitBase && (boss->GetHp() > 0 || boss->GetAlive())) return true;
	}
	if (m_pPlayer == a_pHitBase) return true;

	a_pHitBase = nullptr;
	return false;
}

