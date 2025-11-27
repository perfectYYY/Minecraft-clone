#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <map>
#include <memory>
#include <queue>
#include <mutex>
#include <set>
#include <glm/glm.hpp>

#include "../core/headfile/Chunk.h"
#include "../core/gen/headfile/WorldGenerator.h"
#include "../core/headfile/ChunkMesh.h"
#include "../graphics/headfile/ChunkRenderer.h"
#include "../../engine/core/headfile/ThreadPool.h" // 引入线程池
#include "../../engine/headfile/shader_load.h"

struct ChunkKey {
    int x;
    int z;
    bool operator<(const ChunkKey& other) const {
        if (x != other.x) return x < other.x;
        return z < other.z;
    }
    bool operator==(const ChunkKey& other) const {
        return x == other.x && z == other.z;
    }
};

// 定义任务结果类型
struct GenerationResult {
    int x, z;
    std::shared_ptr<Chunk> chunk;
};

struct MeshResult {
    int x, z;
    std::shared_ptr<ChunkMesh> mesh;
};

class World {
public:
    World();
    ~World();

    void InitWorld(int renderDistance, int seed);
    void Update(const glm::vec3& cameraPos);
    void Draw(Shader& shader);

    BlockID GetBlock(int x, int y, int z) const;
    std::shared_ptr<Chunk> GetChunk(int chunkX, int chunkZ) const;

private:
    // --- 核心数据 ---
    // 为了线程安全，我们需要锁
    mutable std::mutex m_ChunkMutex;
    std::map<ChunkKey, std::shared_ptr<Chunk>> m_LoadedChunks;

    // --- 渲染数据 ---
    // 渲染器只在主线程访问，不需要锁
    std::map<ChunkKey, std::unique_ptr<ChunkRenderer>> m_ChunkRenderers;

    // --- 异步系统 ---
    ThreadPool m_ThreadPool;

    // 结果队列 (工作线程写入，主线程读取)
    std::mutex m_ResultMutex;
    std::queue<GenerationResult> m_GenResults;
    std::queue<MeshResult> m_MeshResults;

    // 防止重复提交任务的集合
    std::set<ChunkKey> m_ChunksBeingGenerated;
    std::set<ChunkKey> m_ChunksBeingMeshed;

    // --- 生成管线 ---
    WorldProfile m_WorldProfile;
    std::unique_ptr<WorldGenerator> m_WorldGenerator;

    int m_RenderDistance;
    int m_CurrentCameraChunkX;
    int m_CurrentCameraChunkZ;

    void RequestChunkLoad(int x, int z);
    void RequestChunkMesh(int x, int z);

    void ProcessResults();


    bool CanBuildMesh(int x, int z) const;
};

#endif //WORLD_H