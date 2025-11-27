//
// Created by leon on 25-11-25.
//


#pragma once

#include <glad/glad.h> // OpenGL 头文件
#include "../../core/headfile/ChunkMesh.h"


#ifndef CHUNKRENDERER_H
#define CHUNKRENDERER_H


class ChunkRenderer {
public:
    ChunkRenderer();
    ~ChunkRenderer();

    // 禁止拷贝 (防止两个对象管理同一个显存资源导致双重释放)
    ChunkRenderer(const ChunkRenderer&) = delete;
    ChunkRenderer& operator=(const ChunkRenderer&) = delete;

    /**
     * @brief 将网格数据上传到 GPU
     * @param mesh 包含顶点数据的网格对象
     */
    void Upload(const ChunkMesh& mesh);

    /**
     * @brief 执行绘制指令
     * * 注意：调用此函数前必须先绑定 Shader
     */
    void Draw() const;

    // 检查是否有数据可画
    bool HasData() const { return m_VertexCount > 0; }

private:
    // OpenGL 句柄
    GLuint m_VAO;
    GLuint m_VBO;
    GLsizei m_VertexCount;

    // 内部函数：释放 GL 资源
    void FreeResources();
};

#endif //CHUNKRENDERER_H
