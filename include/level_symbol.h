#ifndef GAME_LEVEL_SYMBOL_H_
#define GAME_LEVEL_SYMBOL_H_

namespace level_symbol {

    inline constexpr char kPassableCellSymbol = '.';
    inline constexpr char kBlockedCellSymbol = '#';
    inline constexpr char kSlowdownOneSymbol = '1';
    inline constexpr char kSlowdownTwoSymbol = '2';
    inline constexpr char kSlowdownThreeSymbol = '3';

    inline constexpr int kNoSlowdown = 0;
    inline constexpr int kSlowdownOne = 1;
    inline constexpr int kSlowdownTwo = 2;
    inline constexpr int kSlowdownThree = 3;

    inline constexpr char kStatusesSectionName[] = "STATUSES";
    inline constexpr char kRobotsSectionName[] = "ROBOTS";
}

#endif