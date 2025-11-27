//
// Created by leon on 25-11-26.
//

#ifndef VEGETATIONPASS_H
#define VEGETATIONPASS_H


#pragma once

#include "IGenerationPass.h"
#include "../../../../../ref/vendor/FastNoiseLite.h"

class VegetationPass : public IGenerationPass {
public:
    VegetationPass(int seed);

    virtual std::string GetName() const override { return "Vegetation"; }
    virtual void Process(ChunkGenerationContext& context) override;

private:
    FastNoiseLite m_TreeNoise; // 专门用于决定树的位置的噪声
};


#endif //VEGETATIONPASS_H
