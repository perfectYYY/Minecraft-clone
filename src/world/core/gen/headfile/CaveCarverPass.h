//
// Created by leon on 25-11-26.
//

#ifndef CAVECARVERPASS_H
#define CAVECARVERPASS_H

#pragma once

#include "IGenerationPass.h"
#include "../../../../../ref/vendor/FastNoiseLite.h"

class CaveCarverPass : public IGenerationPass {
public:
    CaveCarverPass(int seed);

    virtual std::string GetName() const override { return "Cave Carver"; }
    virtual void Process(ChunkGenerationContext& context) override;

private:
    FastNoiseLite m_CaveNoise;
};

#endif //CAVECARVERPASS_H
