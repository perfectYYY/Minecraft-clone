#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal; // 新增法线
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in float aLayer;
layout (location = 4) in float aAO;

out vec3 FragPos;  // 世界坐标位置
out vec3 Normal;   // 法线
out vec2 TexCoord;
out float Layer;
out float AO;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    // 计算世界空间坐标
    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos = vec3(worldPos);

    // 传递法线 (因为只有位移，不需要 NormalMatrix 的逆转置)
    Normal = aNormal;

    gl_Position = projection * view * worldPos;
    TexCoord = aTexCoord;
    Layer = aLayer;
    AO = aAO;
}