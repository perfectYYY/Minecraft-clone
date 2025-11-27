//
// Created by leon on 25-11-26.
//

#ifndef IGENERATIONPASS_H
#define IGENERATIONPASS_H

#pragma once

#include "ChunkGenerationContext.h"
#include <string>

class IGenerationPass {
public:
    virtual ~IGenerationPass() = default;

    // 获取名字 (用于调试，比如打印 "正在执行 CavePass...")
    virtual std::string GetName() const = 0;

    // 核心执行函数
    virtual void Process(ChunkGenerationContext& context) = 0;
};


#endif //IGENERATIONPASS_H
