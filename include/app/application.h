#ifndef GAME_APPLICATION_H_
#define GAME_APPLICATION_H_

#include <memory>

#include "levels/level_provider.h"
#include "game/game.h"
#include "graphics/game_window.h"
#include "input/sfml_input.h"
#include "graphics/renderer.h"
#include "app/application_state.h"
#include "game/game_mode.h"
#include "save/save_manager.h"
#include "game/game_loop.h"
#include "logging/log_config.h"
#include "logging/logger.h"


class Application {
  public:
    explicit Application(std::vector<std::string> fixed_level_files);
    
    void Run();

    using LoggerType = Logger<LogOutputMode::kSeparateFiles>;

  private:
    static constexpr int kWindowWidth = 800;
    static constexpr int kWindowHeight = 900;
    static constexpr const char* kWindowTitle = "My sweet game^^";
    static constexpr const char* kSaveFileName = "save.txt";

    GameWindow window_;
    SfmlInput input_;
    Renderer renderer_;
    std::vector<std::string> fixed_level_files_;
    LoggerType logger_;
    std::unique_ptr<IGameLoop> game_;
    ApplicationState application_state_;
    SaveManager save_manager_;

    void ApplyVisualEvents();
    void HandleMenuCommand(const Command& command);
    void StartNewGame(GameMode mode);
    void LoadGame();
    static LogMask LoadLogMask();
};

#endif