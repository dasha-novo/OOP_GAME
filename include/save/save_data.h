#ifndef GAME_SAVE_DATA_H_
#define GAME_SAVE_DATA_H_

#include <cstddef>
#include <vector>

#include "abilities/ability_type.h"
#include "game/game_mode.h"
#include "game/game_state.h"
#include "robots/robot_type.h"
#include "statuses/status_type.h"

struct SavedAbility {
    AbilityType type = AbilityType::kNone;
    int upgrade_count = 0;
};

struct SavedStatus {
    StatusType type = StatusType::kSlowdown;
    int value = 0;
};

struct SavedCell {
    bool passable = true;
    int slowdown = 0;
    std::vector<SavedStatus> statuses;
};

struct SavedRobot {
    RobotType type = RobotType::kEnemy;

    bool placed = false;
    int x = -1;
    int y = -1;

    int max_health = 0;
    int health = 0;
    int attack = 0;
    int max_energy = 0;
    int energy = 0;
    int experience = 0;
    int experience_to_rank_up = 0;
    int rank = 1;
    int speed = 0;

    std::vector<SavedAbility> abilities;
    std::vector<SavedStatus> statuses;
};

struct SaveData {
    static constexpr int kCurrentFormatVersion = 1;

    int format_version = kCurrentFormatVersion;
    GameMode mode = GameMode::kFixed;
    GameState game_state = GameState::kPlaying;

    std::size_t next_level_number = 1;

    int defeated_enemies_count = 0;

    int field_width = 0;
    int field_height = 0;
    std::vector<SavedCell> cells;
    std::vector<SavedRobot> robots;
};

#endif