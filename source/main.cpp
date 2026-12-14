#include <raylib.h>

#include "camera.hpp"
#include "world.hpp"
#include "display.hpp"
#include "player.hpp"
#include "shaders.hpp"

int main() {
    display::init();

    DisableCursor();

    shaders::shader = new shaders::ShaderClass;

    // It lags a little ;)
    world::chunks.emplace_back(0, -1, 0);
    world::chunks.back().generate();
    world::chunks.emplace_back(-1, -1, 0);
    world::chunks.back().generate();
    world::chunks.emplace_back(0, -1, -1);
    world::chunks.back().generate();
    world::chunks.emplace_back(-1, -1, -1);
    world::chunks.back().generate();

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {

        // Moving

        if (namecamera::camera.shouldCursorBeUnlocked) namecamera::camera.shouldCursorBeUnlocked = false;
        else namecamera::camera.update(nameplayer::player);

        // Shaders

        shaders::shader->update();

        // Drawing

        BeginDrawing();

        ClearBackground(SKYBLUE);

        BeginMode3D(namecamera::camera.camera);

        for (const auto &chunkObject : world::chunks) chunkObject.draw();

        EndMode3D();

        DrawFPS(10, 10);

        EndDrawing();
    }

    delete shaders::shader;

    CloseWindow();

    return 0;
}