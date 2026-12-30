#include"Map.h"
#include"StringUtility.h"
#include"IntParseResult.h"
#include"Application/TextureLoader.h"

void C_Map::Init(C_Camera* a_pCamera)
{
	m_pCamera = a_pCamera;
	m_stageNum = StageNum::stageSelect;


	std::string texPath = "Texture/grass.png";

	if (!TEXTURE_LOADER.LoadTexture(m_pDecoTex, "", texPath))
	{
		assert(false && "Grass Texture load failed");
	}
	Load();
	Create();
}

void C_Map::Update()
{
	const auto cameraPos = m_pCamera->GetPos();
	const float zoom = m_pCamera->GetZoomSize();
	const float halfSize = CHIP_SIZE * 0.5f;

	for (int h = 0; h < GetHeight(); h++)
	{
		for (int w = 0; w < GetWidth(); w++)
		{
			const auto pos = m_posList[h][w];

			// 拡大後の各辺をピクセル境界にそろえる。
			const float left =
				std::round((pos.x - halfSize - cameraPos.x) * zoom);
			const float right =
				std::round((pos.x + halfSize - cameraPos.x) * zoom);
			const float top =
				std::round((pos.y + halfSize - cameraPos.y) * zoom);
			const float bottom =
				std::round((pos.y - halfSize - cameraPos.y) * zoom);

			// そろえた境界から描画位置とサイズを求める。
			m_drawList[h][w] = Math::Vector2(
				(left + right) * 0.5f,
				(top + bottom) * 0.5f
			);

			m_matList[h][w] =
				Math::Matrix::CreateScale(
					(right - left) / CHIP_SIZE,
					(top - bottom) / CHIP_SIZE,
					1.0f
				) *
				Math::Matrix::CreateTranslation(
					m_drawList[h][w].x,
					m_drawList[h][w].y,
					0.0f
				);
		}
	}

	// デコレーションの描画位置と行列を更新する。
	for (auto& deco : m_decorations)
	{
		Math::Vector2 centerPos;
		const float flipX = deco.flip ? -1.0f : 1.0f;
		centerPos = { deco.pos.x, deco.pos.y - DECO_INFO[deco.type].sink + DECO_INFO[deco.type].rect.height * deco.scale / 2.0f };
		deco.draw = (centerPos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();

		deco.mat = Math::Matrix::CreateScale((deco.scale * flipX) * m_pCamera->GetZoomSize(), deco.scale * m_pCamera->GetZoomSize(), 1.0f) *
			Math::Matrix::CreateTranslation(deco.draw.x, deco.draw.y, 0.0f);
	}
}

void C_Map::Draw()
{
	for (const auto& deco : m_decorations)
	{
		SHADER.m_spriteShader.SetMatrix(deco.mat);
		SHADER.m_spriteShader.DrawTex(m_pDecoTex, DECO_INFO[deco.type].rect, 1.0f);
	}

	for (int h = 0; h < GetHeight(); h++)
	{
		for (int w = 0; w < GetWidth(); w++)
		{
			if (m_drawList[h][w].x > RIGHT_EDGE + CHIP_RADIUS * m_pCamera->GetZoomSize() ||
				m_drawList[h][w].x < LEFT_EDGE - CHIP_RADIUS * m_pCamera->GetZoomSize())continue;
			if (m_drawList[h][w].y > TOP_EDGE + CHIP_RADIUS * m_pCamera->GetZoomSize() ||
				m_drawList[h][w].y < BOTTOM_EDGE - CHIP_RADIUS * m_pCamera->GetZoomSize())continue;

			SHADER.m_spriteShader.SetMatrix(m_matList[h][w]);//画像の行列をセット
			switch (m_dataList[h][w])
			{
			case MapChip::dirt:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::topWall:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 2, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::stone:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 3, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::topLeft:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 4, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::topRight:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 5, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::bottomLeft:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 6, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::bottomRight:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 7, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::leftWall:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 8, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::rightWall:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 9, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::topLeftCorner:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 10, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::topRightCorner:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 11, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::bottomLeftCorner:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 12, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::bottomRightCorner:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 13, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::bottomWall:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(CHIP_SIZE * 14, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			case MapChip::transWall:
				//松井信の透明
				break;
			case MapChip::gate1:
			case MapChip::gate2:
			case MapChip::gateTutorial:
			case MapChip::exitGate:
				// 敵の出現マーカーは描画しない。
			case MapChip::enemySpawnPoint1:
			case MapChip::enemySpawnPoint2:
			case MapChip::enemySpawnPoint3:
			case MapChip::enemySpawnPoint4:

			case MapChip::boss1SpawnPoint:
			case MapChip::boss2SpawnPoint:
			case MapChip::boss3SpawnPoint:
			case MapChip::boss4SpawnPoint:
			case MapChip::boss5SpawnPoint:
			case MapChip::boss6SpawnPoint:
			case MapChip::boss7SpawnPoint:
			case MapChip::boss8SpawnPoint:
			case MapChip::boss9SpawnPoint:
			case MapChip::boss10SpawnPoint:
			case MapChip::boss11SpawnPoint:
			case MapChip::boss12SpawnPoint:
				break;
			case MapChip::boss1TriggerPoint:
			case MapChip::boss2TriggerPoint:
			case MapChip::boss3TriggerPoint:
			case MapChip::boss4TriggerPoint:
			case MapChip::boss5TriggerPoint:
			case MapChip::boss6TriggerPoint:
			case MapChip::boss7TriggerPoint:
			case MapChip::boss8TriggerPoint:
			case MapChip::boss9TriggerPoint:
			case MapChip::boss10TriggerPoint:
			case MapChip::boss11TriggerPoint:
			case MapChip::boss12TriggerPoint:
				SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(0, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
				break;
			default:
				break;
			}
		}
	}
}

void C_Map::Load()
{

	std::ifstream ifs("Src/Map/MapData/Stage" + std::to_string(m_stageNum) + ".csv");
	if (!ifs.is_open())return;

	m_dataList.clear();
	m_collusionFlgList.clear();

	std::string lineString;

	while (std::getline(ifs, lineString))
	{
		// Excel の CSV UTF-8 に付く BOM を読み飛ばす。
		if (m_dataList.empty() && lineString.compare(0, 3, "\xEF\xBB\xBF") == 0)
			lineString.erase(0, 3);
		std::istringstream iss(lineString);
		std::string tempString;
		std::vector<int> tempList;
		std::vector<bool> tempCollFlgList;

		while (std::getline(iss, tempString, ','))
		{
			if (tempString == "")tempString = '0';
			int tempData = std::stoi(tempString);
			tempList.push_back(tempData);

			bool tempCollFlg;
			if (tempData != MapChip::none &&
				tempData != MapChip::topRightCorner &&
				tempData != MapChip::topLeftCorner &&
				tempData != MapChip::bottomLeftCorner &&
				tempData != MapChip::bottomRightCorner &&
				tempData != MapChip::gate1 &&
				tempData != MapChip::gate2 &&
				tempData != MapChip::gate3 &&
				tempData != MapChip::gate4 &&
				tempData != MapChip::gateTutorial &&
				tempData != MapChip::enemySpawnPoint1 &&
				tempData != MapChip::enemySpawnPoint2 &&
				tempData != MapChip::enemySpawnPoint3 &&
				tempData != MapChip::enemySpawnPoint4 &&
				tempData != MapChip::enemySpawnPoint1 &&
				tempData != MapChip::enemySpawnPoint2 &&
				tempData != MapChip::enemySpawnPoint3 &&
				tempData != MapChip::enemySpawnPoint4 &&
				tempData != MapChip::boss1TriggerPoint &&
				tempData != MapChip::boss2TriggerPoint &&
				tempData != MapChip::boss3TriggerPoint &&
				tempData != MapChip::boss4TriggerPoint &&
				tempData != MapChip::boss5TriggerPoint &&
				tempData != MapChip::boss6TriggerPoint &&
				tempData != MapChip::boss7TriggerPoint &&
				tempData != MapChip::boss8TriggerPoint &&
				tempData != MapChip::boss9TriggerPoint &&
				tempData != MapChip::boss10TriggerPoint &&
				tempData != MapChip::boss11TriggerPoint &&
				tempData != MapChip::boss12TriggerPoint &&
				tempData != MapChip::boss1SpawnPoint &&
				tempData != MapChip::boss2SpawnPoint &&
				tempData != MapChip::boss3SpawnPoint &&
				tempData != MapChip::boss4SpawnPoint &&
				tempData != MapChip::boss5SpawnPoint &&
				tempData != MapChip::boss6SpawnPoint &&
				tempData != MapChip::boss7SpawnPoint &&
				tempData != MapChip::boss8SpawnPoint &&
				tempData != MapChip::boss9SpawnPoint &&
				tempData != MapChip::boss10SpawnPoint &&
				tempData != MapChip::boss11SpawnPoint &&
				tempData != MapChip::boss12SpawnPoint &&
				tempData != MapChip::exitGate)tempCollFlg = true;
			else tempCollFlg = false;
			tempCollFlgList.push_back(tempCollFlg);
		}
		tempList.push_back(0);
		tempCollFlgList.push_back(false);
		m_dataList.push_back(tempList);
		m_collusionFlgList.push_back(tempCollFlgList);
	}

	// 行ごとの列数を、マップ内で最も長い行に揃える。
	size_t maxWidth = 0;
	for (const auto& row : m_dataList)
	{
		if (row.size() > maxWidth) maxWidth = row.size();
	}
	for (size_t row = 0; row < m_dataList.size(); ++row)
	{
		m_dataList[row].resize(maxWidth, 0);
		m_collusionFlgList[row].resize(maxWidth, false);
	}
	ifs.close();
}
void C_Map::Create()
{
	++m_revision;
	m_posList.clear();
	m_matList.clear();
	m_drawList.clear();
	m_decorations.clear();
	triggerPoint.clear();
	spawnPoint.clear();

	// デコレーションの生成に必要な総ウェイトを計算する。
	int totalWeight = 0;
	for (size_t i = 0;i < std::size(DECO_INFO);i++)
	{
		totalWeight += DECO_INFO[i].weight;
	}

	for (int h = 0; h < GetHeight(); h++)
	{
		std::vector<Math::Vector2> tempPosList;
		std::vector<Math::Matrix> tempMatList;
		for (int w = 0; w < GetWidth(); w++)
		{
			Math::Vector2 tempPos;
			tempPos.x = LEFT_EDGE + (CHIP_SIZE * w);
			tempPos.y = TOP_EDGE - (CHIP_SIZE * h);

			tempPosList.push_back(tempPos);
			tempMatList.push_back(Math::Matrix::Identity);


			if (static_cast<MapChip>(GetData(h, w)) >= MapChip::boss1TriggerPoint && static_cast<MapChip>(GetData(h, w)) <= MapChip::boss12TriggerPoint)
			{
				S_BossPos tempPos = { static_cast<MapChip>(GetData(h, w)), h, w };
				triggerPoint.push_back(tempPos);
			}
			if (static_cast<MapChip>(GetData(h, w)) >= MapChip::boss1SpawnPoint && static_cast<MapChip>(GetData(h, w)) <= MapChip::boss12SpawnPoint)
			{
				S_BossPos tempPos = { static_cast<MapChip>(GetData(h, w)), h, w };
				spawnPoint.push_back(tempPos);
			}

			// デコレーションの生成
			const bool inRange = (h - 2 >= 0 && w > 0 && w + 1 < GetWidth());
			const int chip = GetData(h, w);
			const bool isGround = chip == MapChip::topWall
				|| chip == MapChip::topLeft
				|| chip == MapChip::topRight;
			if (inRange && !GetCollisionFlg(h - 1, w) && !GetCollisionFlg(h - 2, w) && isGround && GetData(h - 1, w) == (static_cast<int>(MapChip::none)))
			{
				if (rand() % 100 < DECO_SPAWN_RATE)
				{
					int type = SelectDecoType(totalWeight);
					S_Decoration tempDeco;
					tempDeco.type = type;
					tempDeco.pos = { tempPos.x,tempPos.y + CHIP_RADIUS };
					tempDeco.draw = tempDeco.pos;
					tempDeco.scale = 0.8f + static_cast<float>(rand() % 40) / 100.0f;
					const float Overhang = DECO_INFO[tempDeco.type].rect.width * tempDeco.scale / 2.0f - CHIP_RADIUS;
					if (!GetCollisionFlg(h, w - 1))tempDeco.pos.x += Overhang;
					if (!GetCollisionFlg(h, w + 1))tempDeco.pos.x -= Overhang;
					tempDeco.flip = rand() % 2 == 0;
					tempDeco.mat = Math::Matrix::Identity;
					m_decorations.push_back(tempDeco);
				}
			}
		}
		m_posList.push_back(tempPosList);
		m_drawList.push_back(tempPosList);
		m_matList.push_back(tempMatList);
	}
}

bool C_Map::GetCollisionFlg(int h, int w)
{
	if (h >= GetHeight() || w >= GetWidth())return true;
	return m_collusionFlgList[h][w];
}

Math::Vector2 C_Map::GetPosition(int h, int w)
{
	if (h >= GetHeight() || w >= GetWidth())return Math::Vector2{ 0,0 };
	return { m_posList[h][w].x ,m_posList[h][w].y };
}

std::pair<int, int> C_Map::GetIndex(Math::Vector2 a_pos)
{
	std::pair<int, int> index;
	index.first = std::floor((a_pos.x - LEFT_EDGE + CHIP_RADIUS) / CHIP_SIZE);
	index.second = std::floor((TOP_EDGE - a_pos.y + CHIP_RADIUS) / CHIP_SIZE);

	return index;
}

std::pair<int, int> C_Map::GetIndex(float x, float y)
{
	std::pair<int, int> index;
	index.first = std::floor((x - LEFT_EDGE + CHIP_RADIUS) / CHIP_SIZE);
	index.second = std::floor((TOP_EDGE - y + CHIP_RADIUS) / CHIP_SIZE);

	return index;
}

int C_Map::SelectDecoType(int a_totalWeight)
{
	// デコレーションの種類をランダムに選ぶ。
	int r = rand() % a_totalWeight;

	for (size_t i = 0;i < std::size(DECO_INFO);i++)
	{
		if (r < DECO_INFO[i].weight)
		{
			return i;
		}
		else r -= DECO_INFO[i].weight;
	}
}
