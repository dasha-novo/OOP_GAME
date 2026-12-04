#include "input/sfml_input.h"

#include <fstream>
#include <iostream>
#include <sstream>

SfmlInput::SfmlInput(GameWindow& window)
    : window_(window) {
    SetDefaultTables();
    LoadTables("controls.txt");
}

bool SfmlInput::PollCommand(Command& command) {
    sf::Event event;

    while (window_.PollEvent(event)) {
        command = Command{};

        if (event.type == sf::Event::Closed) {
            command.type = CommandType::kQuit;
            return true;
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            command.type = CommandType::kTargetClick;
            command.mouse_x = event.mouseButton.x;
            command.mouse_y = event.mouseButton.y;
            return true;
        }

        if (event.type != sf::Event::KeyPressed) {
            continue;
        }

        auto found_action = key_to_action_.find(event.key.code);
        if (found_action == key_to_action_.end()) {
            continue;
        }

        command = ActionToCommand(found_action->second);
        return true;
    }

    return false;
}

void SfmlInput::SetDefaultTables() {
    tables_.clear();
    key_to_action_.clear();

    tables_[Action::kMoveUp] = sf::Keyboard::Up;
    tables_[Action::kMoveDown] = sf::Keyboard::Down;
    tables_[Action::kMoveLeft] = sf::Keyboard::Left;
    tables_[Action::kMoveRight] = sf::Keyboard::Right;

    tables_[Action::kHeal] = sf::Keyboard::H;
    tables_[Action::kTeleport] = sf::Keyboard::T;
    tables_[Action::kAreaAttack] = sf::Keyboard::A;
    tables_[Action::kLongrangeAttack] = sf::Keyboard::R;

    tables_[Action::kOpenDisplayMode] = sf::Keyboard::L;
    tables_[Action::kDisplayMode1] = sf::Keyboard::Num1;
    tables_[Action::kDisplayMode2] = sf::Keyboard::Num2;
    tables_[Action::kDisplayMode3] = sf::Keyboard::Num3;
    tables_[Action::kDisplayMode4] = sf::Keyboard::Num4;

    tables_[Action::kOpenMenu] = sf::Keyboard::M;
    tables_[Action::kSaveGame] = sf::Keyboard::S;
    tables_[Action::kLoadGame] = sf::Keyboard::O;
    tables_[Action::kCancel] = sf::Keyboard::Escape;

    for (const auto& table : tables_) {
        key_to_action_[table.second] = table.first;
    }
}

bool SfmlInput::LoadTables(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Warning: cannot open " << filename
                  << ". Default controls are used.\n";
        return false;
    }

    std::map<Action, sf::Keyboard::Key> new_tables;
    std::map<sf::Keyboard::Key, Action> new_key_to_action_;

    bool is_valid = true;
    int line_number = 0;
    std::string line;

    while (std::getline(file, line)) {
        ++line_number;

        std::istringstream line_stream(line);
        std::string action_name;
        std::string key_name;
        std::string extra_text;

        if (!(line_stream >> action_name)) {
            continue;
        }

        if (action_name[0] == '#') {
            continue;
        }

        if (!(line_stream >> key_name) || (line_stream >> extra_text)) {
            std::cerr << "Error in " << filename << " at line " << line_number << ".\n";
            is_valid = false;
            continue;
        }

        Action action;
        sf::Keyboard::Key key;

        if (!ParseAction(action_name, action)) {
            std::cerr << "Unknown action at line " << line_number << ".\n";
            is_valid = false;
            continue;
        }

        if (!ParseKey(key_name, key)) {
            std::cerr << "Unknown key at line " << line_number << ".\n";
            is_valid = false;
            continue;
        }

        if (new_tables.find(action) != new_tables.end()) {
            std::cerr << "The same action is configured twice at line " << line_number << ".\n";
            is_valid = false;
            continue;
        }

        if (new_key_to_action_.find(key) != new_key_to_action_.end()) {
            std::cerr << "The same key is assigned to several actions at line " << line_number << ".\n";
            is_valid = false;
            continue;
        }

        new_tables[action] = key;
        new_key_to_action_[key] = action;
    }

    const std::size_t required_actions = static_cast<std::size_t>(Action::kCount);

    if (new_tables.size() != required_actions) {
        std::cerr << "Error: not all actions are configured in " << filename << ".\n";
        is_valid = false;
    }

    if (!is_valid) {
        std::cerr << "Warning: default controls are used.\n";
        return false;
    }

    tables_ = new_tables;
    key_to_action_ = new_key_to_action_;

    return true;
}

