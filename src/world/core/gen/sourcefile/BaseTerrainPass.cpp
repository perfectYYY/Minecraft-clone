//
// Created by leon on 25-11-26.
//
#include "../headfile/BaseTerrainPass.h"
#include <iostream>

BaseTerrainPass::BaseTerrainPass(int seed) {
    m_Noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    m_Noise.SetFrequency(0.01f); // 地形频率
    m_Noise.SetSeed(seed);       // 设置种子
    m_Noise.SetFractalType(FastNoiseLite::FractalType_FBm); // 分形布朗运动，让地形更有细节
    m_Noise.SetFractalOctaves(4);
}

void BaseTerrainPass::Process(ChunkGenerationContext& context) {
    Chunk& chunk = context.chunk;

    // 获取区块的世界坐标
    int chunkX = chunk.GetX();
    int chunkZ = chunk.GetZ();

    for (int x = 0; x < Chunk::WIDTH; ++x) {
        for (int z = 0; z < Chunk::DEPTH; ++z) {

            // 1. 计算绝对世界坐标
            int worldX = chunkX * Chunk::WIDTH + x;
            int worldZ = chunkZ * Chunk::DEPTH + z;

            // 2. 获取噪声值 (-1.0 到 1.0)
            float noiseVal = m_Noise.GetNoise((float)worldX, (float)worldZ);

            // 3. 映射到高度 (比如 60 到 90)
            // 这里的参数 (60, 90) 以后应该从 context.profile 里读取
            float minHeight = 60.0f;
            float maxHeight = 90.0f;
            int surfaceHeight = static_cast<int>(minHeight + (noiseVal + 1.0f) * 0.5f * (maxHeight - minHeight));

            // 4. 填充方块
            for (int y = 0; y <= surfaceHeight; ++y) {
                if (y == surfaceHeight) {
                    chunk.SetBlock(x, y, z, BlockID::Grass);
                } else if (y > surfaceHeight - 4) {
                    chunk.SetBlock(x, y, z, BlockID::Dirt);
                } else {
                    chunk.SetBlock(x, y, z, BlockID::Stone);
                }
            }

            // (可选) 以后这里可以把 surfaceHeight 写入 context 的 heightMap，供后续步骤种树使用
        }
    }
}