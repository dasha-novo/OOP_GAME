#include "app/application.h"
#include "levels/level_provider_factory.h"

#include <iostream>
#include <utility>

Application::Application(std::vector<std::string> fixed_level_files)
    : window_(kWindowWidth, kWindowHeight, kWindowTitle),
      input_(window_),
      renderer_(Game::kCellSize),
      fixed_level_files_(std::move(fixed_level_files)),
      logger_(LoadLogMask(), "game"),
      game_(nullptr),
      application_state_(ApplicationState::kMainMenu) {
        logger_.Log(LogLevel::kProgramInfo, "Program started");
      }

void Application::Run() {
    while (window_.IsOpen()) {
        Command command;

        while (input_.PollCommand(command)) {
            if (command.type == CommandType::kQuit) {
                window_.Close();
                break;
            }

            if (application_state_ != ApplicationState::kPlaying) {
                HandleMenuCommand(command);
                continue;
            }

            if (game_ == nullptr) {
                application_state_ = ApplicationState::kMainMenu;
                continue;
            }

            if (command.type == CommandType::kLoadGame) {
                if (game_->CanLoad()) {
                    LoadGame();
                }
                continue;
            }

            if (command.type == CommandType::kSaveGame) {
                if (!game_->CanSave()) {
                    logger_.Log(LogLevel::kGameError, "Save attempted when player cannot act");
                    continue;
                }

                const SaveData data = game_->CreateSaveData();

                if (!save_manager_.Save(kSaveFileName, data)) {
                    std::cerr << "Game saving error.\n";
                    logger_.Log(LogLevel::kProgramError, "Game saving error");
                } else {
                    logger_.Log(LogLevel::kProgramInfo, "Game saved successfully");
                }

                continue;
            }

            if (command.type == CommandType::kOpenMenu) {
                logger_.Log(LogLevel::kProgramInfo, "Returned to main menu");
                game_.reset();
                application_state_ = ApplicationState::kMainMenu;
                continue;
            }

            game_->ProcessCommand(command);
            ApplyVisualEvents();

            if (game_->IsQuitRequested()) {
                window_.Close();
                break;
            }
        }

        if (!window_.IsOpen()) {
            break;
        }

        if (application_state_ == ApplicationState::kPlaying && game_ != nullptr) {
            game_->Update(renderer_.IsPlayerMovementActive());
            ApplyVisualEvents();
        }

        window_.Clear();

        if (application_state_ == ApplicationState::kPlaying && game_ != nullptr) {
            renderer_.Render(game_->GetView(), window_);
        } else {
            renderer_.RenderMenu(window_, application_state_);
        }

        window_.Display();
    }

    logger_.Log(LogLevel::kProgramInfo, "Program finished");
}

void Application::ApplyVisualEvents() {
    if (game_ == nullptr) return;
    const std::vector<VisualEvent> events = game_->TakeVisualEvents();

    for (const VisualEvent& event : events) {
        switch (event.type) {
            case VisualEventType::kPlayerMovement:
                renderer_.ShowPlayerMovement(event.x, event.y, event.delta_x, event.delta_y, event.moved_cells);
                break;

            case VisualEventType::kAreaEffect:
                renderer_.ShowAreaEffect(event.x, event.y, event.radius);
                break;

            case VisualEventType::kLongrangeEffect:
                renderer_.ShowLongrangeEffect(event.x, event.y);
                break;
            case VisualEventType::kSetDisplayMode:
                switch (event.option) {
                    case 1:
                        renderer_.SetDisplayMode(DisplayMode::kStandard);
                        break;

                    case 2:
                        renderer_.SetDisplayMode(DisplayMode::kEnemies);
                        break;

                    case 3:
                        renderer_.SetDisplayMode(DisplayMode::kImpassableCells);
                        break;

                    case 4:
                        renderer_.SetDisplayMode(DisplayMode::kStatusCells);
                        break;

                    default:
                        break;
                }
                break;
        }
    }
}

void Application::HandleMenuCommand(const Command& command) {
    if (application_state_ == ApplicationState::kMainMenu) {
        if (command.type == CommandType::kCancel) {
            window_.Close();
            return;
        }

        if (command.type != CommandType::kSelectOption) {
            return;
        }

        if (command.option == 1) {
            application_state_ = ApplicationState::kModeSelection;
        } else if (command.option == 2) {
            LoadGame();
        } else if (command.option == 3) {
            window_.Close();
        }

        return;
    }

    if (application_state_ == ApplicationState::kModeSelection) {
        if (command.type == CommandType::kCancel) {
            application_state_ = ApplicationState::kMainMenu;
            return;
        }

        if (command.type != CommandType::kSelectOption) {
            return;
        }

        switch (command.option) {
            case 1:
                StartNewGame(GameMode::kFixed);
                break;

            case 2:
                StartNewGame(GameMode::kRandom);
                break;

            case 3:
                StartNewGame(GameMode::kInfinite);
                break;

            default:
                break;
        }
    }
}

void Application::StartNewGame(GameMode mode) {
    logger_.Log(LogLevel::kProgramInfo, "New game requested");

    std::unique_ptr<IGameLoop> new_game = LevelProviderFactory::CreateGameLoop(mode, fixed_level_files_, 
                                          Game::kInitialFieldWidth, Game::kInitialFieldHeight, logger_);

    if (new_game == nullptr) return;

    game_ = std::move(new_game);
    application_state_ = ApplicationState::kPlaying;

    logger_.Log(LogLevel::kProgramInfo, "New game started");
}

void Application::LoadGame() {
    logger_.Log(LogLevel::kProgramInfo, "Load game requested");

    SaveData data;
    if (!save_manager_.Load(kSaveFileName, data)) {
        std::cerr << "Unable to load save file.\n";
        logger_.Log(LogLevel::kProgramError, "Unable to load save file");
        return;
    }

    std::unique_ptr<IGameLoop> loaded_game = LevelProviderFactory::CreateGameLoop(data.mode, fixed_level_files_, 
                                             Game::kInitialFieldWidth, Game::kInitialFieldHeight, logger_);

    if (loaded_game == nullptr) {
        std::cerr << "Unable to create game loop.\n";
        return;
    }

    if (!loaded_game->RestoreSaveData(data)) {
        std::cerr << "Save data cannot be restored.\n";
        return;
    }

    game_ = std::move(loaded_game);
    application_state_ = ApplicationState::kPlaying;
    
    logger_.Log(LogLevel::kProgramInfo, "Game loaded successfully");
}

LogMask Application::LoadLogMask() {
    LogConfigLoader loader;
    LogMask enabled_levels = 0;

    if (!loader.Load("logging.txt", enabled_levels)) {
        return LogLevelMask(LogLevel::kProgramInfo) | LogLevelMask(LogLevel::kProgramError) |
               LogLevelMask(LogLevel::kGameInfo) | LogLevelMask(LogLevel::kGameError);
    }

    return enabled_levels;
}