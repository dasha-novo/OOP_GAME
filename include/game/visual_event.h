#ifndef GAME_VISUAL_EVENT_H_
#define GAME_VISUAL_EVENT_H_

enum class VisualEventType {
    kPlayerMovement,
    kAreaEffect,
    kLongrangeEffect,
    kSetDisplayMode
};

struct VisualEvent {
    VisualEventType type;

    int x = 0;
    int y = 0;

    int delta_x = 0;
    int delta_y = 0;

    int moved_cells = 0;
    int radius = 0;
    int option = 0;
};

#endif