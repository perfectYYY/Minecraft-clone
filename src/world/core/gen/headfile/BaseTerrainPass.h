//
// Created by leon on 25-11-26.
//

#ifndef BASETERRAINPASS_H
#define BASETERRAINPASS_H

#pragma once

#include "IGenerationPass.h"
#include "../../../../../ref/vendor/FastNoiseLite.h" // 请根据你的实际路径调整

class BaseTerrainPass : public IGenerationPass {
public:
    BaseTerrainPass(int seed); // 构造函数接收种子

    virtual std::string GetName() const override { return "Base Terrain"; }
    virtual void Process(ChunkGenerationContext& context) override;

private:
    FastNoiseLite m_Noise; // 噪声生成器实例
};


#endif //BASETERRAINPASS_H
