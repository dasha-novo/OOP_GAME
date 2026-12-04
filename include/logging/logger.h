#ifndef GAME_LOGGER_H_
#define GAME_LOGGER_H_

#include <fstream>
#include <string>
#include <utility>

#include "logging/log_level.h"

class ILogger {
  public:
    virtual ~ILogger() = default;

    virtual void Log(LogLevel level, const std::string& message) const = 0;
};

template <LogOutputMode OutputMode>
class Logger : public ILogger {
  public:
    Logger(LogMask enabled_levels, std::string base_filename)
        : enabled_levels_(enabled_levels),
          base_filename_(std::move(base_filename)) {}

    void Log(LogLevel level, const std::string& message) const override {
        if (!IsEnabled(level)) {
            return;
        }

        std::ofstream file(GetFilename(level), std::ios::app);

        if (!file.is_open()) {
            return;
        }

        file << message << '\n';
    }

  private:
    LogMask enabled_levels_;
    std::string base_filename_;

    bool IsEnabled(LogLevel level) const {
        return (enabled_levels_ & LogLevelMask(level)) != 0;
    }

    static bool IsErrorLevel(LogLevel level) {
        return level == LogLevel::kProgramError || level == LogLevel::kGameError;
    }

    std::string GetFilename(LogLevel level) const {
        if constexpr (OutputMode == LogOutputMode::kSingleFile) {
            return base_filename_;
        }

        if (IsErrorLevel(level)) {
            return base_filename_ + "_errors.log";
        }

        return base_filename_ + "_info.log";
    }
};

#endif