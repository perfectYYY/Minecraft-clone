//
// Created by leon on 25-11-26.
//

#include "../headfile/VegetationPass.h"
#include <iostream>

VegetationPass::VegetationPass(int seed) {
    // 使用白噪声 (White Noise) 或高频 Perlin 来随机放置树木
    m_TreeNoise.SetNoiseType(FastNoiseLite::NoiseType_Value); // Value 噪声比较散乱，适合随机点
    m_TreeNoise.SetFrequency(0.5f); // 频率很高，代表变化很快
    m_TreeNoise.SetSeed(seed + 100); // 使用不同的种子，避免树都长在山上
}

void VegetationPass::Process(ChunkGenerationContext& context) {
    Chunk& chunk = context.chunk;
    int chunkX = chunk.GetX();
    int chunkZ = chunk.GetZ();

    // 遍历每一根柱子
    for (int x = 2; x < Chunk::WIDTH - 2; ++x) { // 简单 Hack: 避开边缘，防止树叶被切断
        for (int z = 2; z < Chunk::DEPTH - 2; ++z) {

            // 1. 决定这里要不要种树
            int worldX = chunkX * Chunk::WIDTH + x;
            int worldZ = chunkZ * Chunk::DEPTH + z;

            // 获取噪声值，如果是很高的值，就种树
            // 比如 > 0.8，大约 10% 的概率 (取决于噪声类型)
            float noiseVal = m_TreeNoise.GetNoise((float)worldX, (float)worldZ);

            if (noiseVal < 0.8f) continue; // 不种树，跳过

            // 2. 找到地面高度 (Raycast Down)
            int surfaceY = -1;
            for (int y = Chunk::HEIGHT - 1; y >= 0; --y) {
                if (chunk.GetBlock(x, y, z) != BlockID::Air) {
                    surfaceY = y;
                    break;
                }
            }

            // 3. 检查地面是不是草地 (不能种在水里或石头上)
            if (surfaceY > 0 && chunk.GetBlock(x, surfaceY, z) == BlockID::Grass) {
                // 开始种树！
                int treeHeight = 5; // 树干高度

                // A. 树干 (Log)
                for (int i = 1; i <= treeHeight; ++i) {
                    // 确保不越界
                    if (surfaceY + i < Chunk::HEIGHT) {
                        chunk.SetBlock(x, surfaceY + i, z, BlockID::OakLog);
                    }
                }

                // B. 树叶 (Leaves) - 简单的 3x3x3 树冠
                int crownBottom = surfaceY + treeHeight - 2;
                int crownTop = surfaceY + treeHeight + 1;

                for (int ly = crownBottom; ly <= crownTop; ++ly) {
                    for (int lx = x - 2; lx <= x + 2; ++lx) {
                        for (int lz = z - 2; lz <= z + 2; ++lz) {
                            // 简单的球形/菱形判断
                            int dist = abs(lx - x) + abs(lz - z) + abs(ly - (crownTop - 1));

                            // 只有当这里是空气时才放树叶 (不要替换掉树干)
                            if (dist <= 2) {
                                if (chunk.GetBlock(lx, ly, lz) == BlockID::Air) {
                                    chunk.SetBlock(lx, ly, lz, BlockID::OakLeaves);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}