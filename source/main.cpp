#include <raylib.h>

#include "camera.hpp"
#include "display.hpp"
#include "player.hpp"
#include "shaders.hpp"

int main() {
    display::init();

    DisableCursor();

    shaders::shader = new shaders::ShaderClass;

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

        for (int y = -16; y < 0; y++) {
            for (int x = -8; x < 8; x++) {
                for (int z = -8; z < 8; z++) {
                    const auto position = Vector3(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
                    DrawModel(shaders::shader->cube, position, 1.0f, WHITE);
                }
            }
        }

        EndMode3D();

        DrawFPS(10, 10);

        EndDrawing();
    }

    delete shaders::shader;

    CloseWindow();

    return 0;
}