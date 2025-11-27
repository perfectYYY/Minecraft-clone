#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    TexCoords = aPos;

    // 关键技巧：移除 view 矩阵的位移部分
    // 这样无论玩家怎么走，天空盒永远看起来一样远（只随旋转变化）
    vec4 pos = projection * mat4(mat3(view)) * vec4(aPos, 1.0);

    // 深度技巧：让 z 总是等于 w
    // 透视除法后，z/w = 1.0，即深度缓冲的最大值
    gl_Position = pos.xyww;
}