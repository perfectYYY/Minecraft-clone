#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in float Layer;
in float AO;

uniform sampler2DArray ourTextureArray;
uniform vec3 viewPos;   // 摄像机位置
uniform vec3 lightDir;  // 太阳光方向 (指向光源)
uniform vec3 lightColor;// 太阳光颜色

const float PI = 3.14159265359;

// --- PBR 核心函数 (菲涅尔方程) ---
vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// --- 正态分布函数 (GGX) ---
float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness*roughness;
    float a2 = a*a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH*NdotH;

    float num = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return num / denom;
}

// --- 几何遮蔽函数 (Smith's Schlick-GGX) ---
float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r*r) / 8.0;

    float num   = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return num / denom;
}
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2  = GeometrySchlickGGX(NdotV, roughness);
    float ggx1  = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

void main()
{
    // 1. 获取材质属性
    vec4 albedoSample = texture(ourTextureArray, vec3(TexCoord, Layer));
    if(albedoSample.a < 0.1) discard;

    vec3 albedo = pow(albedoSample.rgb, vec3(2.2)); // Gamma 校正: 转到线性空间

    // --- 临时材质参数 ---
    // 以后这些会从贴图读取
    float metallic = 0.0;   // 0.0 = 非金属
    float roughness = 0.9;  // 0.9 = 很粗糙

    // 如果是 Layer 0 (Stone), 让它稍微光滑一点
    if (abs(Layer - 0.0) < 0.1) roughness = 0.6;

    // 2. 准备向量
    vec3 N = normalize(Normal);
    vec3 V = normalize(viewPos - FragPos);
    vec3 L = normalize(lightDir); // 假设 lightDir 指向光源
    vec3 H = normalize(V + L);

    // 3. 计算反射率 F0
    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallic);

    // 4. Cook-Torrance BRDF
    vec3 Lo = vec3(0.0);

    // --- 计算直接光照 (Directional Light) ---
    vec3 radiance = lightColor; // 太阳光强度

    // Cook-Torrance 分子
    float NDF = DistributionGGX(N, H, roughness);
    float G   = GeometrySmith(N, V, L, roughness);
    vec3 F    = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator    = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    // kS 是镜面反射比例，kD 是漫反射比例
    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - metallic;

    // NdotL
    float NdotL = max(dot(N, L), 0.0);

    // 最终的直接光照部分
    Lo += (kD * albedo / PI + specular) * radiance * NdotL;

    // 5. 环境光 (Ambient)
    // 这里使用 AO 数据
    float aoFactor = AO / 15.0; // 0.0 - 1.0
    vec3 ambient = vec3(0.03) * albedo * aoFactor; // 0.03 是基础环境光强度

    vec3 color = ambient + Lo;

    // 6. Gamma 校正回去 (线性 -> sRGB)
    color = color / (color + vec3(1.0)); // Tone Mapping (Reinhard)
    color = pow(color, vec3(1.0/2.2));

    FragColor = vec4(color, albedoSample.a);
}