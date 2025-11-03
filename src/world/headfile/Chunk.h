//
// Created by leon on 25-10-29.
//

#ifndef CHUNK_H
#define CHUNK_H

#include "Block.h"
#include <glad/glad.h>
#include <vector>

// 前向声明
class ChunkMesher;
class World;

class Chunk {
public:
    static const int CHUNK_WIDTH = 16;
    static const int CHUNK_HEIGHT = 256;
    static const int CHUNK_DEPTH = 16;

    Chunk(int worldChunkX = 0, int worldChunkZ = 0);
    ~Chunk();

    BlockID GetBlock(int x, int y, int z,const World& world) const;
    void SetBlock(int x, int y, int z, BlockID id);

    void BuildMesh(const World& world);
    void Draw();
    bool SaveToFile(const std::string& directory) const;
    bool LoadFromFile(const std::string& directory);

    BlockID m_Blocks[CHUNK_WIDTH][CHUNK_HEIGHT][CHUNK_DEPTH];

    int m_WorldChunkX;
    int m_WorldChunkZ;

private:


    // Mesh 数据
    unsigned int m_VAO, m_VBO;
    int m_VertexCount;

    // 将 ChunkMesher 声明为友元，以便它可以访问 m_Blocks
    friend class ChunkMesher;
};

#endif //CHUNK_H
