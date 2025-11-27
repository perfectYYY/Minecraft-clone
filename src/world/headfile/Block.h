//
// Created by leon on 25-10-29.
//

#ifndef BLOCK_H
#define BLOCK_H

#include <cstdint>

enum class BlockID : uint8_t {
    Air = 0,
    Stone = 1,
    Dirt = 2,
    Grass = 3,
    OakLog = 4,
    OakLeaves = 5
    // ...
};
#endif //BLOCK_H
