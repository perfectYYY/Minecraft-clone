//
// Created by leon on 25-10-29.
//

#include "../headfile/Chunk.h"
#include <iostream>
#include <map>
#include <glm/glm.hpp>
#include <fstream>
#include <string>
#include <filesystem>
#include "../../ref/vendor/FastNoiseLite.h"
#include "../headfile/world.h"

// --- 方块面部数据 ---
// 定义一个方块 6 个面的顶点数据 (pos, uv)
// 在此基础上添加 layer index
// 5 个 float: 3 pos, 2 uv
float frontFace[6 * 5] = {
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f
};

float backFace[6 * 5] = {
    -0.5f, -0.5f,  -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  -0.5f,  0.0f, 0.0f
};


float topFace[6 * 5] = {
    -0.5f, 0.5f,  0.5f,  0.0f, 0.0f,
    0.5f, 0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f,  -0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  -0.5f,  0.0f, 1.0f,
    -0.5f, 0.5f,  0.5f,  0.0f, 0.0f
};

float bottomFace[6 * 5] = {
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  -0.5f,  -0.5f,  1.0f, 1.0f,
    0.5f,  -0.5f,  -0.5f,  1.0f, 1.0f,
    -0.5f,  -0.5f,  -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f
};

float leftFace[6 * 5] = {
    -0.5f, -0.5f,  -0.5f,  0.0f, 0.0f,
     -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  -0.5f,  0.0f, 0.0f
};

float rightFace[6 * 5] = {
    0.5f, -0.5f,  -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  -0.5f,  0.0f, 1.0f,
    0.5f, -0.5f,  -0.5f,  0.0f, 0.0f
};




// 映射：哪个方块 ID 对应纹理数组的哪一层
// (这应该在一个更好的地方管理，但现在先放这里)
std::map<BlockID, int> g_TextureLayerMap = {
    { BlockID::Stone, 0 } ,
     { BlockID::Dirt, 1 },
    { BlockID::Grass, 2 }, // 假设 Grass_Top 是第 2 层
};


Chunk::Chunk(int worldChunkX, int worldChunkZ)
    : m_VAO(0), m_VBO(0), m_VertexCount(0),
      m_WorldChunkX(worldChunkX), m_WorldChunkZ(worldChunkZ) {

    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    noise.SetFrequency(0.01f); // 噪声频率
    noise.SetSeed(19982);

    for (int x = 0; x < CHUNK_WIDTH; ++x) {
        for (int z = 0; z < CHUNK_DEPTH; ++z) {
            // 计算世界坐标
            int worldX = m_WorldChunkX * CHUNK_WIDTH + x;
            int worldZ = m_WorldChunkZ * CHUNK_DEPTH + z;

            // 获取噪声值 (-1.0 到 1.0)
            float noiseValue = noise.GetNoise(static_cast<float>(worldX), static_cast<float>(worldZ));

            // 将噪声值映射到地形高度
            // 假设我们想要地形在 60 到 90 之间
            float minHeight = 60.0f;
            float maxHeight = 90.0f;
            float heightRange = maxHeight - minHeight;

            // 将 -1 到 1 的噪声值映射到 minHeight 到 maxHeight 之间
            int surfaceHeight = static_cast<int>(minHeight + (noiseValue + 1.0f) * 0.5f * heightRange);

            // 确保高度在区块高度范围内
            surfaceHeight = glm::clamp(surfaceHeight, 1, CHUNK_HEIGHT - 1);

            // 填充方块
            for (int y = 0; y < CHUNK_HEIGHT; ++y) {
                if (y < surfaceHeight - 3) { // 表面以下 3 格是石头
                    SetBlock(x, y, z, BlockID::Stone);
                } else if (y < surfaceHeight) { // 表面以下是泥土
                    SetBlock(x, y, z, BlockID::Dirt);
                } else if (y == surfaceHeight) { // 表面是草方块
                    SetBlock(x, y, z, BlockID::Grass);
                } else {
                    SetBlock(x, y, z, BlockID::Air);
                }
            }
        }
    }
}

Chunk::~Chunk() {
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
        glDeleteBuffers(1, &m_VBO);
    }
}

