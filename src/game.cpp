#include <iostream>
#include <utility>

#include "game.h"
#include "logger.h"

Game::Game(std::unique_ptr<LevelProvider> level_provider, GameMode game_mode, ILogger& logger)
    : field_(kInitialFieldWidth, kInitialFieldHeight),
      level_provider_(std::move(level_provider)),
      logger_(logger),
      level_initializer_(),
      player_robot_(100, 25, 100, 100),
      enemy_robots_(),
      healer_robots_(),
      is_initialized_(false),
      rng_(std::random_device{}()),
      waiting_for_target_(false),
      pending_ability_(AbilityType::kNone),
      ability_message_(),
      defeated_enemies_count_(0),
      player_move_pending_(false),
      game_state_(GameState::kChoosingAbility), 
      quit_requested_(false),
      game_mode_(game_mode),
      current_level_number_(kFirstLevelNumber) {}

void Game::MoveRobotRandomly(Robot& robot) {
  int moved_cells = 0;
  std::uniform_int_distribution<> dist(0, 3);
  int random_step = dist(rng_);

  switch (random_step) {
    case 0:
      field_.MoveRobot(robot, -1, 0, moved_cells);
      break;

    case 1:
      field_.MoveRobot(robot, 1, 0, moved_cells);
      break;

    case 2:
      field_.MoveRobot(robot, 0, -1, moved_cells);
      break;

    case 3:
      field_.MoveRobot(robot, 0, 1, moved_cells);
      break;
  }

  if (moved_cells > 0 && robot.IsAlive()) {
        robot.RestoreEnergy(moved_cells * kEnergyPerCell);
    }
}

void Game::MoveComputerRobots() {
    for (EnemyRobot& enemy_robot : enemy_robots_) {
        MakeComputerRobotTurn(enemy_robot);
    }

    for (HealerRobot& healer_robot : healer_robots_) {
        MakeComputerRobotTurn(healer_robot);
    }
}

void Game::MakeComputerRobotTurn(Robot& robot) {
    if (!robot.IsAlive()) return;
    robot.UpdateStatuses();
    if (!robot.IsAlive()) return;
    AbilityType possible_abilities[] = {AbilityType::kHeal, AbilityType::kTeleport,
                                              AbilityType::kAreaAttack, AbilityType::kLongrangeAttack};
    std::vector<AbilityType> available_abilities;

    for (AbilityType type: possible_abilities) {
        if (robot.HasAbility(type)) {
            available_abilities.push_back(type);
        }
    }

    if (available_abilities.empty()) {
        MoveRobotRandomly(robot);
        return;
    }

    std::uniform_int_distribution<int> action_distribution(0, 1);

    bool use_ability = action_distribution(rng_) == 1;

    if (!use_ability) {
        MoveRobotRandomly(robot);
        return;
    }

    std::uniform_int_distribution<int> ability_distribution(0, static_cast<int>(available_abilities.size()) - 1);
    AbilityType selected_ability = available_abilities[ability_distribution(rng_)];

    std::uniform_int_distribution<int> x_distribution(0, field_.GetWidth() - 1);
    std::uniform_int_distribution<int> y_distribution(0, field_.GetHeight() - 1);
    int goal_x = x_distribution(rng_);
    int goal_y = y_distribution(rng_);

    robot.UseAbility(selected_ability,field_,goal_x,goal_y);
}

void Game::ProcessTurn() {
  CheckGameState();
  if (game_state_ != GameState::kPlaying) return;
  MoveComputerRobots();
  CheckGameState();
}

void Game::Update(bool movement_animation_active) {
    if (player_move_pending_ && !movement_animation_active) {
        player_move_pending_ = false;
        ProcessTurn();
    }
}

bool Game::InitializeRobots(const LevelData& level) {
    if (!level_initializer_.Initialize(level, field_, player_robot_, enemy_robots_, healer_robots_)) {
        return false;
    }

    std::uniform_int_distribution<> dist(0, 1);

    for (EnemyRobot& enemy : enemy_robots_) {
        int random_ability = dist(rng_);

        if (random_ability == 0) {
            enemy.AddAbility(AbilityType::kHeal);
        } else {
            enemy.AddAbility(AbilityType::kTeleport);
        }
    }

    return true;
}

