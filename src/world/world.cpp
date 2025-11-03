//
// Created by leon on 25-10-29.
//

#include "world.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

World::World() : m_RenderDistance(0) {} // 默认渲染距离为0，实际会在InitWorld中设置

World::~World() {
    // std::map 会自动销毁存储的 shared_ptr，从而析构 Chunk
    std::cout << "World destroyed. Total chunks: " << m_LoadedChunks.size() << std::endl;
}

void World::InitWorld(int renderDistance) {
    m_RenderDistance = renderDistance;

    // 生成一个 (2*renderDistance + 1) x (2*renderDistance + 1) 的区块网格
    // 摄像机默认在 (0,0) 的区块中心
    for (int x = -m_RenderDistance; x <= m_RenderDistance; ++x) {
        for (int z = -m_RenderDistance; z <= m_RenderDistance; ++z) {
            CreateChunk(x, z);
        }
    }
    std::cout << "Initial world generated with " << m_LoadedChunks.size() << " chunks." << std::endl;
}

void World::Update(const glm::vec3& cameraPos) {
    // 未来在这里实现根据摄像机位置动态加载/卸载区块的逻辑
    // 目前我们只生成一次，所以这个函数可以暂时留空或用于其他更新
}

void World::Draw(Shader& shader) {
    for (auto const& [key, chunk] : m_LoadedChunks) {
        if (chunk) { // 确保区块指针有效
            // 计算每个区块的模型矩阵
            glm::mat4 model = glm::mat4(1.0f);
            // 将区块平移到其在世界中的正确位置
            // 每个区块的中心是 (CHUNK_WIDTH/2, 0, CHUNK_DEPTH/2)
            // 所以 (chunkX * CHUNK_WIDTH) 和 (chunkZ * CHUNK_DEPTH) 是区块的左下角的世界坐标
            model = glm::translate(model,
                                   glm::vec3(key.x * Chunk::CHUNK_WIDTH, 0.0f,
                                             key.z * Chunk::CHUNK_DEPTH));
            shader.setMat4("model", model);
            chunk->Draw();
        }
    }
}

std::shared_ptr<Chunk> World::GetChunk(int chunkX, int chunkZ) {
    ChunkKey key = {chunkX, chunkZ};
    auto it = m_LoadedChunks.find(key);
    if (it != m_LoadedChunks.end()) {
        return it->second;
    }
    return nullptr; // 没有找到该区块
}

void World::CreateChunk(int chunkX, int chunkZ) {
    ChunkKey key = {chunkX, chunkZ};
    if (m_LoadedChunks.find(key) == m_LoadedChunks.end()) {
        std::cout << "Creating chunk at: (" << chunkX << ", " << chunkZ << ")" << std::endl;
        auto newChunk = std::make_shared<Chunk>(chunkX, chunkZ); // 调用新的 Chunk 构造函数
        newChunk->BuildMesh(); // 构建网格
        m_LoadedChunks[key] = newChunk;
    }
}