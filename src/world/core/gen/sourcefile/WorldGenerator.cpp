//
// Created by leon on 25-11-26.
//
#include "../headfile/WorldGenerator.h" // 注意路径调整
#include <iostream>

WorldGenerator::WorldGenerator(const WorldProfile& profile)
    : m_Profile(profile)
{
}

void WorldGenerator::RegisterPass(std::unique_ptr<IGenerationPass> pass) {
    // std::cout << "Registered Pass: " << pass->GetName() << std::endl;
    m_Passes.push_back(std::move(pass));
}

void WorldGenerator::GenerateChunk(Chunk& chunk, const World& world) {
    // 1. 创建上下文 (打包数据)
    ChunkGenerationContext context(chunk, world, m_Profile);

    // 2. 按顺序运行所有 Pass
    for (const auto& pass : m_Passes) {
        pass->Process(context);
    }
}