//
// Created by leon on 25-10-29.
//

#include "../headfile/world.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

World::World() : m_RenderDistance(0),
                 m_CurrentCameraChunkX(0),
                 m_CurrentCameraChunkZ(0),
                 m_SaveDirectory("world_data")
{} // 默认渲染距离为0，在InitWorld中设置

World::~World() {
    std::cout << "World shutting down. Saving all " << m_LoadedChunks.size() << " loaded chunks..." << std::endl;
    for (auto const& [key, chunk] : m_LoadedChunks) {
        if (chunk) {
            chunk->SaveToFile(m_SaveDirectory);
        }
    }
    std::cout << "All loaded chunks saved." << std::endl;
}

void World::InitWorld(int renderDistance) {
    m_RenderDistance = renderDistance;

    for (int x = -m_RenderDistance; x <= m_RenderDistance; ++x) {
        for (int z = -m_RenderDistance; z <= m_RenderDistance; ++z) {
            CreateChunk(x, z);
        }
    }

    RebuildAllMeshes();
    std::cout << "World initialization complete!" << std::endl;
}

void World::Update(const glm::vec3& cameraPos) {
    int newCameraChunkX = static_cast<int>(floor(cameraPos.x / Chunk::CHUNK_WIDTH));
    int newCameraChunkZ = static_cast<int>(floor(cameraPos.z / Chunk::CHUNK_DEPTH));

    if (newCameraChunkX == m_CurrentCameraChunkX && newCameraChunkZ == m_CurrentCameraChunkZ) {
        return;
    }

    m_CurrentCameraChunkX = newCameraChunkX;
    m_CurrentCameraChunkZ = newCameraChunkZ;
    std::cout << "Camera moved to chunk: (" << m_CurrentCameraChunkX << ", " << m_CurrentCameraChunkZ << ")" << std::endl;

    // 阶段 1：加载新区块（只加载数据）
    bool chunksAdded = false;
    for (int x = -m_RenderDistance; x <= m_RenderDistance; ++x) {
        for (int z = -m_RenderDistance; z <= m_RenderDistance; ++z) {
            int targetChunkX = m_CurrentCameraChunkX + x;
            int targetChunkZ = m_CurrentCameraChunkZ + z;
            if (m_LoadedChunks.find({targetChunkX, targetChunkZ}) == m_LoadedChunks.end()) {
                CreateChunk(targetChunkX, targetChunkZ);
                chunksAdded = true;
            }
        }
    }

    // 阶段 2：卸载旧区块（保存并删除）
    std::vector<ChunkKey> chunksToDelete;
    for (auto const& [key, chunk] : m_LoadedChunks) {
        int dist_x = std::abs(key.x - m_CurrentCameraChunkX);
        int dist_z = std::abs(key.z - m_CurrentCameraChunkZ);
        if (dist_x > m_RenderDistance || dist_z > m_RenderDistance) {
            chunksToDelete.push_back(key);
        }
    }
    for (const auto& key : chunksToDelete) {
        DeleteChunk(key.x, key.z);
    }

    // 阶段 3：如果加载了新区块，则重建所有网格
    // （这是一个简单粗暴但有效的方法）
    // （优化：只重建新加载的区块 和 它们的邻居）
    if (chunksAdded || !chunksToDelete.empty()) {
        RebuildAllMeshes();
    }
}

void World::Draw(Shader& shader) {
    for (auto const& [key, chunk] : m_LoadedChunks) {
        if (chunk) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model,
                                   glm::vec3(key.x * Chunk::CHUNK_WIDTH, 0.0f,
                                             key.z * Chunk::CHUNK_DEPTH));
            shader.setMat4("model", model);
            chunk->Draw();
        }
    }
}

std::shared_ptr<Chunk> World::GetChunk(int chunkX, int chunkZ) const
{
    auto it = m_LoadedChunks.find({chunkX, chunkZ});
    if (it != m_LoadedChunks.end()) {
        return it->second;
    }
    return nullptr;
}


void World::CreateChunk(int chunkX, int chunkZ) {
    ChunkKey key = {chunkX, chunkZ};
    if (m_LoadedChunks.find(key) != m_LoadedChunks.end()) return;

    // 1. 创建 Chunk 对象 (这会调用构造函数，用噪声填充 m_Blocks)
    auto newChunk = std::make_shared<Chunk>(chunkX, chunkZ);

    // 2. 尝试从文件加载数据
    if (newChunk->LoadFromFile(m_SaveDirectory)) {
        // 加载成功！文件中的数据覆盖了噪声数据
         std::cout << "Loaded chunk from file at: (" << chunkX << ", " << chunkZ << ")" << std::endl;
    } else {
        // 加载失败 (文件不存在)，我们将使用构造函数中已生成的噪声数据
        std::cout << "Generated new chunk at: (" << chunkX << ", " << chunkZ << ")" << std::endl;
    }

    // 3. 将区块添加到 map 中
    m_LoadedChunks[key] = newChunk;
}


void World::RebuildAllMeshes() {
    std::cout << "Rebuilding all loaded chunk meshes..." << std::endl;
    for (auto const& [key, chunk] : m_LoadedChunks) {
        if (chunk) {
            chunk->BuildMesh(*this);
        }
    }
}



void World::DeleteChunk(int chunkX, int chunkZ) {
    auto it = m_LoadedChunks.find({chunkX, chunkZ});
    if (it != m_LoadedChunks.end()) {
        if (it->second) {
            // 关键：在删除之前，保存它的状态！
            it->second->SaveToFile(m_SaveDirectory);
            // std::cout << "Saved chunk (" << chunkX << ", " << chunkZ << ") before unloading." << std::endl;
        }
        // 从 map 中移除，shared_ptr 引用计数减一，自动调用析构
        m_LoadedChunks.erase(it);
    }
}
