#ifndef GAME_GAME_H_
#define GAME_GAME_H_

#include <vector>
#include <random>
#include <string>
#include <cstddef>
#include <memory>

#include "levels/level_provider.h"
#include "levels/level_cycle.h"
#include "levels/level_data.h"
#include "levels/level_initializer.h"
#include "game/game_field.h"
#include "robots/enemy_robot.h"
#include "robots/player_robot.h"
#include "robots/healer_robot.h"
#include "game/game_state.h"
#include "abilities/ability_type.h"
#include "game/game_view.h"
#include "game/command.h"
#include "game/visual_event.h"
#include "game/game_mode.h"
#include "save/save_data.h"

class GameWindow;
class ILogger;

class Game {
  public:
    explicit Game(LevelProvider& level_provider, GameMode game_mode, ILogger& logger);
    GameView GetView() const;
    void ProcessCommand(const Command& command);
    void Update(bool movement_animation_active);
    bool IsQuitRequested() const;
    std::vector<VisualEvent> TakeVisualEvents();
    SaveData CreateSaveData() const;
    bool CanSave() const;
    bool RestoreSaveData(const SaveData& data);
    bool CanLoad() const;

    static constexpr int kEnergyPerCell = 5;
    static constexpr int kCellSize = 40;
    static constexpr int kExperienceForEnemy = 50;
    static constexpr int kInitialFieldWidth = 20;
    static constexpr int kInitialFieldHeight = 20;
    static constexpr int kFirstDisplayModeOption = 1;
    static constexpr int kLastDisplayModeOption = 4;
    static constexpr std::size_t kFirstLevelNumber = 1;

  private:
    GameField field_;
    LevelProvider& level_provider_;
    ILogger& logger_;
    LevelInitializer level_initializer_;
    PlayerRobot player_robot_;
    std::vector<EnemyRobot> enemy_robots_;
    std::vector<HealerRobot> healer_robots_;
    bool is_initialized_;
    std::mt19937 rng_;
    bool waiting_for_target_;
    AbilityType pending_ability_;
    std::string ability_message_;
    std::string game_message_;
    int defeated_enemies_count_;
    bool player_move_pending_;
    GameState game_state_;
    bool quit_requested_;
    std::vector<VisualEvent> visual_events_;
    GameMode game_mode_;
    std::size_t current_level_number_;
    
    bool InitializeRobots(const LevelData& level);
    bool InitializeNextLevel();
    void ProcessTurn();
    void MoveComputerRobots();
    void MakeComputerRobotTurn(Robot& robot);
    void MoveRobotRandomly(Robot& robot);
    void CheckGameState();
    bool AreAllEnemiesDefeated() const;
    bool UseImmediateAbility(AbilityType type);
    void StartTargetAbility(AbilityType type);
    void HandleTargetClick(int mouse_x, int mouse_y);
    void ShowMissingAbilityError();
    bool ChooseInitialAbility(AbilityType ability);
    void UpdatePlayerExperience();
    bool ChooseRankAbility(AbilityType ability);
    void ChooseDisplayMode(int option);
    void HandleCommand(const Command& command);
    void PreparePlayerForNextLevel();
    bool StartNextLevel();
    SavedRobot CreateSavedRobot(const Robot& robot, RobotType type) const;
    bool BuildLevelDataFromSave(const SaveData& data, LevelData& level) const;
    void RestoreRobotState(const SavedRobot& saved_robot, Robot& robot) const;
};

#endif