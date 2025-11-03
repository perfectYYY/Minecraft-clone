//
// Created by leon on 25-10-29.
//

#include "../headfile/texture_array.h"
#include <iostream>
#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../headfile/stb_image.h"

// -----------------------------------------------------------------------------
// TEXTURE_ARRAY 类实现 (OpenGL 3.3 Core Profile 兼容版本)
// -----------------------------------------------------------------------------

texture_array::texture_array(int textureWidth, int textureHeight, int maxLayers, GLenum format)
    : m_Width(textureWidth), m_Height(textureHeight), m_MaxLayers(maxLayers), m_CurrentLayer(0)
{
    glGenTextures(1, &m_TextureID);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_TextureID);

    // --- OpenGL 3.3 兼容方式分配存储空间 (可变存储) ---
    // 使用 glTexImage3D 为所有层分配内存，但不填充数据 (data = NULL)
    // 注意这里我们只为 mipmap level 0 分配
    glTexImage3D(
        GL_TEXTURE_2D_ARRAY,
        0,                 // Mipmap level
        format,            // 内部格式 (例如 GL_RGBA8 或 GL_RGB8)
        m_Width,           // 纹理宽度
        m_Height,          // 纹理高度
        m_MaxLayers,       // 纹理深度（层数）
        0,                 // 边框 (必须为0)
        format,            // 数据格式 (与内部格式匹配)
        GL_UNSIGNED_BYTE,  // 数据类型
        NULL               // 初始数据为 NULL，只分配空间
    );

    // 设置纹理参数 (《我的世界》风格使用最近邻插值)
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // 可选：如果希望防止 Z 轴（层）环绕，可以设置 GL_TEXTURE_WRAP_R
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    // 解绑
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
}

texture_array::~texture_array() {
    glDeleteTextures(1, &m_TextureID);
}

int texture_array::LoadTextureLayer(const std::string& path) {
    if (m_CurrentLayer >= m_MaxLayers) {
        std::cout << "ERROR::TEXTURE_ARRAY::Reached maximum layer count." << std::endl;
        return -1;
    }

    int width, height, nrChannels;
    // stbi_set_flip_vertically_on_load(true); // 请注意：这个在 OpenGL 中通常不需要，因为纹理坐标是从底部开始
                                            // 但对于某些库可能有用。如果你发现纹理上下颠倒，可以尝试注释掉它。
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);

    if (data) {
        if (width != m_Width || height != m_Height) {
            std::cout << "ERROR::TEXTURE_ARRAY::Texture " << path << " has wrong dimensions ("
                      << width << "x" << height << "). Expected " << m_Width << "x" << m_Height << std::endl;
            stbi_image_free(data);
            return -1;
        }

        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        // 内部格式推荐使用 GL_RGBA8 / GL_RGB8，这样更明确
        GLenum internalFormat = (nrChannels == 4) ? GL_RGBA8 : GL_RGB8;

        glBindTexture(GL_TEXTURE_2D_ARRAY, m_TextureID); // 绑定纹理

        // --- 使用 glTexSubImage3D 上传数据到指定的层 ---
        glTexSubImage3D(
            GL_TEXTURE_2D_ARRAY,
            0,                 // Mipmap level
            0, 0, m_CurrentLayer, // xoffset, yoffset, zoffset (layer index)
            m_Width, m_Height, 1, // width, height, depth (只更新 1 层)
            format,            // 外部数据格式
            GL_UNSIGNED_BYTE,  // 外部数据类型
            data               // 图像数据
        );

        stbi_image_free(data);

        int layerIndex = m_CurrentLayer;
        m_CurrentLayer++; // 移动到下一个空闲层

        glBindTexture(GL_TEXTURE_2D_ARRAY, 0); // 解绑纹理
        return layerIndex;

    } else {
        std::cout << "ERROR::TEXTURE_ARRAY::Failed to load texture at path: " << path << std::endl;
        // 如果 stbi_load 失败，它会返回 NULL，并且不需要 stbi_image_free
        return -1;
    }
}

void texture_array::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_TextureID);
}

void texture_array::Unbind() const {
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
}