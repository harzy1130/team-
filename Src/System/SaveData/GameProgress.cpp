#include "Constants/Constants.h"
#include "Pch.h"
#include "GameProgress.h"
#include <fstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <locale>

void GameProgress::Init(const std::string& path)
{
    m_path = path;
    m_data = Data{};
    m_hasSave = false;
    Load();
}

bool GameProgress::Load()
{
    std::ifstream input(m_path, std::ios::binary);
    input.imbue(std::locale::classic());
    std::string magic, key, trailing;
    int version = 0, mask = 0, hasRun = 0;
    Data next;
    if (!(input >> magic >> version) || magic != "ZODIAC_SAVE" || version != 1
        || !(input >> key >> mask) || key != "constellations"
        || !(input >> key >> next.lastStage) || key != "stage"
        || !(input >> key >> hasRun) || key != "hasRun"
        || !(input >> key >> next.bgmVolume) || key != "bgm"
        || !(input >> key >> next.seVolume) || key != "se"
        || (input >> trailing) || mask < 0 || mask > 4095 || hasRun < 0 || hasRun > 1
        || (next.lastStage != 0 && next.lastStage != 1 && next.lastStage != 2
            && next.lastStage != 10 && next.lastStage != StageNum::Tutorial && next.lastStage != 11)
        || !std::isfinite(next.bgmVolume) || !std::isfinite(next.seVolume)
        || next.bgmVolume < 0 || next.bgmVolume > 1 || next.seVolume < 0 || next.seVolume > 1)
        return false;
    next.constellations = static_cast<std::uint16_t>(mask);
    next.hasRun = hasRun != 0;
    // 旧セーブのチュートリアル番号を移行する。
    if (next.lastStage == 11) next.lastStage = StageNum::Tutorial;
    m_data = next;
    m_hasSave = true;
    return true;
}

bool GameProgress::Save()
{
    const auto separator=m_path.find_last_of("/\\");
    if(separator!=std::string::npos)
    {
        const auto parent=m_path.substr(0,separator);
        if(!parent.empty() && !CreateDirectoryA(parent.c_str(),nullptr) && GetLastError()!=ERROR_ALREADY_EXISTS) return false;
    }
    const auto temporary = m_path + ".tmp";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.imbue(std::locale::classic());
        output << "ZODIAC_SAVE 1\nconstellations " << m_data.constellations
            << "\nstage " << m_data.lastStage << "\nhasRun " << (m_data.hasRun ? 1 : 0)
            << "\nbgm " << std::setprecision(8) << m_data.bgmVolume << "\nse " << m_data.seVolume << '\n';
        output.flush();
        if (!output) return false;
    }
    // 一時ファイルが完成してから置換し、書き込み途中のデータをロードしない。
    if (!MoveFileExA(temporary.c_str(), m_path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return false;
    m_hasSave = true;
    return true;
}

bool GameProgress::RecordBossDefeat(int bossId)
{
    // 星座番号は牡羊座=0～魚座=11。敵の種類番号とは分ける。
    const int zodiac = bossId == 1 ? 9 : bossId == 2 ? 11 : bossId == 3 ? 7 : -1;
    if (zodiac < 0 || IsUnlocked(zodiac)) return false;
    m_data.constellations |= static_cast<std::uint16_t>(1u << zodiac);
    Save();
    return true;
}

bool GameProgress::ResetConstellations()
{
    if (m_data.constellations == 0) return true;
    const auto previous = m_data.constellations;
    m_data.constellations = 0;
    if (Save()) return true;

    // 保存に失敗した場合は、表示とセーブデータを一致させる。
    m_data.constellations = previous;
    return false;
}

bool GameProgress::RememberStage(int stage)
{
    if (stage != 0 && stage != 1 && stage != 2 && stage != 10 && stage != StageNum::Tutorial) return false;
    if (m_data.hasRun && m_data.lastStage == stage) return false;
    m_data.lastStage = stage;
    m_data.hasRun = true;
    Save();
    return true;
}

void GameProgress::SetVolumes(float bgm, float se)
{
    if (std::isfinite(bgm)) m_data.bgmVolume = std::max(0.0f, std::min(bgm, 1.0f));
    if (std::isfinite(se)) m_data.seVolume = std::max(0.0f, std::min(se, 1.0f));
}

bool GameProgress::IsUnlocked(int zodiac) const
{
    return zodiac >= 0 && zodiac < 12 && (m_data.constellations & (1u << zodiac)) != 0;
}
