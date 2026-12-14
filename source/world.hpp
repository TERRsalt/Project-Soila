#pragma once

#include <algorithm>
#include <vector>

#include "chunk.hpp"

namespace world {
inline std::vector<chunk::Chunk> chunks;

inline bool isBlockSolid(const int x, const int y, const int z) {
    return std::ranges::any_of(chunks, [&](const chunk::Chunk &c) { return c.isSolidAt(x, y, z); });
}
}