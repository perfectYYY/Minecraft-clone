//
// Created by leon on 25-11-26.
//

#ifndef WORLDGENERATOR_H
#define WORLDGENERATOR_H


#pragma once

#include <vector>
#include <memory>
#include "WorldProfile.h"
#include "IGenerationPass.h"

class Chunk;
class World;

class WorldGenerator {
public:
    // 构造函数：需要世界档案
    WorldGenerator(const WorldProfile& profile);

    // 核心功能：生成一个区块
    void GenerateChunk(Chunk& chunk, const World& world);

    // 注册一个新的 Pass (比如 "挖洞", "种树")
    void RegisterPass(std::unique_ptr<IGenerationPass> pass);

private:
    WorldProfile m_Profile;
    std::vector<std::unique_ptr<IGenerationPass>> m_Passes;
};


#endif //WORLDGENERATOR_H
