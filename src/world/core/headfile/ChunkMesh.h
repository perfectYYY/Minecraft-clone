//
// Created by leon on 25-11-25.
//

#pragma once
#include <vector>

struct ChunkMesh {
    // 格式更新:
    // Pos(3) + Normal(3) + UV(2) + Layer(1) + AO(1) = 10 floats
    std::vector<float> vertices;

    void Clear() { vertices.clear(); }

    void AddVertex(float x, float y, float z,
                   float nx, float ny, float nz, // 新增：法线
                   float u, float v, float layer, float ao) {
        vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
        vertices.push_back(nx); vertices.push_back(ny); vertices.push_back(nz); // 写入法线
        vertices.push_back(u); vertices.push_back(v);
        vertices.push_back(layer);
        vertices.push_back(ao);
    }

    bool IsEmpty() const { return vertices.empty(); }
};