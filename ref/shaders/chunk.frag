#version 330 core
out vec4 FragColor;

in vec2 vTexCoord;
flat in float vTexLayer; // 接收来自顶点的、未插值的层索引

uniform sampler2DArray ourTextureArray;

void main()
{
    FragColor = texture(ourTextureArray, vec3(vTexCoord, vTexLayer));
}