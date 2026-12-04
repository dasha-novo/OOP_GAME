#include "save/save_manager.h"

#include <fstream>
#include <utility>

namespace {

    constexpr const char* kRobotsLine = "ROBOTS";
    constexpr const char* kAbilitiesLine = "ABILITIES";
    constexpr const char* kStatusesLine = "STATUSES";
    constexpr const char* kSaveHeader = "SAVE";
    constexpr const char* kModeLine = "MODE";
    constexpr const char* kStateLine = "STATE";
    constexpr const char* kNextLevelLine = "NEXT_LEVEL";
    constexpr const char* kDefeatedLine = "DEFEATED";
    constexpr const char* kFieldLine = "FIELD";
    constexpr const char* kCellLine = "CELL";
    constexpr const char* kRobotLine = "ROBOT";
    constexpr const char* kAbilityLine = "ABILITY";
    constexpr const char* kStatusLine = "STATUS";
    constexpr const char* kEndLine = "END";

    bool IsValidAbilityType(AbilityType type) {
        switch (type) {
            case AbilityType::kHeal:
            case AbilityType::kTeleport:
            case AbilityType::kAreaAttack:
            case AbilityType::kLongrangeAttack:
                return true;

            case AbilityType::kNone:
                return false;
        }

        return false;
    }

    bool IsValidStatusType(StatusType type) {
        switch (type) {
            case StatusType::kSlowdown:
            case StatusType::kOverload:
            case StatusType::kBurn:
            case StatusType::kShield:
                return true;
        }

        return false;
    }

    bool IsValidRobotType(RobotType type) {
        switch (type) {
            case RobotType::kPlayer:
            case RobotType::kEnemy:
            case RobotType::kHealer:
                return true;
        }

        return false;
    }

    bool IsValidGameMode(GameMode mode) {
        switch (mode) {
            case GameMode::kFixed:
            case GameMode::kRandom:
            case GameMode::kInfinite:
                return true;
        }

        return false;
    }

    bool IsValidGameState(GameState state) {
        switch (state) {
            case GameState::kChoosingAbility:
            case GameState::kPlaying:
            case GameState::kChoosingRankAbility:
            case GameState::kChoosingDisplayMode:
            case GameState::kVictory:
            case GameState::kGameOver:
                return true;
        }

        return false;
    }
}

bool SaveManager::Save(const std::string& filename, const SaveData& data) const {
        if (!IsValid(data)) {
            return false;
        }

        std::ofstream file(filename);

        if (!file.is_open()) {
            return false;
        }

        file << kSaveHeader << ' ' << data.format_version << '\n';
        file << kModeLine << ' ' << static_cast<int>(data.mode) << '\n';
        file << kStateLine << ' ' << static_cast<int>(data.game_state) << '\n';
        file << kNextLevelLine << ' ' << data.next_level_number << '\n';
        file << kDefeatedLine << ' ' << data.defeated_enemies_count << '\n';

        file << kFieldLine << ' '
            << data.field_width << ' '
            << data.field_height << ' '
            << data.cells.size() << '\n';

        for (const SavedCell& cell : data.cells) {
            file << kCellLine << ' '
                << (cell.passable ? 1 : 0) << ' '
                << cell.slowdown << ' '
                << cell.statuses.size() << '\n';

            for (const SavedStatus& status : cell.statuses) {
                file << kStatusLine << ' '
                    << static_cast<int>(status.type) << ' '
                    << status.value << '\n';
            }
        }

        file << "ROBOTS " << data.robots.size() << '\n';

        for (const SavedRobot& robot : data.robots) {
            file << kRobotLine << ' '
                << static_cast<int>(robot.type) << ' '
                << (robot.placed ? 1 : 0) << ' '
                << robot.x << ' '
                << robot.y << ' '
                << robot.max_health << ' '
                << robot.health << ' '
                << robot.attack << ' '
                << robot.max_energy << ' '
                << robot.energy << ' '
                << robot.experience << ' '
                << robot.experience_to_rank_up << ' '
                << robot.rank << ' '
                << robot.speed << '\n';

            file << "ABILITIES " << robot.abilities.size() << '\n';

            for (const SavedAbility& ability : robot.abilities) {
                file << kAbilityLine << ' '
                    << static_cast<int>(ability.type) << ' '
                    << ability.upgrade_count << '\n';
            }

            file << "STATUSES " << robot.statuses.size() << '\n';

            for (const SavedStatus& status : robot.statuses) {
                file << kStatusLine << ' '
                    << static_cast<int>(status.type) << ' '
                    << status.value << '\n';
            }
        }

        file << kEndLine << '\n';
        return file.good();
    }

