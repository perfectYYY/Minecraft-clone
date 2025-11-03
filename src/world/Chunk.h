//
// Created by leon on 25-10-29.
//

#ifndef CHUNK_H
#define CHUNK_H

#include "Block.h"
#include <glad/glad.h>
#include <vector>

// 前向声明，告诉 Chunk 类 ChunkMesher 存在
class ChunkMesher;

class Chunk {
public:
    static const int CHUNK_WIDTH = 16;
    static const int CHUNK_HEIGHT = 256;
    static const int CHUNK_DEPTH = 16;

    Chunk(int worldChunkX = 0, int worldChunkZ = 0);
    ~Chunk();

    BlockID GetBlock(int x, int y, int z) const;
    void SetBlock(int x, int y, int z, BlockID id);

    void BuildMesh(); // 调用 Mesher 来生成 VBO
    void Draw();      // 渲染这个 Chunk
    BlockID m_Blocks[CHUNK_WIDTH][CHUNK_HEIGHT][CHUNK_DEPTH];

    int m_WorldChunkX;
    int m_WorldChunkZ;

private:


    // Mesh 数据 (VAO, VBO 和顶点数量)
    unsigned int m_VAO, m_VBO;
    int m_VertexCount;

    // 将 ChunkMesher 声明为友元，以便它可以访问 m_Blocks
    friend class ChunkMesher;
};

#endif //CHUNK_H
