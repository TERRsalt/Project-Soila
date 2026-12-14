#include "chunk.hpp"

#include <raylib.h>

#include "shaders.hpp"

namespace chunk {
void Chunk::draw() const {
    for (int x = coordinates.realX; x < coordinates.realXMax; x++) {
        for (int y = coordinates.realY; y < coordinates.realYMax; y++) {
            for (int z = coordinates.realZ; z < coordinates.realZMax; z++) {
                if (isBlockThere[x - coordinates.realX][y - coordinates.realY][z - coordinates.realZ] == 0) continue;

                const auto position = Vector3(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
                DrawModel(shaders::shader->cube, position, 1.0f, WHITE);
            }
        }
    }
}
}