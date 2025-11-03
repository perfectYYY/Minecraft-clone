//
// Created by leon on 25-10-29.
//

#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <map>
#include <memory>

#include "Chunk.h"
#include "../../engine/headfile/shader_load.h"


struct ChunkKey {
    int x;
    int z;

    bool operator<(const ChunkKey& other) const {
        if (x != other.x) {
            return x < other.x;
        }
        return z < other.z;
    }
};

class World {
public:
    World();
    ~World();

    void InitWorld(int renderDistance); // 初始化世界，根据渲染距离生成初始区块
    void Update(const glm::vec3& cameraPos); // 假设未来会根据摄像机更新
    void Draw(Shader& shader); // 绘制所有加载的区块

    std::shared_ptr<Chunk> GetChunk(int chunkX, int chunkZ) const;

private:
    std::map<ChunkKey, std::shared_ptr<Chunk>> m_LoadedChunks;
    int m_RenderDistance; // 以区块为单位的渲染距离 (例如 3 表示 3x3 个区块)
    int m_CurrentCameraChunkX;
    int m_CurrentCameraChunkZ;
    std::string m_SaveDirectory;

    void CreateChunk(int chunkX, int chunkZ);
    void DeleteChunk(int chunkX, int chunkZ);
    void RebuildAllMeshes();
};



#endif //WORLD_H
