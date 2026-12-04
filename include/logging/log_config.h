#ifndef GAME_LOG_CONFIG_H_
#define GAME_LOG_CONFIG_H_

#include <string>

#include "logging/log_level.h"

class LogConfigLoader {
  public:
    bool Load(const std::string& filename, LogMask& enabled_levels) const;

  private:
    static bool ParseLevel(const std::string& text, LogLevel& level);
    static bool ParseEnabled(const std::string& text, bool& enabled);
};

#endif