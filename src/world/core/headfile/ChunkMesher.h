#pragma once

#include "Chunk.h"
#include "ChunkMesh.h"

// 前向声明 (Forward Declaration)
// 我们只需要知道 World 存在，不需要包含它的整个头文件
class World;

class ChunkMesher {
public:
    // 这是一个纯静态工具类，不需要实例化
    ChunkMesher() = delete;

    /**
     * @brief 核心函数：输入区块和世界，输出网格数据
     * * @param chunk 当前要处理的区块 (读取数据)
     * @param mesh  输出的目标网格 (写入数据)
     * @param world 世界引用 (用于查询邻居区块的方块)
     */
    static void BuildMesh(const Chunk& chunk, ChunkMesh& mesh, const World& world);

private:
    // 辅助函数：检查方块是否是实体的 (决定是否需要渲染面)
    static bool IsBlockSolid(BlockID id);
};
