#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

#include "engine/headfile/shader_load.h"
#include "engine/headfile/texture_array.h"
#include "engine/headfile/Camera.h"

#include "world/headfile/world.h"
#include "world/graphics/headfile/SkyboxRenderer.h"

// --- 函数声明 ---
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);

// 窗口尺寸
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

// 摄像机实例
Camera camera(CameraConfig{});
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// 时间
float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main()
{
    // --- 1. 初始化 GLFW ---
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // --- 2. 创建窗口 ---
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Voxel Engine - Infinite Terrain", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // --- 3. 初始化 GLAD ---
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glEnable(GL_DEPTH_TEST);

    // --- 4. 资源加载 (Shader & Texture) ---
    Shader chunkShader("ref/shaders/chunk.vert", "ref/shaders/chunk.frag");
    texture_array blockTextures(128, 128, 10);

    // 加载纹理
    blockTextures.LoadTextureLayer("ref/textures/stone.png"); // layer 0
    blockTextures.LoadTextureLayer("ref/textures/dirt.png");  // layer 1
    blockTextures.LoadTextureLayer("ref/textures/grass.png"); // layer 2
    blockTextures.LoadTextureLayer("ref/textures/log.png");    // layer 3
    blockTextures.LoadTextureLayer("ref/textures/leaves.png");//layer 4

    chunkShader.use();
    chunkShader.setInt("ourTextureArray", 0);

    SkyboxRenderer skybox;

    skybox.Init("ref/textures/skybox/sky.hdr");


    //  世界初始化
    std::cout << "Initializing world..." << std::endl;
    World gameWorld;

    // 设置渲染距离
    int renderDistance = 6;

    // 初始化世界,传入视距和种子
    gameWorld.InitWorld(renderDistance, 19982);

    int bufferWidth, bufferHeight;
    glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
    glViewport(0, 0, bufferWidth, bufferHeight);

    std::cout << "World initialization complete" << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        // 时间计算
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // 输入处理
        processInput(window);

        // 1. 更新世界
        // 根据摄像机位置加载新区块、生成地形、构建网格
        // 并卸载远处的区块
        gameWorld.Update(camera.Position);

        glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        chunkShader.use();
        chunkShader.setVec3("viewPos", camera.Position);

        float time = (float)glfwGetTime();
        float lightX = sin(time * 0.5f);
        float lightY = abs(cos(time * 0.5f)) + 0.2f;
        chunkShader.setVec3("lightDir", glm::normalize(glm::vec3(lightX, lightY, 0.5f)));

        // 太阳光
        chunkShader.setVec3("lightColor", glm::vec3(2.0f, 2.0f, 2.0f));

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        chunkShader.setMat4("projection", projection);

        glm::mat4 view = camera.GetViewMatrix();
        chunkShader.setMat4("view", view);

        blockTextures.Bind(0);

        // 2. 绘制世界
        gameWorld.Draw(chunkShader);

        skybox.Draw(view, projection);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

// 处理键盘输入
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera_Movement::DOWN, deltaTime);
}

// 窗口大小调整的回调
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// 鼠标移动的回调
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.UpdateMouseMovement(xoffset, yoffset);
}

// 鼠标滚轮的回调
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}