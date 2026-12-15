#pragma once
#include <string>
#include <cstdint>

class GameProgress
{
public:
    struct Data
    {
        std::uint16_t constellations = 0;
        int lastStage = 0;
        bool hasRun = false;
        float bgmVolume = 0.35f;
        float seVolume = 1.0f;
    };
    static GameProgress& GetInstance() { static GameProgress instance; return instance; }
    void Init(const std::string& path = "Save/Progress.dat");
    bool Load();
    bool Save();
    bool RecordBossDefeat(int bossId);
    bool ResetConstellations();
    bool RememberStage(int stage);
    void SetVolumes(float bgm, float se);
    bool CanContinue() const { return m_hasSave && m_data.hasRun; }
    bool IsUnlocked(int zodiac) const;
    const Data& GetData() const { return m_data; }
private:
    Data m_data;
    std::string m_path = "Save/Progress.dat";
    bool m_hasSave = false;
};
