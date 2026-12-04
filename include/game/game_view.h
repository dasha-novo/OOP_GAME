#ifndef GAME_GAME_VIEW_H_
#define GAME_GAME_VIEW_H_

#include <string>

#include "game/game_state.h"

class GameField;
class Robot;

struct GameView {
    const GameField& field;
    const Robot& player;
    GameState game_state;
    const std::string& ability_message;
    const std::string& game_message;
};

#endif