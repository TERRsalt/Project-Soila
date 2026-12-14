#pragma once

#include <print>
#include <cmath>
#include <cstdint>

namespace chunk {
class Chunk {
    static constexpr int SIZE = 32;

    struct Coordinates {
        int x{}, y{}, z{};
        int realX{}, realY{}, realZ{};
        int realXMax{}, realYMax{}, realZMax{};

        Coordinates() = default;
        Coordinates(const int x, const int y, const int z):
            x(x), y(y), z(z),
            realX(x * SIZE), realY(y * SIZE), realZ(z * SIZE),
            realXMax(realX + SIZE), realYMax(realY + SIZE), realZMax(realZ + SIZE) {}
    };

    static int getTerrainHeight(const int x, const int z) {
        const auto floatX = static_cast<float>(x);
        const auto floatZ = static_cast<float>(z);
        const float height = std::sin(floatX * 0.12f) * 3.0f + std::cos(floatZ * 0.12f) * 3.0f + std::sin((floatX + floatZ) * 0.06f) * 2.0f;
        return static_cast<int>(std::floor(height)) - 9;
    }

public:
    Coordinates coordinates;

    std::uint8_t isBlockThere[SIZE][SIZE][SIZE] = {};

    Chunk(const int x, const int y, const int z) {
        coordinates = Coordinates(x, y, z);
    }

    void generate() {
        for (int localX = 0; localX < SIZE; localX++) {
            for (int localZ = 0; localZ < SIZE; localZ++) {
                const int terrainHeight = getTerrainHeight(coordinates.realX + localX, coordinates.realZ + localZ);

                for (int localY = 0; localY < SIZE; localY++) {
                    const int y = coordinates.realY + localY;
                    isBlockThere[localX][localY][localZ] = y < 0 && y <= terrainHeight ? 1 : 0;
                }
            }
        }
    }

    void draw() const;

    [[nodiscard]] bool isSolidAt(const int x, const int y, const int z) const {
        //todo // Remove this later
        if (x < coordinates.realX || x >= coordinates.realXMax
                || y < coordinates.realY || y >= coordinates.realYMax
                || z < coordinates.realZ || z >= coordinates.realZMax)
            return false;

        return isBlockThere[x - coordinates.realX][y - coordinates.realY][z - coordinates.realZ] != 0;
    }
};
}