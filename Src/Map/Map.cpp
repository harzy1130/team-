#include"Map.h"
#include"StringUtility.h"
#include"IntParseResult.h"
#include"Application/TextureLoader.h"

void C_Map::Init(C_Camera* a_pCamera)
{
	m_pCamera = a_pCamera;
	m_stageNum = StageNum::stageSelect;


	std::string chipTexPath = "Texture/MapChip.png";
	std::string grassTexPath = "Texture/grass.png";

	if (!TEXTURE_LOADER.LoadTexture(m_pTex, "", chipTexPath))
	{
		assert(false && "Chip Texture load failed");
	}
	if (!TEXTURE_LOADER.LoadTexture(m_pDecoTex, "", grassTexPath))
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

	for (auto& chip : m_chipList)
	{
		const auto pos = chip.pos;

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
		chip.draw = Math::Vector2(
			(left + right) * 0.5f,
			(top + bottom) * 0.5f
		);

		chip.mat =
			Math::Matrix::CreateScale(
				(right - left) / CHIP_SIZE,
				(top - bottom) / CHIP_SIZE,
				1.0f
			) *
			Math::Matrix::CreateTranslation(
				chip.draw.x,
				chip.draw.y,
				0.0f
			);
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


	const float radius = CHIP_RADIUS * m_pCamera->GetZoomSize();
	for (const auto& chip : m_chipList)
	{
		if (chip.draw.x + radius < LEFT_EDGE || chip.draw.x - radius > RIGHT_EDGE ||
			chip.draw.y + radius < BOTTOM_EDGE || chip.draw.y - radius > TOP_EDGE)continue;
		SHADER.m_spriteShader.SetMatrix(chip.mat);
		SHADER.m_spriteShader.DrawTex(m_pTex, Math::Rectangle(chip.data * CHIP_SIZE, 0, CHIP_SIZE, CHIP_SIZE), 1.0f);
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
	m_chipList.clear();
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
		for (int w = 0; w < GetWidth(); w++)
		{
			Math::Vector2 tempPos;
			tempPos.x = LEFT_EDGE + (CHIP_SIZE * w);
			tempPos.y = TOP_EDGE - (CHIP_SIZE * h);

			tempPosList.push_back(tempPos);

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

			// マップチップの描画用データを作成する。
			if (GetData(h, w) >= MapChip::dirt && GetData(h, w) <= MapChip::bottomWall)
			{
				S_ChipData tempChip;
				tempChip.mat = Math::Matrix::Identity;
				tempChip.pos = tempPos;
				tempChip.draw = tempPos;
				tempChip.data = GetData(h, w);
				m_chipList.push_back(tempChip);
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
	}
}

bool C_Map::GetCollisionFlg(int h, int w)
{
	if (h < 0 || w < 0 || h >= GetHeight() || w >= GetWidth())return true;
	return m_collusionFlgList[h][w];
}

Math::Vector2 C_Map::GetPosition(int h, int w)
{
	if (h < 0 || w < 0 || h >= GetHeight() || w >= GetWidth())return Math::Vector2{ 0,0 };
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