bool Game::AreAllEnemiesDefeated() const {
  for (const EnemyRobot& enemy_robot : enemy_robots_) {
    if (enemy_robot.IsAlive()) return false;
  }
  return true;
}

void Game::CheckGameState() {
    UpdatePlayerExperience();

    if (!player_robot_.IsAlive()) {
        game_state_ = GameState::kGameOver;
        logger_.Log(LogLevel::kGameInfo, "Player defeated");
        return;
    }

    if (game_state_ == GameState::kChoosingRankAbility) {
        return;
    }

    if (!AreAllEnemiesDefeated()) {
        return;
    }

    if (level_provider_ != nullptr && level_provider_->HasNextLevel()) {
        if (!StartNextLevel()) {
            game_state_ = GameState::kGameOver;
        }
    } else {
        game_state_ = GameState::kVictory;
        logger_.Log(LogLevel::kGameInfo, "Game won");
    }
}

void Game::ShowMissingAbilityError() {
    ability_message_ = "Error! Ability is missing.";
    logger_.Log(LogLevel::kGameError, "Ability is missing");
}

bool Game::UseImmediateAbility(AbilityType type) {
    ability_message_.clear();
    if (!player_robot_.HasAbility(type)) {
        ShowMissingAbilityError();
        return false;
    }
    return player_robot_.UseAbility(type, field_, 0, 0);
}

void Game::StartTargetAbility(AbilityType type) {
    ability_message_.clear();
    if (!player_robot_.HasAbility(type)) {
        waiting_for_target_ = false;
        pending_ability_ = AbilityType::kNone;
        ShowMissingAbilityError();
        return;
    }

    pending_ability_ = type;
    waiting_for_target_ = true;
}

void Game::HandleTargetClick(int mouse_x, int mouse_y) {
    if (!waiting_for_target_) {
        return;
    }

    int field_pixel_width = field_.GetWidth() * kCellSize;
    int field_pixel_height = field_.GetHeight() * kCellSize;

    if (mouse_x < 0 || mouse_x >= field_pixel_width ||
        mouse_y < 0 || mouse_y >= field_pixel_height) {
        waiting_for_target_ = false;
        pending_ability_ = AbilityType::kNone;
        return;
    }

    int goal_x = mouse_x / kCellSize;
    int goal_y = mouse_y / kCellSize;

    player_robot_.UpdateStatuses();
    if (!player_robot_.IsAlive()) {
      waiting_for_target_ = false;
      pending_ability_ = AbilityType::kNone;
      CheckGameState();
      return;
    }

    AbilityType used_ability = pending_ability_;
    int slowdowns_before = player_robot_.GetStatusValue(StatusType::kSlowdown);
    bool ability_used = player_robot_.UseAbility(pending_ability_, field_, goal_x, goal_y);
    int slowdowns_after = player_robot_.GetStatusValue(StatusType::kSlowdown);

    bool is_blocked_teleport = !ability_used && used_ability == AbilityType::kTeleport 
        && slowdowns_after < slowdowns_before;

    waiting_for_target_ = false;
    pending_ability_ = AbilityType::kNone;

    if (ability_used) {
      if (used_ability == AbilityType::kLongrangeAttack) {
          visual_events_.push_back(VisualEvent{VisualEventType::kLongrangeEffect, goal_x, goal_y, 0, 0, 0, 0});
      }

      ability_message_.clear();
      CheckGameState();
    }

    if (is_blocked_teleport) {
      ability_message_.clear();
      ProcessTurn();
    }
}

bool Game::ChooseInitialAbility(AbilityType selected_ability) {
    if (selected_ability == AbilityType::kNone) {
        return false;
    }

    player_robot_.AddAbility(selected_ability);

    is_initialized_ = InitializeNextLevel();
    if (is_initialized_) {
        game_state_ = GameState::kPlaying;
    } else {
        game_state_ = GameState::kGameOver;
    }

    return true;
}

