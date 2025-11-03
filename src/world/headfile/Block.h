//
// Created by leon on 25-10-29.
//

#ifndef BLOCK_H
#define BLOCK_H

#include <cstdint> // for uint8_t

// 我们将使用一个映射表来告诉我们 "Stone" 对应纹理数组的哪一层
// 0 = air, 1 = stone, 2 = dirt, ...
enum class BlockID : uint8_t {
    Air = 0,
    Stone = 1,
    Dirt = 2,
    Grass = 3
    // ...
};
#endif //BLOCK_H
