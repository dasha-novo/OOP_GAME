#ifndef GAME_CELL_STATUS_H_
#define GAME_CELL_STATUS_H_

#include "statuses/status_type.h"

struct CellStatus {
    StatusType type;
    int amount;
};

#endif