void Game::UpdatePlayerExperience() {
    int defeated_enemies = 0;

    for (const EnemyRobot& enemy : enemy_robots_) {
        if (!enemy.IsAlive()) defeated_enemies++;
    }

    int old_rank = player_robot_.GetRank();

    while (defeated_enemies_count_ < defeated_enemies) {
        player_robot_.GainExperience(kExperienceForEnemy);
        defeated_enemies_count_++;

        if (player_robot_.GetRank() > old_rank) {
          game_state_ = GameState::kChoosingRankAbility;
        }
    }
}

bool Game::ChooseRankAbility(AbilityType selected_ability) {
    if (selected_ability == AbilityType::kNone) {
        return false;
    }

    if (player_robot_.HasAbility(selected_ability)) {
        if (!player_robot_.UpgradeAbility(selected_ability)) {
            return false;
        }
    } else {
        player_robot_.AddAbility(selected_ability);
        if (!player_robot_.HasAbility(selected_ability)) {
            return false;
        }
    }

    ability_message_.clear();
    game_state_ = GameState::kPlaying;
    CheckGameState();
    return true;
}

void Game::ChooseDisplayMode(int option) {
    if (option < kFirstDisplayModeOption || option > kLastDisplayModeOption) {
        return;
    }

    VisualEvent event;
    event.type = VisualEventType::kSetDisplayMode;
    event.option = option;

    visual_events_.push_back(event);
    game_state_ = GameState::kPlaying;
}

void Game::HandleCommand(const Command& command) {
    if (command.type == CommandType::kQuit) {
        quit_requested_ = true;
        return;
    }

    if (player_move_pending_) {
        return;
    }

    if (game_state_ == GameState::kChoosingAbility) {
        if (command.type == CommandType::kUseAbility) {
            ChooseInitialAbility(command.ability);
        }
        return;
    }

    if (game_state_ == GameState::kChoosingDisplayMode) {
        if (command.type == CommandType::kSelectOption) {
            ChooseDisplayMode(command.option);
        } else if (command.type == CommandType::kCancel) {
            game_state_ = GameState::kPlaying;
        }
        return;
    }

    if (game_state_ == GameState::kChoosingRankAbility) {
        if (command.type == CommandType::kUseAbility) {
            ChooseRankAbility(command.ability);
        }
        return;
    }

    if (game_state_ != GameState::kPlaying) {
        return;
    }

    if (command.type == CommandType::kTargetClick) {
        HandleTargetClick(command.mouse_x, command.mouse_y);
        return;
    }

    if (waiting_for_target_) {
        if (command.type == CommandType::kCancel) {
            waiting_for_target_ = false;
            pending_ability_ = AbilityType::kNone;
        }
        return;
    }

    if (command.type == CommandType::kCancel) {
        return;
    }

    if (command.type == CommandType::kOpenDisplayMode) {
        game_state_ = GameState::kChoosingDisplayMode;
        return;
    }

    if (command.type == CommandType::kMove) {
        int move_start_x = -1;
        int move_start_y = -1;
        field_.GetRobotPosition(player_robot_, move_start_x, move_start_y);

        player_robot_.UpdateStatuses();

        if (!player_robot_.IsAlive()) {
            CheckGameState();
            return;
        }

        int moved_cells = 0;

        MoveResult result = field_.MoveRobot(player_robot_, command.delta_x, command.delta_y, moved_cells);

        if (!player_robot_.IsAlive()) {
            CheckGameState();
            return;
        }

        if (moved_cells > 0) {
            player_robot_.RestoreEnergy(moved_cells * kEnergyPerCell);
        }

        if (result == MoveResult::kFailed) {
            return;
        }

        ability_message_.clear();

        if (moved_cells > 0 && move_start_x >= 0) {
            visual_events_.push_back(VisualEvent{VisualEventType::kPlayerMovement, 
                                    move_start_x, move_start_y, command.delta_x, command.delta_y, moved_cells, 0});
            player_move_pending_ = true;
            logger_.Log(LogLevel::kGameInfo, "Player moved");
        } else {
            ProcessTurn();
        }

        return;
    }

    if (command.type == CommandType::kUseAbility) {
        if (command.ability == AbilityType::kTeleport || command.ability == AbilityType::kLongrangeAttack) {
            StartTargetAbility(command.ability);
            return;
        }

        if (command.ability != AbilityType::kHeal && command.ability != AbilityType::kAreaAttack) {
            return;
        }

        player_robot_.UpdateStatuses();

        if (!player_robot_.IsAlive()) {
            CheckGameState();
            return;
        }

        bool ability_used = UseImmediateAbility(command.ability);

        if (ability_used &&
            command.ability == AbilityType::kAreaAttack) {
            int player_x = -1;
            int player_y = -1;

            if (field_.GetRobotPosition(player_robot_, player_x, player_y)) {
                visual_events_.push_back(VisualEvent{VisualEventType::kAreaEffect, player_x, player_y, 0, 0, 0, 1});
            }
        }

        if (!player_robot_.IsAlive()) {
            CheckGameState();
            return;
        }

        if (ability_used) {
            logger_.Log(LogLevel::kGameInfo, "Player used an ability");
            ability_message_.clear();
            CheckGameState();
        }
    }
}

