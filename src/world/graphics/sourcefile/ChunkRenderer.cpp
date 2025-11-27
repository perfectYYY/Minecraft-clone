//
// Created by leon on 25-11-25.
//
#include "../headfile/ChunkRenderer.h"
#include <iostream>

ChunkRenderer::ChunkRenderer()
    : m_VAO(0), m_VBO(0), m_VertexCount(0)
{
}

ChunkRenderer::~ChunkRenderer() {
    FreeResources();
}

void ChunkRenderer::FreeResources() {
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
        m_VAO = 0;
    }
    if (m_VBO != 0) {
        glDeleteBuffers(1, &m_VBO);
        m_VBO = 0;
    }
    m_VertexCount = 0;
}

void ChunkRenderer::Upload(const ChunkMesh& mesh) {
    // 1. 如果网格为空，清理资源并返回
    if (mesh.IsEmpty()) {
        FreeResources();
        return;
    }

    // 2. 计算顶点数量
    // PBR 格式: Pos(3) + Normal(3) + UV(2) + Layer(1) + AO(1) = 10 floats per vertex
    m_VertexCount = static_cast<GLsizei>(mesh.vertices.size() / 10);

    // 3. 如果是第一次，创建 VAO/VBO
    if (m_VAO == 0) {
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
    }

    // 4. 绑定并上传数据
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);

    // --- 5. 设置顶点属性 (Layout) ---
    // Stride = 10 * float
    GLsizei stride = 10 * sizeof(float);

    // Attribute 0: Position (3 floats)
    // Offset: 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute 1: Normal (3 floats) [新增 PBR 支持]
    // Offset: 3 * float
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Attribute 2: TexCoord (2 floats)
    // Offset: 3 + 3 = 6 * float
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Attribute 3: Texture Layer (1 float)
    // Offset: 6 + 2 = 8 * float
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, stride, (void*)(8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    // Attribute 4: Ambient Occlusion / Light (1 float)
    // Offset: 8 + 1 = 9 * float
    glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, stride, (void*)(9 * sizeof(float)));
    glEnableVertexAttribArray(4);

    // 解绑
    glBindVertexArray(0);
}

void ChunkRenderer::Draw() const {
    if (m_VertexCount > 0 && m_VAO != 0) {
        glBindVertexArray(m_VAO);
        glDrawArrays(GL_TRIANGLES, 0, m_VertexCount);
        glBindVertexArray(0);
    }
}