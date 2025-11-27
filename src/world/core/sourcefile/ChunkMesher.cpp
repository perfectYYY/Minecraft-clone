// src/world/core/sourcefile/ChunkMesher.cpp

#include "../headfile/ChunkMesher.h"
#include "../../headfile/world.h"
#include <array>

// --- 1. 面部数据定义 ---
namespace {
    // Front Face (Z+)
    const float frontFace[] = {
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f
    };

    // Back Face (Z-)
    const float backFace[] = {
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f
    };

    // Top Face (Y+)
    const float topFace[] = {
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f
    };

    // Bottom Face (Y-)
    const float bottomFace[] = {
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f
    };

    // Left Face (X-)
    const float leftFace[] = {
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f
    };

    // Right Face (X+)
    const float rightFace[] = {
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f
    };

    int GetTextureLayer(BlockID block) {
        switch (block) {
            case BlockID::Stone: return 0;
            case BlockID::Dirt:  return 1;
            case BlockID::Grass: return 2;
            case BlockID::OakLog: return 3;
            case BlockID::OakLeaves: return 4;
            default: return 0;
        }
    }
}

bool ChunkMesher::IsBlockSolid(BlockID id) {
    return id != BlockID::Air && id != BlockID::OakLeaves;
}

float CalculateVertexAO(bool side1, bool side2, bool corner) {
    if (side1 && side2) return 3.0f;
    int blockedCount = (side1 ? 1 : 0) + (side2 ? 1 : 0) + (corner ? 1 : 0);
    switch (blockedCount) {
        case 0: return 15.0f;
        case 1: return 11.0f;
        case 2: return 7.0f;
        default: return 3.0f;
    }
}