bool Game::InitializeNextLevel() {
    if (level_provider_ == nullptr) {
        return false;
    }

    const std::size_t level_number = level_provider_->GetNextLevelNumber();

    LevelData level;
    if (level_provider_ == nullptr || !level_provider_->LoadNextLevel(level)) {
        return false;
    }

    current_level_number_ = level_number;
    return InitializeRobots(level);
}

void Game::PreparePlayerForNextLevel() {
    player_robot_.ClearStatuses();
    player_robot_.SetEnergy(player_robot_.GetMaxEnergy());
    defeated_enemies_count_ = 0;
    waiting_for_target_ = false;
    pending_ability_ = AbilityType::kNone;
    ability_message_.clear();
    player_move_pending_ = false;
}

bool Game::StartNextLevel() {
    if (level_provider_ == nullptr || !level_provider_->HasNextLevel()) {
        return false;
    }
    PreparePlayerForNextLevel();

    if (!InitializeNextLevel()) {
        return false;
    }

    game_state_ = GameState::kPlaying;
    logger_.Log(LogLevel::kGameInfo, "Next level started");
    return true;
}

GameView Game::GetView() const {
    return GameView{field_, player_robot_, game_state_, ability_message_};
}

void Game::ProcessCommand(const Command& command) {
    HandleCommand(command);
}

bool Game::IsQuitRequested() const {
    return quit_requested_;
}

std::vector<VisualEvent> Game::TakeVisualEvents() {
    std::vector<VisualEvent> events = std::move(visual_events_);
    visual_events_.clear();
    return events;
}

SavedRobot Game::CreateSavedRobot(const Robot& robot, RobotType type) const {
    SavedRobot saved_robot;

    saved_robot.type = type;
    saved_robot.max_health = robot.GetMaxHealth();
    saved_robot.health = robot.GetHealth();
    saved_robot.attack = robot.GetAttack();
    saved_robot.max_energy = robot.GetMaxEnergy();
    saved_robot.energy = robot.GetEnergy();
    saved_robot.experience = robot.GetExperience();
    saved_robot.experience_to_rank_up = robot.GetExperienceToRankUp();
    saved_robot.rank = robot.GetRank();
    saved_robot.speed = robot.GetSpeed();

    int robot_x = -1;
    int robot_y = -1;

    saved_robot.placed = field_.GetRobotPosition(robot, robot_x, robot_y);

    if (saved_robot.placed) {
        saved_robot.x = robot_x;
        saved_robot.y = robot_y;
    }

    for (const auto& ability_state : robot.GetAbilityStates()) {
        saved_robot.abilities.push_back(SavedAbility{ability_state.first, ability_state.second});
    }

    for (const auto& status_state : robot.GetStatusStates()) {
        saved_robot.statuses.push_back(SavedStatus{status_state.first, status_state.second});
    }

    return saved_robot;
}

