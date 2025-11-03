//
// Created by leon on 25-10-29.
//

#ifndef TEXTURE_ARRAY_H
#define TEXTURE_ARRAY_H

#include <glad/glad.h>
#include <string>
#include <vector>


class texture_array {
public:
    unsigned int m_TextureID;

    // 构造函数：分配存储空间
    // textureSize 必须是你所有纹理的共同尺寸 (例如 32x32)
    // maxLayers 是你这个数组最多能装多少张纹理
    texture_array(int textureWidth, int textureHeight, int maxLayers, GLenum format = GL_RGBA);
    ~texture_array();

    // 将一个纹理文件加载到指定的层
    // 返回图层索引，如果失败则返回-1
    int LoadTextureLayer(const std::string& path);

    void Bind(unsigned int slot = 0) const;
    void Unbind() const;

private:
    int m_Width, m_Height, m_MaxLayers;
    int m_CurrentLayer; // 跟踪当前已经加载了多少层
};



#endif //TEXTURE_ARRAY_H
