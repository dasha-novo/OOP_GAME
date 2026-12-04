#ifndef GAME_LOG_LEVEL_H_
#define GAME_LOG_LEVEL_H_

enum class LogLevel {
    kProgramInfo,
    kGameInfo,
    kProgramError,
    kGameError
};

enum class LogOutputMode {
    kSingleFile,
    kSeparateFiles
};

using LogMask = unsigned int;

constexpr LogMask LogLevelMask(LogLevel level) {
    return 1u << static_cast<unsigned int>(level);
}

#endif