SaveData Game::CreateSaveData() const {
    SaveData data;

    data.mode = game_mode_;
    data.game_state = game_state_;
    data.defeated_enemies_count = defeated_enemies_count_;

    if (level_provider_ != nullptr) {
        data.next_level_number = level_provider_->GetNextLevelNumber();
    }

    LevelData field_data;

    if (!field_.ExportLevel(field_data)) {
        return SaveData{};
    }

    data.field_width = field_data.width;
    data.field_height = field_data.height;

    data.cells.reserve(static_cast<std::size_t>(field_data.width * field_data.height));

    for (int y = 0; y < field_data.height; ++y) {
        for (int x = 0; x < field_data.width; ++x) {
            const LevelCellData& source_cell = field_data.cells[y][x];

            SavedCell saved_cell;
            saved_cell.passable = source_cell.passable;
            saved_cell.slowdown = source_cell.slowdown;

            for (const CellStatus& status : source_cell.statuses) {
                saved_cell.statuses.push_back(SavedStatus{status.type, status.amount});
            }

            data.cells.push_back(saved_cell);
        }
    }

    data.robots.push_back(CreateSavedRobot(player_robot_, RobotType::kPlayer));

    for (const EnemyRobot& enemy : enemy_robots_) {
        data.robots.push_back(CreateSavedRobot(enemy, RobotType::kEnemy));
    }

    for (const HealerRobot& healer : healer_robots_) {
        data.robots.push_back(CreateSavedRobot(healer, RobotType::kHealer));
    }

    return data;
}

bool Game::CanSave() const {
    return game_state_ == GameState::kPlaying && !player_move_pending_ && !waiting_for_target_ && player_robot_.IsAlive();
}

bool Game::BuildLevelDataFromSave(const SaveData& data, LevelData& level) const {
    if (data.field_width < GameField::kMinFieldSize || data.field_width > GameField::kMaxFieldSize ||
        data.field_height < GameField::kMinFieldSize || data.field_height > GameField::kMaxFieldSize) {
        return false;
    }

    const std::size_t expected_cell_count = static_cast<std::size_t>(data.field_width) * static_cast<std::size_t>(data.field_height);

    if (data.cells.size() != expected_cell_count) {
        return false;
    }

    LevelData restored_level;
    restored_level.width = data.field_width;
    restored_level.height = data.field_height;
    restored_level.cells.assign(restored_level.height, std::vector<LevelCellData>(restored_level.width));

    for (int y = 0; y < restored_level.height; ++y) {
        for (int x = 0; x < restored_level.width; ++x) {
            const std::size_t cell_index = static_cast<std::size_t>(y) * static_cast<std::size_t>(restored_level.width) + static_cast<std::size_t>(x);
            const SavedCell& saved_cell = data.cells[cell_index];
            LevelCellData& cell_data = restored_level.cells[y][x];

            cell_data.passable = saved_cell.passable;
            cell_data.slowdown = saved_cell.slowdown;

            for (const SavedStatus& saved_status : saved_cell.statuses) {
                cell_data.statuses.push_back(CellStatus{saved_status.type, saved_status.value});
            }
        }
    }

    level = std::move(restored_level);
    return true;
}

void Game::RestoreRobotState(const SavedRobot& saved_robot, Robot& robot) const {
    robot.RestoreAttributes(
        saved_robot.max_health,
        saved_robot.health,
        saved_robot.attack,
        saved_robot.max_energy,
        saved_robot.energy,
        saved_robot.experience,
        saved_robot.experience_to_rank_up,
        saved_robot.rank,
        saved_robot.speed
    );

    robot.ClearAbilities();
    robot.ClearStatuses();

    for (const SavedAbility& saved_ability : saved_robot.abilities) {
        robot.RestoreAbility(saved_ability.type, saved_ability.upgrade_count);
    }

    for (const SavedStatus& saved_status : saved_robot.statuses) {
        robot.RestoreStatus( saved_status.type, saved_status.value);
    }
}