// --- 核心构建逻辑 ---
void ChunkMesher::BuildMesh(const Chunk& chunk, ChunkMesh& mesh, const World& world) {
    mesh.Clear();

    auto GetWorldBlock = [&](int x, int y, int z) -> BlockID {
        if (x >= 0 && x < Chunk::WIDTH &&
            y >= 0 && y < Chunk::HEIGHT &&
            z >= 0 && z < Chunk::DEPTH) {
            return chunk.m_Blocks[x][y][z];
        }
        int neighborWorldX = chunk.GetX() * Chunk::WIDTH + x;
        int neighborWorldZ = chunk.GetZ() * Chunk::DEPTH + z;
        return world.GetBlock(neighborWorldX, y, neighborWorldZ);
    };

    auto IsOccupied = [&](int x, int y, int z) {
        BlockID b = GetWorldBlock(x, y, z);
        return b != BlockID::Air;
    };

    for (int x = 0; x < Chunk::WIDTH; ++x) {
        for (int y = 0; y < Chunk::HEIGHT; ++y) {
            for (int z = 0; z < Chunk::DEPTH; ++z) {

                BlockID currentBlock = chunk.m_Blocks[x][y][z];
                if (currentBlock == BlockID::Air) continue;

                float layer = static_cast<float>(GetTextureLayer(currentBlock));

                // ==========================================================
                // Top Face (Y+) -> 法线 (0, 1, 0)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x, y + 1, z))) {
                    bool b00 = IsOccupied(x-1, y+1, z-1); bool b10 = IsOccupied(x, y+1, z-1); bool b20 = IsOccupied(x+1, y+1, z-1);
                    bool b01 = IsOccupied(x-1, y+1, z  );                                     bool b21 = IsOccupied(x+1, y+1, z  );
                    bool b02 = IsOccupied(x-1, y+1, z+1); bool b12 = IsOccupied(x, y+1, z+1); bool b22 = IsOccupied(x+1, y+1, z+1);

                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aos[] = {aoTL, aoTR, aoBR, aoBR, aoBL, aoTL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            topFace[i*5]+x, topFace[i*5+1]+y, topFace[i*5+2]+z,
                            0.0f, 1.0f, 0.0f, // [PBR] 法线 Y+
                            topFace[i*5+3], topFace[i*5+4], layer, aos[i]
                        );
                    }
                }

                // ==========================================================
                // Bottom Face (Y-) -> 法线 (0, -1, 0)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x, y - 1, z))) {
                    bool b00 = IsOccupied(x-1, y-1, z-1); bool b10 = IsOccupied(x, y-1, z-1); bool b20 = IsOccupied(x+1, y-1, z-1);
                    bool b01 = IsOccupied(x-1, y-1, z  );                                     bool b21 = IsOccupied(x+1, y-1, z  );
                    bool b02 = IsOccupied(x-1, y-1, z+1); bool b12 = IsOccupied(x, y-1, z+1); bool b22 = IsOccupied(x+1, y-1, z+1);

                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aos[] = {aoBL, aoBR, aoTR, aoTR, aoTL, aoBL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            bottomFace[i*5]+x, bottomFace[i*5+1]+y, bottomFace[i*5+2]+z,
                            0.0f, -1.0f, 0.0f, // [PBR] 法线 Y-
                            bottomFace[i*5+3], bottomFace[i*5+4], layer, aos[i]
                        );
                    }
                }

                // ==========================================================
                // Front Face (Z+) -> 法线 (0, 0, 1)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x, y, z + 1))) {
                    bool b00 = IsOccupied(x-1, y-1, z+1); bool b10 = IsOccupied(x, y-1, z+1); bool b20 = IsOccupied(x+1, y-1, z+1);
                    bool b01 = IsOccupied(x-1, y,   z+1);                                     bool b21 = IsOccupied(x+1, y,   z+1);
                    bool b02 = IsOccupied(x-1, y+1, z+1); bool b12 = IsOccupied(x, y+1, z+1); bool b22 = IsOccupied(x+1, y+1, z+1);

                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aos[] = {aoBL, aoBR, aoTR, aoTR, aoTL, aoBL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            frontFace[i*5]+x, frontFace[i*5+1]+y, frontFace[i*5+2]+z,
                            0.0f, 0.0f, 1.0f, // [PBR] 法线 Z+
                            frontFace[i*5+3], frontFace[i*5+4], layer, aos[i]
                        );
                    }
                }

                // ==========================================================
                // Back Face (Z-) -> 法线 (0, 0, -1)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x, y, z - 1))) {
                    bool b00 = IsOccupied(x+1, y-1, z-1); bool b10 = IsOccupied(x, y-1, z-1); bool b20 = IsOccupied(x-1, y-1, z-1);
                    bool b01 = IsOccupied(x+1, y,   z-1);                                     bool b21 = IsOccupied(x-1, y,   z-1);
                    bool b02 = IsOccupied(x+1, y+1, z-1); bool b12 = IsOccupied(x, y+1, z-1); bool b22 = IsOccupied(x-1, y+1, z-1);

                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aos[] = {aoBL, aoBR, aoTR, aoTR, aoTL, aoBL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            backFace[i*5]+x, backFace[i*5+1]+y, backFace[i*5+2]+z,
                            0.0f, 0.0f, -1.0f, // [PBR] 法线 Z-
                            backFace[i*5+3], backFace[i*5+4], layer, aos[i]
                        );
                    }
                }

                // ==========================================================
                // Right Face (X+) -> 法线 (1, 0, 0)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x + 1, y, z))) {
                    bool b00 = IsOccupied(x+1, y-1, z+1); bool b10 = IsOccupied(x+1, y-1, z); bool b20 = IsOccupied(x+1, y-1, z-1);
                    bool b01 = IsOccupied(x+1, y,   z+1);                                     bool b21 = IsOccupied(x+1, y,   z-1);
                    bool b02 = IsOccupied(x+1, y+1, z+1); bool b12 = IsOccupied(x+1, y+1, z); bool b22 = IsOccupied(x+1, y+1, z-1);

                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aos[] = {aoBL, aoBR, aoTR, aoTR, aoTL, aoBL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            rightFace[i*5]+x, rightFace[i*5+1]+y, rightFace[i*5+2]+z,
                            1.0f, 0.0f, 0.0f, // [PBR] 法线 X+
                            rightFace[i*5+3], rightFace[i*5+4], layer, aos[i]
                        );
                    }
                }

                // ==========================================================
                // Left Face (X-) -> 法线 (-1, 0, 0)
                // ==========================================================
                if (!IsBlockSolid(GetWorldBlock(x - 1, y, z))) {
                    bool b00 = IsOccupied(x-1, y-1, z-1); bool b10 = IsOccupied(x-1, y-1, z); bool b20 = IsOccupied(x-1, y-1, z+1);
                    bool b01 = IsOccupied(x-1, y,   z-1);                                     bool b21 = IsOccupied(x-1, y,   z+1);
                    bool b02 = IsOccupied(x-1, y+1, z-1); bool b12 = IsOccupied(x-1, y+1, z); bool b22 = IsOccupied(x-1, y+1, z+1);

                    float aoBL = CalculateVertexAO(b01, b10, b00);
                    float aoBR = CalculateVertexAO(b21, b10, b20);
                    float aoTR = CalculateVertexAO(b21, b12, b22);
                    float aoTL = CalculateVertexAO(b01, b12, b02);
                    float aos[] = {aoBL, aoBR, aoTR, aoTR, aoTL, aoBL};

                    for (int i = 0; i < 6; ++i) {
                        mesh.AddVertex(
                            leftFace[i*5]+x, leftFace[i*5+1]+y, leftFace[i*5+2]+z,
                            -1.0f, 0.0f, 0.0f, // [PBR] 法线 X-
                            leftFace[i*5+3], leftFace[i*5+4], layer, aos[i]
                        );
                    }
                }
            }
        }
    }
}