#ifndef GAME_INPUT_H_
#define GAME_INPUT_H_

#include "command.h"

class Input {
  public:
    virtual ~Input() = default;

    virtual bool PollCommand(Command& command) = 0;
};

#endif