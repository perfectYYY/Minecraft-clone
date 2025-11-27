//
// Created by leon on 25-10-29.
//

#ifndef SHADER_LOAD_H
#define SHADER_LOAD_H

#include <glad/glad.h>
#include <glm/glm.hpp> // 必须包含 glm
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
public:
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void use();

    // --- Uniform 工具函数 ---
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;

    // [新增] Vec3 支持
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setVec3(const std::string &name, float x, float y, float z) const;

    void setMat4(const std::string &name, const glm::mat4 &mat) const;
};

#endif //SHADER_LOAD_H