bool Game::RestoreSaveData(const SaveData& data) {
    if (level_provider_ == nullptr || data.next_level_number < kFirstLevelNumber) {
        return false;
    }

    LevelData restored_level;
    if (!BuildLevelDataFromSave(data, restored_level)) {
        return false;
    }

    std::vector<std::vector<bool>> occupied(restored_level.height, std::vector<bool>( restored_level.width, false));

    const SavedRobot* saved_player = nullptr;
    std::size_t enemy_count = 0;
    std::size_t healer_count = 0;
    int player_count = 0;

    for (const SavedRobot& saved_robot : data.robots) {
        if (saved_robot.type == RobotType::kPlayer) {
            ++player_count;
            saved_player = &saved_robot;
        } else if (saved_robot.type == RobotType::kEnemy) {
            ++enemy_count;
        } else if (saved_robot.type == RobotType::kHealer) {
            ++healer_count;
        } else {
            return false;
        }

        if (saved_robot.type == RobotType::kPlayer && !saved_robot.placed) {
            return false;
        }

        if (!saved_robot.placed) {
            if (saved_robot.health > 0) {
                return false;
            }

            continue;
        }

        if (saved_robot.x < 0 || saved_robot.x >= restored_level.width || saved_robot.y < 0 || saved_robot.y >= restored_level.height) {
            return false;
        }

        if (!restored_level.cells[saved_robot.y][saved_robot.x].passable) {
            return false;
        }

        if (occupied[saved_robot.y][saved_robot.x]) {
            return false;
        }

        occupied[saved_robot.y][saved_robot.x] = true;
    }

    if (player_count != 1 || saved_player == nullptr) {
        return false;
    }

    if (!level_provider_->SetNextLevelNumber(data.next_level_number)) {
        return false;
    }

    if (!field_.ApplyLevel(restored_level)) {
        return false;
    }

    RestoreRobotState(*saved_player, player_robot_);

    enemy_robots_.clear();
    healer_robots_.clear();

    enemy_robots_.reserve(enemy_count);
    healer_robots_.reserve(healer_count);

    for (const SavedRobot& saved_robot : data.robots) {
        if (saved_robot.type == RobotType::kEnemy) {
            enemy_robots_.emplace_back(saved_robot.max_health, saved_robot.attack,
                                       saved_robot.max_energy, saved_robot.experience_to_rank_up);

            RestoreRobotState(saved_robot, enemy_robots_.back());

            if (saved_robot.placed && !field_.PlaceRobot(enemy_robots_.back(), saved_robot.x, saved_robot.y)) {
                return false;
            }
        }

        if (saved_robot.type == RobotType::kHealer) {
            healer_robots_.emplace_back(saved_robot.max_health, saved_robot.attack, 
                                        saved_robot.max_energy, saved_robot.experience_to_rank_up);

            RestoreRobotState( saved_robot, healer_robots_.back());

            if (saved_robot.placed && !field_.PlaceRobot(healer_robots_.back(), saved_robot.x, saved_robot.y)) {
                return false;
            }
        }
    }

    RestoreRobotState(*saved_player, player_robot_);

    if (!field_.PlaceRobot(player_robot_, saved_player->x, saved_player->y)) {
        return false;
    }

    game_mode_ = data.mode;
    game_state_ = data.game_state;
    defeated_enemies_count_ = data.defeated_enemies_count;

    if (data.next_level_number > kFirstLevelNumber) {
        current_level_number_ = data.next_level_number - 1;
    } else {
        current_level_number_ = kFirstLevelNumber;
    }

    is_initialized_ = true;
    waiting_for_target_ = false;
    pending_ability_ = AbilityType::kNone;
    ability_message_.clear();
    player_move_pending_ = false;
    visual_events_.clear();
    quit_requested_ = false;

    return true;
}

bool Game::CanLoad() const {
    return game_state_ == GameState::kPlaying && !player_move_pending_ &&
           !waiting_for_target_ && player_robot_.IsAlive();
}