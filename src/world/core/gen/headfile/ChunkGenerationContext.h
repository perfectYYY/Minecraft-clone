//
// Created by leon on 25-11-26.
//

#ifndef CHUNKGENERATIONCONTEXT_H
#define CHUNKGENERATIONCONTEXT_H


#pragma once

#include "../../headfile/Chunk.h"
#include "WorldProfile.h"

// 前向声明
class World;

struct ChunkGenerationContext {
    // 构造函数
    ChunkGenerationContext(Chunk& c, const World& w, const WorldProfile& p)
        : chunk(c), world(w), profile(p) {}

    // --- 核心数据 ---
    Chunk& chunk;                // [读/写] 我们正在生成的区块
    const World& world;          // [只读] 用于查询邻居 (比如生成树叶时跨区块)
    const WorldProfile& profile; // [只读] 世界的全局配置 (种子等)

    // --- 共享数据 (中间产物) ---
    // 以后可以在这里添加 heightMap 或 biomeMap
    // int heightMap[Chunk::WIDTH][Chunk::DEPTH];
};
#endif //CHUNKGENERATIONCONTEXT_H
