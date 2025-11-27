#include "../headfile/Chunk.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <cstring> // for memset

Chunk::Chunk(int worldChunkX, int worldChunkZ)
    : m_WorldChunkX(worldChunkX), m_WorldChunkZ(worldChunkZ)
{
    // 初始化整个数组为 Air (0)
    // 这是一个很好的安全习惯，防止读取未初始化的内存
    std::memset(m_Blocks, 0, sizeof(m_Blocks));
}

Chunk::~Chunk() {
    // 现在不需要做任何事了，没有 OpenGL 资源要释放
}

BlockID Chunk::GetBlock(int x, int y, int z) const {
    // 简单的边界检查
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || z < 0 || z >= DEPTH) {
        return BlockID::Air;
    }
    return m_Blocks[x][y][z];
}

void Chunk::SetBlock(int x, int y, int z, BlockID id) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && z >= 0 && z < DEPTH) {
        m_Blocks[x][y][z] = id;
    }
}

// 序列化代码保持原样，因为它只处理二进制数据流
bool Chunk::SaveToFile(const std::string& directory) const {
    try {
        if (!std::filesystem::exists(directory)) {
            std::filesystem::create_directories(directory);
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Save Error: " << e.what() << std::endl;
        return false;
    }

    std::string filePath = directory + "/chunk_" +
                           std::to_string(m_WorldChunkX) + "_" +
                           std::to_string(m_WorldChunkZ) + ".dat";

    std::ofstream outFile(filePath, std::ios::binary);
    if (!outFile.is_open()) return false;

    outFile.write(reinterpret_cast<const char*>(m_Blocks), sizeof(m_Blocks));
    outFile.close();
    return true;
}

bool Chunk::LoadFromFile(const std::string& directory) {
    std::string filePath = directory + "/chunk_" +
                           std::to_string(m_WorldChunkX) + "_" +
                           std::to_string(m_WorldChunkZ) + ".dat";

    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile.is_open()) return false;

    inFile.read(reinterpret_cast<char*>(m_Blocks), sizeof(m_Blocks));
    inFile.close();
    return true;
}