bool ReadCount(std::istream& file, std::size_t& count) {
        long long raw_count = 0;

        if (!(file >> raw_count) || raw_count < 0) {
            return false;
        }
        count = static_cast<std::size_t>(raw_count);
        return true;
}

bool SaveManager::Load(const std::string& filename, SaveData& data) const {
        std::ifstream file(filename);

        if (!file.is_open()) {
            return false;
        }

        SaveData loaded_data;
        std::string tag;
        int enum_value = 0;

        if (!(file >> tag) || tag != kSaveHeader || !(file >> loaded_data.format_version)) {
            return false;
        }

        if (!(file >> tag) || tag != kModeLine || !(file >> enum_value)) {
            return false;
        }

        loaded_data.mode = static_cast<GameMode>(enum_value);

        if (!(file >> tag) || tag != kStateLine || !(file >> enum_value)) {
            return false;
        }

        loaded_data.game_state = static_cast<GameState>(enum_value);

        if (!(file >> tag) || tag != kNextLevelLine || !(file >> loaded_data.next_level_number)) {
            return false;
        }

        if (!(file >> tag) || tag != kDefeatedLine || !(file >> loaded_data.defeated_enemies_count)) {
            return false;
        }

        std::size_t cell_count = 0;

        if (!(file >> tag) || tag != kFieldLine || !(file >> loaded_data.field_width >> loaded_data.field_height) ||
            !ReadCount(file, cell_count)) {
            return false;
        }

        if (loaded_data.field_width <= 0 || loaded_data.field_height <= 0) {
            return false;
        }

        const std::size_t expected_cell_count = static_cast<std::size_t>(loaded_data.field_width) * static_cast<std::size_t>(loaded_data.field_height);

        if (cell_count != expected_cell_count) {
            return false;
        }

        loaded_data.cells.reserve(cell_count);

        for (std::size_t cell_index = 0; cell_index < cell_count; ++cell_index) {
            SavedCell cell;
            int passable_value = 0;
            std::size_t status_count = 0;

            if (!(file >> tag) || tag != kCellLine || !(file >> passable_value >> cell.slowdown) || !ReadCount(file, status_count)) {
                return false;
            }

            if (passable_value != 0 && passable_value != 1) {
                return false;
            }

            cell.passable = passable_value == 1;
            cell.statuses.reserve(status_count);

            for (std::size_t status_index = 0; status_index < status_count; ++status_index) {
                SavedStatus status;
                int status_type = 0;

                if (!(file >> tag) || tag != kStatusLine || !(file >> status_type >> status.value)) {
                    return false;
                }

                status.type = static_cast<StatusType>(status_type);
                cell.statuses.push_back(status);
            }

            loaded_data.cells.push_back(cell);
        }

        std::size_t robot_count = 0;

        if (!(file >> tag) || tag != kRobotsLine || !ReadCount(file, robot_count)) {
            return false;
        }

        loaded_data.robots.reserve(robot_count);

        for (std::size_t robot_index = 0; robot_index < robot_count; ++robot_index) {
            SavedRobot robot;
            int robot_type = 0;
            int placed_value = 0;

            if (!(file >> tag) || tag != kRobotLine ||
                !(file >> robot_type
                    >> placed_value
                    >> robot.x
                    >> robot.y
                    >> robot.max_health
                    >> robot.health
                    >> robot.attack
                    >> robot.max_energy
                    >> robot.energy
                    >> robot.experience
                    >> robot.experience_to_rank_up
                    >> robot.rank
                    >> robot.speed)) {
                return false;
            }

            if (placed_value != 0 && placed_value != 1) {
                return false;
            }

            robot.type = static_cast<RobotType>(robot_type);
            robot.placed = placed_value == 1;
            std::size_t ability_count = 0;

            if (!(file >> tag) || tag != kAbilitiesLine || !ReadCount(file, ability_count)) {
                return false;
            }

            robot.abilities.reserve(ability_count);

            for (std::size_t ability_index = 0; ability_index < ability_count; ++ability_index) {
                SavedAbility ability;
                int ability_type = 0;

                if (!(file >> tag) || tag != kAbilityLine || !(file >> ability_type >> ability.upgrade_count)) {
                    return false;
                }

                ability.type = static_cast<AbilityType>(ability_type);
                robot.abilities.push_back(ability);
            }

            std::size_t status_count = 0;

            if (!(file >> tag) || tag != kStatusesLine || !ReadCount(file, status_count)) {
                return false;
            }

            robot.statuses.reserve(status_count);

            for (std::size_t status_index = 0; status_index < status_count; ++status_index) {
                SavedStatus status;
                int status_type = 0;

                if (!(file >> tag) || tag != kStatusLine || !(file >> status_type >> status.value)) {
                    return false;
                }

                status.type = static_cast<StatusType>(status_type);
                robot.statuses.push_back(status);
            }

            loaded_data.robots.push_back(robot);
        }

        if (!(file >> tag) || tag != kEndLine) {
            return false;
        }

        std::string extra_data;
        if (file >> extra_data) {
            return false;
        }

        if (!IsValid(loaded_data)) {
            return false;
        }

        data = std::move(loaded_data);
        return true;
}

