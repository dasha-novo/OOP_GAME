#ifndef GAME_GAME_LOOP_H_
#define GAME_GAME_LOOP_H_

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "game/command.h"
#include "game/game.h"
#include "game/game_mode.h"
#include "levels/level_cycle.h"
#include "save/save_data.h"
#include "game/visual_event.h"

class IGameLoop {
  public:
    virtual ~IGameLoop() = default;

    virtual GameView GetView() const = 0;
    virtual void ProcessCommand(const Command& command) = 0;
    virtual void Update(bool movement_animation_active) = 0;
    virtual bool IsQuitRequested() const = 0;
    virtual std::vector<VisualEvent> TakeVisualEvents() = 0;
    virtual bool CanSave() const = 0;
    virtual bool CanLoad() const = 0;
    virtual SaveData CreateSaveData() const = 0;
    virtual bool RestoreSaveData(const SaveData& data) = 0;
};

template <typename LevelGenerator, std::size_t LevelCount>
class GameLoop final : public IGameLoop {
  public:
    GameLoop(LevelGenerator generator, GameMode mode, ILogger& logger)
            : level_provider_(std::make_unique<LevelCycle<LevelGenerator, LevelCount>>(std::move(generator))), game_(std::make_unique<Game>(*level_provider_, mode, logger)) {}

    GameView GetView() const override {
        return game_->GetView();
    }

    void ProcessCommand(const Command& command) override {
        game_->ProcessCommand(command);
    }

    void Update(bool movement_animation_active) override {
        game_->Update(movement_animation_active);
    }

    bool IsQuitRequested() const override {
        return game_->IsQuitRequested();
    }

    std::vector<VisualEvent> TakeVisualEvents() override {
        return game_->TakeVisualEvents();
    }

    bool CanSave() const override {
        return game_->CanSave();
    }

    bool CanLoad() const override {
        return game_->CanLoad();
    }

    SaveData CreateSaveData() const override {
        return game_->CreateSaveData();
    }

    bool RestoreSaveData(const SaveData& data) override {
        return game_->RestoreSaveData(data);
    }

  private:
    std::unique_ptr<LevelProvider> level_provider_;
    std::unique_ptr<Game> game_;
};

#endif