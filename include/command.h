#ifndef GAME_COMMAND_H_
#define GAME_COMMAND_H_

#include "ability_type.h"

enum class CommandType {
    kNone,
    kQuit,

    kMove,
    kUseAbility,
    kTargetClick,

    kOpenDisplayMode,
    kSelectOption,
    kCancel,

    kOpenMenu,
    kNewGame,
    kLoadGame,
    kSaveGame,
    kExitToMenu
};

struct Command {
    CommandType type = CommandType::kNone;

    int delta_x = 0;
    int delta_y = 0;

    AbilityType ability = AbilityType::kNone;

    int option = 0;

    int mouse_x = 0;
    int mouse_y = 0;
};

#endif