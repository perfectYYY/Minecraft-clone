//
// Created by leon on 25-10-29.
//

#ifndef SHADER_LOAD_H
#define SHADER_LOAD_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void use();
    void setInt(const std::string &name, int value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;

};

#endif //SHADER_LOAD_H
