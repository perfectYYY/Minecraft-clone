//
// Created by leon on 25-11-27.
//

#ifndef CUBEMAP_H
#define CUBEMAP_H


#pragma once

#pragma once

#include <glad/glad.h>
#include <vector>
#include <string>
#include <iostream>
#include "stb_image.h"

class Cubemap {
public:
    unsigned int ID;

    Cubemap() {
        glGenTextures(1, &ID);
    }

    ~Cubemap() {
        glDeleteTextures(1, &ID);
    }

    // 加载 HDR 格式的 6 张纹理
    void Load(const std::vector<std::string>& faces) {
        glBindTexture(GL_TEXTURE_CUBE_MAP, ID);

        int width, height, nrChannels;
        for (unsigned int i = 0; i < faces.size(); i++) {
            // --- 关键修改 1: 使用 stbi_loadf 加载浮点数据 (HDR) ---
            float *data = stbi_loadf(faces[i].c_str(), &width, &height, &nrChannels, 0);

            if (data) {
                // --- 关键修改 2: 使用 GL_RGB16F 存储高动态范围颜色 ---
                // 内部格式: GL_RGB16F (显存中存浮点)
                // 数据类型: GL_FLOAT (传入的是 float 数组)
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                             0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, data
                );
                stbi_image_free(data);
            } else {
                std::cout << "Cubemap HDR texture failed to load at path: " << faces[i] << std::endl;
                stbi_image_free(data);
            }
        }

        // 设置纹理参数
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    }

    void Bind(int unit = 0) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_CUBE_MAP, ID);
    }
};

#endif //CUBEMAP_H
