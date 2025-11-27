#pragma once

#include "../../headfile/Block.h"
#include <vector>
#include <string>

// 常量定义
class Chunk {
public:
    static constexpr int WIDTH = 16;
    static constexpr int HEIGHT = 256;
    static constexpr int DEPTH = 16;

    //只负责初始化位置
    Chunk(int worldChunkX = 0, int worldChunkZ = 0);

    ~Chunk();


    BlockID GetBlock(int x, int y, int z) const;
    void SetBlock(int x, int y, int z, BlockID id);

    // Getters
    int GetX() const { return m_WorldChunkX; }
    int GetZ() const { return m_WorldChunkZ; }

    // 序列化接口
    bool SaveToFile(const std::string& directory) const;
    bool LoadFromFile(const std::string& directory);

private:
    BlockID m_Blocks[WIDTH][HEIGHT][DEPTH];

    int m_WorldChunkX;
    int m_WorldChunkZ;

    // --- 友元声明 ---
    // 允许 Mesher 和 Generator 直接访问 m_Blocks 以获得最高性能
    friend class ChunkMesher;
    friend class WorldGenerator; // 后面我们会写这个
    friend class IBiomeGenerator; // 以及这个
};