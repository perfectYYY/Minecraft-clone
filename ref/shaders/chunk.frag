#version 330 core
out vec4 FragColor;

in vec2 vTexCoord;
flat in float vTexLayer;

uniform sampler2DArray ourTextureArray;

void main()
{
    FragColor = texture(ourTextureArray, vec3(vTexCoord, vTexLayer));
}