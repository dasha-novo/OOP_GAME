CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude

LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

OBJECTS = main.o game.o game_window.o cell.o game_field.o \
          robot.o player_robot.o enemy_robot.o healer_robot.o renderer.o \
          area_attack_ability.o heal_ability.o \
          longrange_attack_ability.o teleport_ability.o \
          slowdown_status.o overload_status.o burn_status.o shield_status.o \
          sfml_input.o level_loader.o fixed_level_generator.o level_initializer.o \
          random_level_generator.o application.o level_provider_factory.o \
          save_manager.o log_config.o

game : $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDLIBS) -o $@

main.o : src/app/main.cpp include/app/application.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

game.o : src/game/game.cpp include/game/game.h include/logging/logger.h \
         include/logging/log_level.h include/graphics/game_window.h \
         include/game/game_field.h include/robots/player_robot.h \
         include/robots/enemy_robot.h include/robots/healer_robot.h \
         include/game/game_state.h include/abilities/ability_type.h \
         include/robots/robot.h include/statuses/status.h include/statuses/status_type.h \
         include/game/command.h include/levels/level_provider.h \
         include/levels/level_cycle.h include/levels/level_data.h \
         include/levels/level_initializer.h include/game/game_view.h \
         include/game/visual_event.h include/game/game_mode.h \
         include/save/save_data.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

game_window.o : src/graphics/game_window.cpp include/graphics/game_window.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

cell.o : src/game/cell.cpp include/game/cell.h include/statuses/status_type.h \
         include/statuses/cell_status.h include/levels/level_data.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

game_field.o : src/game/game_field.cpp include/game/game_field.h \
               include/game/cell.h include/robots/robot.h include/abilities/ability.h \
               include/statuses/status_type.h include/levels/level_data.h \
               include/statuses/cell_status.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

robot.o : src/robots/robot.cpp include/robots/robot.h include/abilities/ability.h \
          include/abilities/ability_type.h include/statuses/status.h \
          include/statuses/status_type.h include/abilities/area_attack_ability.h \
          include/abilities/heal_ability.h include/abilities/longrange_attack_ability.h \
          include/abilities/teleport_ability.h include/statuses/slowdown_status.h \
          include/statuses/overload_status.h include/statuses/burn_status.h \
          include/statuses/shield_status.h include/robots/robot_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

player_robot.o : src/robots/player_robot.cpp include/robots/player_robot.h \
                 include/robots/robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

enemy_robot.o : src/robots/enemy_robot.cpp include/robots/enemy_robot.h \
                include/robots/robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

healer_robot.o : src/robots/healer_robot.cpp include/robots/healer_robot.h \
                 include/robots/robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

renderer.o : src/graphics/renderer.cpp include/graphics/renderer.h \
             include/game/game_field.h include/graphics/game_window.h \
             include/game/game_state.h include/robots/robot.h \
             include/abilities/ability_type.h include/statuses/status_type.h \
             include/game/game_view.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

area_attack_ability.o : src/abilities/area_attack_ability.cpp \
                        include/abilities/area_attack_ability.h \
                        include/abilities/ability.h include/abilities/ability_constants.h \
                        include/robots/robot.h include/game/game_field.h \
                        include/statuses/status_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

heal_ability.o : src/abilities/heal_ability.cpp include/abilities/heal_ability.h \
                 include/abilities/ability.h include/abilities/ability_constants.h \
                 include/robots/robot.h include/statuses/status_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

longrange_attack_ability.o : src/abilities/longrange_attack_ability.cpp \
                              include/abilities/longrange_attack_ability.h \
                              include/abilities/ability.h include/abilities/ability_constants.h \
                              include/robots/robot.h include/game/game_field.h \
                              include/statuses/status_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

teleport_ability.o : src/abilities/teleport_ability.cpp \
                     include/abilities/teleport_ability.h \
                     include/abilities/ability.h include/abilities/ability_constants.h \
                     include/robots/robot.h include/game/game_field.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

slowdown_status.o : src/statuses/slowdown_status.cpp \
                    include/statuses/slowdown_status.h include/statuses/status.h \
                    include/statuses/status_type.h include/abilities/ability_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

overload_status.o : src/statuses/overload_status.cpp \
                    include/statuses/overload_status.h include/statuses/status.h \
                    include/statuses/status_type.h include/abilities/ability_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

burn_status.o : src/statuses/burn_status.cpp \
                include/statuses/burn_status.h include/statuses/status.h \
                include/statuses/status_type.h include/abilities/ability_type.h \
                include/robots/robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

shield_status.o : src/statuses/shield_status.cpp \
                  include/statuses/shield_status.h include/statuses/status.h \
                  include/statuses/status_type.h include/abilities/ability_type.h \
                  include/robots/robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

sfml_input.o : src/input/sfml_input.cpp include/input/sfml_input.h \
               include/input/input.h include/game/command.h \
               include/graphics/game_window.h include/abilities/ability_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

level_loader.o : src/levels/level_loader.cpp include/levels/level_loader.h \
                 include/levels/level_data.h include/levels/level_symbol.h \
                 include/robots/robot_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

fixed_level_generator.o : src/levels/fixed_level_generator.cpp include/levels/fixed_level_generator.h \
                          include/levels/level_data.h include/levels/level_loader.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

level_initializer.o : src/levels/level_initializer.cpp include/levels/level_initializer.h \
                      include/game/game_field.h include/levels/level_data.h \
                      include/robots/player_robot.h include/robots/enemy_robot.h \
                      include/robots/healer_robot.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

random_level_generator.o : src/levels/random_level_generator.cpp include/levels/random_level_generator.h \
                           include/levels/level_data.h include/levels/level_symbol.h \
                           include/statuses/cell_status.h include/statuses/status_type.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

application.o : src/app/application.cpp include/app/application.h \
                include/game/game.h include/graphics/game_window.h \
                include/input/sfml_input.h include/graphics/renderer.h \
                include/levels/level_provider_factory.h \
                include/app/application_state.h include/game/game_mode.h \
                include/game/game_loop.h include/levels/level_provider.h \
                include/save/save_manager.h include/save/save_data.h \
                include/logging/log_config.h include/logging/logger.h \
                include/logging/log_level.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

level_provider_factory.o : src/levels/level_provider_factory.cpp include/levels/level_provider_factory.h \
                           include/game/game_mode.h include/levels/level_provider.h \
                           include/levels/level_cycle.h include/game/game_loop.h \
                           include/logging/logger.h include/levels/fixed_level_generator.h \
                           include/levels/random_level_generator.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

save_manager.o : src/save/save_manager.cpp include/save/save_manager.h include/save/save_data.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

log_config.o : src/logging/log_config.cpp include/logging/log_config.h include/logging/log_level.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean :
	rm -f $(OBJECTS) game

.PHONY: clean