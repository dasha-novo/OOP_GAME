#ifndef GAME_SAVE_MANAGER_H_
#define GAME_SAVE_MANAGER_H_

#include <string>

#include "save/save_data.h"

class SaveManager {
  public:
    bool Save(const std::string& filename, const SaveData& data) const;
    bool Load(const std::string& filename, SaveData& data) const;

  private:
    static bool IsValid(const SaveData& data);
};

#endif