BlockID Chunk::GetBlock(int x, int y, int z, const World& world) const {
    if (x >= 0 && x < CHUNK_WIDTH && y >= 0 && y < CHUNK_HEIGHT && z >= 0 && z < CHUNK_DEPTH) {
        return m_Blocks[x][y][z];
    }
    int targetChunkX = m_WorldChunkX;
    int targetChunkZ = m_WorldChunkZ;
    int localX = x;
    int localZ = z;

    if (x < 0) { targetChunkX--; localX += CHUNK_WIDTH; }
    else if (x >= CHUNK_WIDTH) { targetChunkX++; localX -= CHUNK_WIDTH; }

    if (z < 0) { targetChunkZ--; localZ += CHUNK_DEPTH; }
    else if (z >= CHUNK_DEPTH) { targetChunkZ++; localZ -= CHUNK_DEPTH; }

    if (y < 0 || y >= CHUNK_HEIGHT) {
        return BlockID::Air; // 世界顶部和底部之外都是空气
    }

    // 4. 使用“对讲机”(world) 查询邻居
    std::shared_ptr<Chunk> neighbor = world.GetChunk(targetChunkX, targetChunkZ);

    if (neighbor) {
        // 5. 如果邻居已加载，返回邻居的数据
        return neighbor->m_Blocks[localX][y][localZ];
    } else {
        // 6. 如果邻居未加载，只能假设它是空气
        return BlockID::Air;
    }

}

void Chunk::SetBlock(int x, int y, int z, BlockID id) {
    if (x < 0 || x >= CHUNK_WIDTH || y < 0 || y >= CHUNK_HEIGHT || z < 0 || z >= CHUNK_DEPTH) {
        return;
    }
    m_Blocks[x][y][z] = id;
}

// 帮助函数：检查一个方块是否是“固体”
bool IsBlockSolid(BlockID id) {
    return id != BlockID::Air; // 目前，所有非空气方块都是固体
}


