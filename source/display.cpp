#include "display.hpp"

#include <raylib.h>

namespace display {
void init() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, NAME_OF_THE_WINDOW);
    SetTargetFPS(FPS);
}
}