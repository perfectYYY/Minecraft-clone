#include "../headfile/world.h"
#include <glm/gtc/matrix_transform.hpp>
#include "../core/headfile/ChunkMesher.h"
#include "../core/gen/headfile/BaseTerrainPass.h"
#include "../core/gen/headfile/VegetationPass.h"
#include "../core/gen/headfile/CaveCarverPass.h"
#include <cmath>
#include <iostream>

World::World() : m_RenderDistance(4), m_CurrentCameraChunkX(0), m_CurrentCameraChunkZ(0) {}

World::~World() {}

void World::InitWorld(int renderDistance, int seed) {
    m_RenderDistance = renderDistance;

    m_WorldProfile.seed = seed;
    m_WorldGenerator = std::make_unique<WorldGenerator>(m_WorldProfile);
    m_WorldGenerator->RegisterPass(std::make_unique<BaseTerrainPass>(seed));
    m_WorldGenerator->RegisterPass(std::make_unique<VegetationPass>(seed));
    m_WorldGenerator->RegisterPass(std::make_unique<CaveCarverPass>(seed));

}

void World::Update(const glm::vec3& cameraPos) {
    //  处理异步任务结果
    ProcessResults();

    int newCameraChunkX = static_cast<int>(floor(cameraPos.x / Chunk::WIDTH));
    int newCameraChunkZ = static_cast<int>(floor(cameraPos.z / Chunk::DEPTH));

    // 检查是否需要加载新区块
    if (newCameraChunkX != m_CurrentCameraChunkX || newCameraChunkZ != m_CurrentCameraChunkZ || m_LoadedChunks.empty()) {
        m_CurrentCameraChunkX = newCameraChunkX;
        m_CurrentCameraChunkZ = newCameraChunkZ;

        for (int x = m_CurrentCameraChunkX - m_RenderDistance; x <= m_CurrentCameraChunkX + m_RenderDistance; x++) {
            for (int z = m_CurrentCameraChunkZ - m_RenderDistance; z <= m_CurrentCameraChunkZ + m_RenderDistance; z++) {
                ChunkKey key{x, z};

                bool exists = false;
                {
                    std::lock_guard<std::mutex> lock(m_ChunkMutex);
                    exists = m_LoadedChunks.find(key) != m_LoadedChunks.end();
                }

                if (!exists && m_ChunksBeingGenerated.find(key) == m_ChunksBeingGenerated.end()) {
                    RequestChunkLoad(x, z);
                }
            }
        }

        std::lock_guard<std::mutex> lock(m_ChunkMutex);
        for (auto it = m_LoadedChunks.begin(); it != m_LoadedChunks.end(); ) {
            ChunkKey key = it->first;
            if (abs(key.x - m_CurrentCameraChunkX) > m_RenderDistance + 1 ||
                abs(key.z - m_CurrentCameraChunkZ) > m_RenderDistance + 1) {

                m_ChunkRenderers.erase(key);
                it = m_LoadedChunks.erase(it);
            } else {
                ++it;
            }
        }
    }
}


void World::RequestChunkLoad(int x, int z) {
    ChunkKey key{x, z};
    m_ChunksBeingGenerated.insert(key);

    // 提交任务到线程池
    m_ThreadPool.enqueue([this, x, z]() {
        auto chunk = std::make_shared<Chunk>(x, z);

        // 生成地形 (无需锁)
        m_WorldGenerator->GenerateChunk(*chunk, *this);


        {
            std::lock_guard<std::mutex> lock(m_ResultMutex);
            m_GenResults.push({x, z, chunk});
        }
    });
}


bool World::CanBuildMesh(int x, int z) const {
    int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0,-1}};
    for(auto& d : dirs) {
        ChunkKey neighborKey{x + d[0], z + d[1]};
        if (m_LoadedChunks.find(neighborKey) == m_LoadedChunks.end()) {
            return false;
        }
    }
    return true;
}

