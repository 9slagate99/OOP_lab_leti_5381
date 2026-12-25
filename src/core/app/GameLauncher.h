#ifndef GAME_LAUNCHER_H_
#define GAME_LAUNCHER_H_

#include <string>
#include "core/game/settings/GameSettings.h"
#include "core/game/strategies/FixedLevelStrategy.h"
#include "core/input/InputSystem.h"
#include "core/save/SaveData.h"
#include "core/save/SaveSystem.h"
#include "renderer/Renderer.h"

class GameLauncher {
public:
    GameLauncher(InputSystem& input_system, Renderer& renderer,
                 const SaveSystem& save_system);
    void LaunchRandomGame(const GameSettings& settings);
    void LaunchEndlessGame(const GameSettings& settings);
    void LaunchFixedGame(const GameSettings& settings);
    void LaunchFromSave(const std::string& filename);
    bool ShouldQuit() const;

private:
    static const int kRandomLevelCount = 5;
    static const int kFieldWidth = 10;
    static const int kFieldHeight = 10;

    template<typename Strategy>
    std::string RunGame(Strategy strategy, const GameSettings& settings, int field_width,
                        int field_height, const SaveData* save_data);
    std::string RunSavedGame(const std::string& filename);
    void FollowLoadRequests(std::string next_filename);
    FixedLevelStrategy CreateFixedStrategy() const;

    InputSystem& input_system_;
    Renderer& renderer_;
    const SaveSystem& save_system_;
    bool quit_requested_;
};

#endif