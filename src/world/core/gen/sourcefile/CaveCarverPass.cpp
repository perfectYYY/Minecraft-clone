//
// Created by leon on 25-11-26.
//
#include "../../gen/headfile/CaveCarverPass.h"
#include <iostream>

CaveCarverPass::CaveCarverPass(int seed) {
    // 使用 OpenSimplex2，这种噪声在 3D 空间中表现更好，更像真实的洞穴
    m_CaveNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_CaveNoise.SetFrequency(0.02f); // 频率越低，洞穴越大越宽
    m_CaveNoise.SetSeed(seed * 2);   // 避免和地形种子一样
    m_CaveNoise.SetFractalType(FastNoiseLite::FractalType_Ridged); // Ridged 模式会产生类似“裂缝”的效果
    m_CaveNoise.SetFractalOctaves(2);
}

void CaveCarverPass::Process(ChunkGenerationContext& context) {
    Chunk& chunk = context.chunk;
    int chunkX = chunk.GetX();
    int chunkZ = chunk.GetZ();

    // 优化：不需要遍历到 256 高度，通常洞穴只在地表以下
    // 假设海平面是 60，山峰是 90，我们只挖到 100 左右
    for (int x = 0; x < Chunk::WIDTH; ++x) {
        for (int z = 0; z < Chunk::DEPTH; ++z) {
            for (int y = 1; y < 100; ++y) { // 从 1 开始，保留基岩 (y=0)

                // 1. 获取世界坐标
                int worldX = chunkX * Chunk::WIDTH + x;
                int worldZ = chunkZ * Chunk::DEPTH + z;

                // 2. 获取 3D 噪声值
                float noiseVal = m_CaveNoise.GetNoise((float)worldX, (float)y, (float)worldZ);

                // 3. 阈值判断
                // 噪声值通常在 -1 到 1 之间。
                // 如果值非常大（比如 > 0.6），我们就挖掉它
                if (noiseVal > 0.6f) {
                    // 如果这里原本是石头或泥土，就挖成空气
                    // 不要挖掉基岩(y=0) 或者水(以后会有)
                    BlockID current = chunk.GetBlock(x, y, z);
                    if (current == BlockID::Stone || current == BlockID::Dirt || current == BlockID::Grass) {
                        chunk.SetBlock(x, y, z, BlockID::Air);
                    }
                }
            }
        }
    }
}