void Chunk::BuildMesh(const World& world) {
    // 动态的顶点列表 (pos, uv, layer) - 6 floats
    std::vector<float> meshVertices;

    for (int y = 0; y < CHUNK_HEIGHT; ++y) {
        for (int x = 0; x < CHUNK_WIDTH; ++x) {
            for (int z = 0; z < CHUNK_DEPTH; ++z) {

                BlockID currentBlock = GetBlock(x, y, z,world);
                if (!IsBlockSolid(currentBlock)) {
                    continue; // 这是空气方块，跳过
                }

                // 拿到这个方块的纹理层索引
                float layerIndex = (float)g_TextureLayerMap[currentBlock];

                // 检查 6 个邻居

                // 顶面 (Y+)
                if (!IsBlockSolid(GetBlock(x, y + 1, z,world))) {
                    for (int i = 0; i < 6; ++i) {
                        meshVertices.push_back(topFace[i * 5 + 0] + x); // X pos
                        meshVertices.push_back(topFace[i * 5 + 1] + y); // Y pos
                        meshVertices.push_back(topFace[i * 5 + 2] + z); // Z pos
                        meshVertices.push_back(topFace[i * 5 + 3]);     // U
                        meshVertices.push_back(topFace[i * 5 + 4]);     // V
                        meshVertices.push_back(layerIndex);             // Layer
                    }
                }

                // 底面 (Y-)
                if (!IsBlockSolid(GetBlock(x, y - 1, z,world)))
                {
                    for (int i = 0; i < 6; ++i)
                    {
                        meshVertices.push_back(bottomFace[i * 5 + 0] + x);
                        meshVertices.push_back(bottomFace[i * 5 + 1] + y);
                        meshVertices.push_back(bottomFace[i * 5 + 2] + z);
                        meshVertices.push_back(bottomFace[i * 5 + 3]);
                        meshVertices.push_back(bottomFace[i * 5 + 4]);
                        meshVertices.push_back(layerIndex);
                    }
                }

                // 正面 (Z+)
                if (!IsBlockSolid(GetBlock(x, y, z + 1,world))) {
                    for (int i = 0; i < 6; ++i) {
                        meshVertices.push_back(frontFace[i * 5 + 0] + x);
                        meshVertices.push_back(frontFace[i * 5 + 1] + y);
                        meshVertices.push_back(frontFace[i * 5 + 2] + z);
                        meshVertices.push_back(frontFace[i * 5 + 3]);
                        meshVertices.push_back(frontFace[i * 5 + 4]);
                        meshVertices.push_back(layerIndex);
                    }
                }


                if (!IsBlockSolid(GetBlock(x, y, z - 1,world)))
                {
                    for (int i = 0; i < 6; ++i)
                    {
                        meshVertices.push_back(backFace[i * 5 + 0] + x);
                        meshVertices.push_back(backFace[i * 5 + 1] + y);
                        meshVertices.push_back(backFace[i * 5 + 2] + z);
                        meshVertices.push_back(backFace[i * 5 + 3]);
                        meshVertices.push_back(backFace[i * 5 + 4]);
                        meshVertices.push_back(layerIndex);
                    }
                }

                if (!IsBlockSolid(GetBlock(x+1, y, z,world)))
                {
                    for (int i = 0; i < 6; ++i)
                    {
                        meshVertices.push_back(rightFace[i * 5 + 0] + x);
                        meshVertices.push_back(rightFace[i * 5 + 1] + y);
                        meshVertices.push_back(rightFace[i * 5 + 2] + z);
                        meshVertices.push_back(rightFace[i * 5 + 3]);
                        meshVertices.push_back(rightFace[i * 5 + 4]);
                        meshVertices.push_back(layerIndex);

                    }
                }

                if (!IsBlockSolid(GetBlock(x-1, y, z,world)))
                {
                    for (int i = 0; i < 6; ++i)
                    {
                        meshVertices.push_back(leftFace[i * 5 + 0] + x);
                        meshVertices.push_back(leftFace[i * 5 + 1] + y);
                        meshVertices.push_back(leftFace[i * 5 + 2] + z);
                        meshVertices.push_back(leftFace[i * 5 + 3]);
                        meshVertices.push_back(leftFace[i * 5 + 4]);
                        meshVertices.push_back(layerIndex);
                    }
                }
            }
        }
    }

    m_VertexCount = meshVertices.size() / 6;

    // --- 上传 VBO 和 VAO ---
    if (m_VAO == 0) { // 第一次创建
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
    }

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    // 上传所有顶点数据
    glBufferData(GL_ARRAY_BUFFER, meshVertices.size() * sizeof(float), meshVertices.data(), GL_STATIC_DRAW);

    // 1. 位置 (layout = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 2. UV (layout = 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // 3. 纹理层 (layout = 2)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

void Chunk::Draw() {
    if (m_VAO == 0 || m_VertexCount == 0) return;
    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES, 0, m_VertexCount);
}


bool Chunk::SaveToFile(const std::string& directory) const {
    // 确保保存目录存在 (需要 C++17 和 <filesystem>)
    try {
        if (!std::filesystem::exists(directory)) {
            std::filesystem::create_directories(directory);
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "ERROR::FILESYSTEM::CREATE_DIR_FAILED: " << e.what() << std::endl;
        return false;
    }

    std::string filePath = directory + "/chunk_" +
                           std::to_string(m_WorldChunkX) + "_" +
                           std::to_string(m_WorldChunkZ) + ".dat";

    // 以二进制模式打开文件用于写入
    std::ofstream outFile(filePath, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "ERROR::CHUNK::SAVE_FAILED: Could not open file for saving: " << filePath << std::endl;
        return false;
    }

    // 直接将 m_Blocks 数组的内存内容写入文件
    outFile.write(reinterpret_cast<const char*>(m_Blocks), sizeof(m_Blocks));
    outFile.close();

    // std::cout << "Chunk saved: " << filePath << std::endl;
    return true;
}



bool Chunk::LoadFromFile(const std::string& directory) {
    std::string filePath = directory + "/chunk_" +
                           std::to_string(m_WorldChunkX) + "_" +
                           std::to_string(m_WorldChunkZ) + ".dat";

    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile.is_open()) {
        // 文件不存在，这不是一个错误，意味着这是一个新区块
        return false;
    }

    // 从文件读取数据，直接覆盖 m_Blocks 数组的内存
    inFile.read(reinterpret_cast<char*>(m_Blocks), sizeof(m_Blocks));
    inFile.close();

    // std::cout << "Chunk loaded from file: " << filePath << std::endl;
    return true;
}

