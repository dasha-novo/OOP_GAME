#include "logging/log_config.h"

#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

namespace {
    constexpr int kRequiredLevelCount = 4;
}

bool LogConfigLoader::Load(const std::string& filename, LogMask& enabled_levels) const {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Unable to open logging configuration.\n";
        return false;
    }

    const std::map<LogLevel, bool> default_levels = {
        {LogLevel::kProgramInfo, false},
        {LogLevel::kGameInfo, false},
        {LogLevel::kProgramError, false},
        {LogLevel::kGameError, false}
    };

    std::map<LogLevel, bool> loaded_levels = default_levels;
    std::map<LogLevel, bool> configured_levels;

    std::string line;
    int configured_count = 0;
    LogMask loaded_mask = 0;

    while (std::getline(file, line)) {
        std::istringstream line_stream(line);
        std::string level_name;
        std::string enabled_name;
        std::string extra_text;

        if (!(line_stream >> level_name)) {
            continue;
        }

        if (!level_name.empty() && level_name.front() == '#') {
            continue;
        }

        if (!(line_stream >> enabled_name) || (line_stream >> extra_text)) {
            std::cerr << "Invalid logging configuration line.\n";
            return false;
        }

        LogLevel level;

        if (!ParseLevel(level_name, level)) {
            std::cerr << "Unknown logging level.\n";
            return false;
        }

        if (configured_levels.find(level) != configured_levels.end()) {
            std::cerr << "Logging level is configured twice.\n";
            return false;
        }

        bool enabled = false;

        if (!ParseEnabled(enabled_name, enabled)) {
            std::cerr << "Invalid logging switch.\n";
            return false;
        }

        configured_levels[level] = true;
        loaded_levels[level] = enabled;
        ++configured_count;

        if (enabled) {
            loaded_mask |= LogLevelMask(level);
        }
    }

    if (configured_count != kRequiredLevelCount) {
        std::cerr << "Not all logging levels are configured.\n";
        return false;
    }

    enabled_levels = loaded_mask;
    return true;
}

bool LogConfigLoader::ParseLevel(const std::string& text, LogLevel& level) {
    if (text == "ProgramInfo") {
        level = LogLevel::kProgramInfo;
    } else if (text == "GameInfo") {
        level = LogLevel::kGameInfo;
    } else if (text == "ProgramError") {
        level = LogLevel::kProgramError;
    } else if (text == "GameError") {
        level = LogLevel::kGameError;
    } else {
        return false;
    }

    return true;
}

bool LogConfigLoader::ParseEnabled(const std::string& text, bool& enabled) {
    if (text == "on") {
        enabled = true;
    } else if (text == "off") {
        enabled = false;
    } else {
        return false;
    }

    return true;
}