bool SaveManager::IsValid(const SaveData& data) {
        if (data.format_version != SaveData::kCurrentFormatVersion) {
            return false;
        }

        if (!IsValidGameMode(data.mode) || !IsValidGameState(data.game_state)) {
            return false;
        }

        if (data.next_level_number == 0 || data.defeated_enemies_count < 0 ||
            data.field_width <= 0 || data.field_height <= 0) {
            return false;
        }

        const std::size_t expected_cells = static_cast<std::size_t>(data.field_width) * static_cast<std::size_t>(data.field_height);

        if (data.cells.size() != expected_cells) {
            return false;
        }

        for (const SavedCell& cell : data.cells) {
            if (cell.slowdown < 0) {
                return false;
            }

            for (const SavedStatus& status : cell.statuses) {
                if (!IsValidStatusType(status.type) || status.value <= 0) {
                    return false;
                }
            }
        }

        int player_count = 0;

        for (const SavedRobot& robot : data.robots) {
            if (!IsValidRobotType(robot.type)) {
                return false;
            }

            if (robot.type == RobotType::kPlayer) {
                ++player_count;
            }

            if (robot.placed &&
                (robot.x < 0 || robot.x >= data.field_width || robot.y < 0 ||  robot.y >= data.field_height)) {
                return false;
            }

            if (robot.type == RobotType::kPlayer && !robot.placed) {
                return false;
            }

            if (robot.max_health <= 0 || robot.health < 0 || robot.health > robot.max_health ||
                robot.attack < 0 || robot.max_energy < 0 || robot.energy < 0 ||
                robot.energy > robot.max_energy || robot.experience < 0 || robot.experience_to_rank_up <= 0 ||
                robot.rank <= 0 || robot.speed < 0) {
                return false;
            }

            for (const SavedAbility& ability : robot.abilities) {
                if (!IsValidAbilityType(ability.type) || ability.upgrade_count < 0) {
                    return false;
                }
            }

            for (const SavedStatus& status : robot.statuses) {
                if (!IsValidStatusType(status.type) || status.value <= 0) {
                    return false;
                }
            }
        }

        return player_count == 1;
}