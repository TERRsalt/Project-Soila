#pragma once

#include <raylib.h>

#include "player.hpp"

namespace namecamera {
class CameraClass {
    void setStartingProperties() {
        camera.position = Vector3(0.0f, 1.91f, 0.0f);
        camera.target = Vector3(0.0f, 1.91f, 1.0f);
        camera.up = Vector3(0.0f, 1.0f, 0.0f);
        camera.fovy = 60.0f;
        camera.projection = CAMERA_PERSPECTIVE;
    }

public:
    Camera3D camera = {};

    bool shouldCursorBeUnlocked = true;

    CameraClass() { setStartingProperties(); }

    void update(nameplayer::Player &player) {
        const Vector3 oldCameraPosition = camera.position;

        UpdateCamera(&camera, CAMERA_FIRST_PERSON);

        player.update(camera, oldCameraPosition);
    }
};

extern CameraClass camera;
}