void World::RequestChunkMesh(int x, int z) {
    ChunkKey key{x, z};
    if (m_ChunksBeingMeshed.find(key) != m_ChunksBeingMeshed.end()) return;


    {
        std::lock_guard<std::mutex> lock(m_ChunkMutex);
        if (!CanBuildMesh(x, z)) return;
    }

    m_ChunksBeingMeshed.insert(key);


    m_ThreadPool.enqueue([this, x, z]() {

        auto mesh = std::make_shared<ChunkMesh>();

        std::shared_ptr<Chunk> chunkPtr;
        {
            std::lock_guard<std::mutex> lock(m_ChunkMutex);
            auto it = m_LoadedChunks.find({x, z});
            if (it != m_LoadedChunks.end()) chunkPtr = it->second;
        }

        if (chunkPtr) {
            // World::GetBlock 必须加锁
            ChunkMesher::BuildMesh(*chunkPtr, *mesh, *this);
        }


        {
            std::lock_guard<std::mutex> lock(m_ResultMutex);
            m_MeshResults.push({x, z, mesh});
        }
    });
}



void World::ProcessResults() {
    // 1. 处理生成完成的区块
    while (true) {
        GenerationResult res;
        {
            std::lock_guard<std::mutex> lock(m_ResultMutex);
            if (m_GenResults.empty()) break;
            res = m_GenResults.front();
            m_GenResults.pop();
        }

        // 加入 World
        {
            std::lock_guard<std::mutex> lock(m_ChunkMutex);
            m_LoadedChunks[{res.x, res.z}] = res.chunk;
        }
        m_ChunksBeingGenerated.erase({res.x, res.z});

        //检查自己和周围 4 个区块
        int checkList[5][2] = {{0,0}, {1,0}, {-1,0}, {0,1}, {0,-1}};
        for(auto& d : checkList) {
            int targetX = res.x + d[0];
            int targetZ = res.z + d[1];

            // 必须加锁读取 m_LoadedChunks
            std::lock_guard<std::mutex> lock(m_ChunkMutex);
            if (m_LoadedChunks.count({targetX, targetZ}) && CanBuildMesh(targetX, targetZ)) {

            }
        }

        RequestChunkMesh(res.x, res.z);
        RequestChunkMesh(res.x + 1, res.z);
        RequestChunkMesh(res.x - 1, res.z);
        RequestChunkMesh(res.x, res.z + 1);
        RequestChunkMesh(res.x, res.z - 1);
    }


    while (true) {
        MeshResult res;
        {
            std::lock_guard<std::mutex> lock(m_ResultMutex);
            if (m_MeshResults.empty()) break;
            res = m_MeshResults.front();
            m_MeshResults.pop();
        }

        m_ChunksBeingMeshed.erase({res.x, res.z});

        if (!res.mesh->IsEmpty()) {

            auto renderer = std::make_unique<ChunkRenderer>();
            renderer->Upload(*res.mesh);
            m_ChunkRenderers[{res.x, res.z}] = std::move(renderer);
        }
    }
}

void World::Draw(Shader& shader) {

    for (const auto& pair : m_ChunkRenderers) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(pair.first.x * Chunk::WIDTH, 0, pair.first.z * Chunk::DEPTH));
        shader.setMat4("model", model);
        pair.second->Draw();
    }
}

BlockID World::GetBlock(int x, int y, int z) const {
    if (y < 0 || y >= Chunk::HEIGHT) return BlockID::Air;

    std::lock_guard<std::mutex> lock(m_ChunkMutex);

    int chunkX = static_cast<int>(floor((float)x / Chunk::WIDTH));
    int chunkZ = static_cast<int>(floor((float)z / Chunk::DEPTH));

    ChunkKey key{chunkX, chunkZ};
    auto it = m_LoadedChunks.find(key);
    if (it != m_LoadedChunks.end()) {
        int localX = x % Chunk::WIDTH;
        int localZ = z % Chunk::DEPTH;
        if (localX < 0) localX += Chunk::WIDTH;
        if (localZ < 0) localZ += Chunk::DEPTH;
        return it->second->GetBlock(localX, y, localZ);
    }
    return BlockID::Air;
}

std::shared_ptr<Chunk> World::GetChunk(int chunkX, int chunkZ) const {
    std::lock_guard<std::mutex> lock(m_ChunkMutex);
    ChunkKey key{chunkX, chunkZ};
    auto it = m_LoadedChunks.find(key);
    if (it != m_LoadedChunks.end()) return it->second;
    return nullptr;
}