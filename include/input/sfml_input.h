#ifndef GAME_SFML_INPUT_H_
#define GAME_SFML_INPUT_H_

#include <map>
#include <string>

#include "graphics/game_window.h"
#include "input/input.h"

class SfmlInput final : public Input {
  public:
    explicit SfmlInput(GameWindow& window);

    bool PollCommand(Command& command) override;

  private:
    enum class Action {
        kMoveUp,
        kMoveDown,
        kMoveLeft,
        kMoveRight,

        kHeal,
        kTeleport,
        kAreaAttack,
        kLongrangeAttack,

        kOpenDisplayMode,
        kDisplayMode1,
        kDisplayMode2,
        kDisplayMode3,
        kDisplayMode4,

        kCancel,
        kOpenMenu,
        kSaveGame,
        kLoadGame,
        kCount
    };

    GameWindow& window_;
    std::map<Action, sf::Keyboard::Key> tables_;
    std::map<sf::Keyboard::Key, Action> key_to_action_;

    void SetDefaultTables();
    bool LoadTables(const std::string& filename);
    static bool ParseAction(const std::string& text, Action& action);
    static bool ParseKey(const std::string& text, sf::Keyboard::Key& key);
    Command ActionToCommand(Action action) const;
};

#endif