#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in float aTexLayer; // 我们的新顶点属性：纹理层索引

// 这是一个 Chunk 的 Model 矩阵 (它在世界中的位置)
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 vTexCoord;
flat out float vTexLayer;// 它告诉 GL 不要对层索引进行插值

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vTexCoord = aTexCoord;
    vTexLayer = aTexLayer;
}