bool SfmlInput::ParseAction(const std::string& text, Action& action) {
    static const std::map<std::string, Action> actions = {
        {"MoveUp", Action::kMoveUp},
        {"MoveDown", Action::kMoveDown},
        {"MoveLeft", Action::kMoveLeft},
        {"MoveRight", Action::kMoveRight},
        {"Heal", Action::kHeal},
        {"Teleport", Action::kTeleport},
        {"AreaAttack", Action::kAreaAttack},
        {"LongrangeAttack", Action::kLongrangeAttack},
        {"OpenDisplayMode", Action::kOpenDisplayMode},
        {"DisplayMode1", Action::kDisplayMode1},
        {"DisplayMode2", Action::kDisplayMode2},
        {"DisplayMode3", Action::kDisplayMode3},
        {"DisplayMode4", Action::kDisplayMode4},
        {"OpenMenu", Action::kOpenMenu},
        {"SaveGame", Action::kSaveGame},
        {"LoadGame", Action::kLoadGame},
        {"Cancel", Action::kCancel}
    };

    auto found_action = actions.find(text);

    if (found_action == actions.end()) {
        return false;
    }

    action = found_action->second;
    return true;
}

bool SfmlInput::ParseKey(const std::string& text, sf::Keyboard::Key& key) {
    static const std::map<std::string, sf::Keyboard::Key> keys = {
        {"Up", sf::Keyboard::Up},
        {"Down", sf::Keyboard::Down},
        {"Left", sf::Keyboard::Left},
        {"Right", sf::Keyboard::Right},
        {"A", sf::Keyboard::A},
        {"H", sf::Keyboard::H},
        {"L", sf::Keyboard::L},
        {"R", sf::Keyboard::R},
        {"T", sf::Keyboard::T},
        {"Num1", sf::Keyboard::Num1},
        {"Num2", sf::Keyboard::Num2},
        {"Num3", sf::Keyboard::Num3},
        {"Num4", sf::Keyboard::Num4},
        {"M", sf::Keyboard::M},
        {"S", sf::Keyboard::S},
        {"O", sf::Keyboard::O},
        {"Escape", sf::Keyboard::Escape}
    };

    auto found_key = keys.find(text);

    if (found_key == keys.end()) {
        return false;
    }

    key = found_key->second;
    return true;
}

Command SfmlInput::ActionToCommand(Action action) const {
    Command command;

    switch (action) {
        case Action::kMoveUp:
            command.type = CommandType::kMove;
            command.delta_y = -1;
            break;

        case Action::kMoveDown:
            command.type = CommandType::kMove;
            command.delta_y = 1;
            break;

        case Action::kMoveLeft:
            command.type = CommandType::kMove;
            command.delta_x = -1;
            break;

        case Action::kMoveRight:
            command.type = CommandType::kMove;
            command.delta_x = 1;
            break;

        case Action::kHeal:
            command.type = CommandType::kUseAbility;
            command.ability = AbilityType::kHeal;
            break;

        case Action::kTeleport:
            command.type = CommandType::kUseAbility;
            command.ability = AbilityType::kTeleport;
            break;

        case Action::kAreaAttack:
            command.type = CommandType::kUseAbility;
            command.ability = AbilityType::kAreaAttack;
            break;

        case Action::kLongrangeAttack:
            command.type = CommandType::kUseAbility;
            command.ability = AbilityType::kLongrangeAttack;
            break;

        case Action::kOpenDisplayMode:
            command.type = CommandType::kOpenDisplayMode;
            break;

        case Action::kDisplayMode1:
            command.type = CommandType::kSelectOption;
            command.option = 1;
            break;

        case Action::kDisplayMode2:
            command.type = CommandType::kSelectOption;
            command.option = 2;
            break;

        case Action::kDisplayMode3:
            command.type = CommandType::kSelectOption;
            command.option = 3;
            break;

        case Action::kDisplayMode4:
            command.type = CommandType::kSelectOption;
            command.option = 4;
            break;

        case Action::kOpenMenu:
            command.type = CommandType::kOpenMenu;
            break;

        case Action::kSaveGame:
            command.type = CommandType::kSaveGame;
            break;

        case Action::kLoadGame:
            command.type = CommandType::kLoadGame;
            break;

        case Action::kCancel:
            command.type = CommandType::kCancel;
            break;

        case Action::kCount:
            break;
    }

    return command;
}