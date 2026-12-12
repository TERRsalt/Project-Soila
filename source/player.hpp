#pragma once

#include <raylib.h>

#include <cmath>

#include "gravity.hpp"

namespace nameplayer {
class Player {
    float height = 1.91;

    float velocityY = 0.0;
    bool onTheGround = false;

    static void translateCamera(Camera3D &camera, const Vector3 deltaCameraPosition) {
        camera.position.x += deltaCameraPosition.x;
        camera.position.y += deltaCameraPosition.y;
        camera.position.z += deltaCameraPosition.z;

        // Moves also the target to not have camera pointing in the same place
        camera.target.x += deltaCameraPosition.x;
        camera.target.y += deltaCameraPosition.y;
        camera.target.z += deltaCameraPosition.z;
    }

    bool tryToMove(Camera3D &camera, const Vector3 delta) const {
        translateCamera(camera, delta);
        if (!doesThePlayerCollidesWithTheBlocks(camera.position)) return true;

        translateCamera(camera, Vector3(-delta.x, -delta.y, -delta.z));
        return false;
    }

    void updateHorizontal(Camera3D &camera, const Vector3 oldPosition) const {
        const float deltaX = camera.position.x - oldPosition.x;
        const float deltaZ = camera.position.z - oldPosition.z;

        translateCamera(camera, Vector3(-deltaX, 0.0, -deltaZ));
        tryToMove(camera, Vector3(deltaX, 0.0, 0.0));
        tryToMove(camera, Vector3(0.0, 0.0, deltaZ));
    }

    void updateVertical(Camera3D &camera) {
        if (onTheGround && IsKeyDown(KEY_SPACE)) velocityY = 4.29f;

        velocityY -= gravity::SOILA * GetFrameTime();

        if (tryToMove(camera, Vector3(0.0f, velocityY * GetFrameTime(), 0.0f))) onTheGround = false;
        else {
            onTheGround = velocityY < 0.0f;
            velocityY = 0.0f;
        }
    }

    static bool isTheBlockSolid(const int x, const int y, const int z) {
        return y >= -16 && y < 0 && x >= -8 && x < 8 && z >= -8 && z < 8;
    }

public:
    [[nodiscard]] bool doesThePlayerCollidesWithTheBlocks(const Vector3 cameraPosition) const {
        const BoundingBox player = {
            .min = Vector3(cameraPosition.x - 0.25f, cameraPosition.y - height, cameraPosition.z - 0.25f),
            .max = Vector3(cameraPosition.x + 0.25f, cameraPosition.y, cameraPosition.z + 0.25f)
        };

        const int minX = static_cast<int>(std::floor(player.min.x + 0.5f));
        const int maxX = static_cast<int>(std::floor(player.max.x + 0.5f));
        const int minY = static_cast<int>(std::floor(player.min.y + 0.5f));
        const int maxY = static_cast<int>(std::floor(player.max.y + 0.5f));
        const int minZ = static_cast<int>(std::floor(player.min.z + 0.5f));
        const int maxZ = static_cast<int>(std::floor(player.max.z + 0.5f));

        for (int y = minY; y <= maxY; y++)
            for (int x = minX; x <= maxX; x++)
                for (int z = minZ; z <= maxZ; z++)
                    if (isTheBlockSolid(x, y, z)) return true;

        return false;
    }

    void update(Camera3D &camera, const Vector3 oldCameraPosition) {
        updateHorizontal(camera, oldCameraPosition);
        updateVertical(camera);
    }
};

extern Player player;
}