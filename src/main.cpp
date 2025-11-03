
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

// 包含我们自己创建的类
#include "engine/shader_load.h"
#include "engine/texture_array.h"
#include "engine/Camera.h"
#include "world/Chunk.h"
#include "world/world.h"

// --- 全局变量和函数声明 ---


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

// 输入处理函数声明
void processInput(GLFWwindow *window);

// 窗口尺寸
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

// 摄像机实例
// 将摄像机初始位置设置在 (8, 5, 18)
Camera camera(glm::vec3(8.0f, 5.0f, 18.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// 时间
float deltaTime = 0.0f; // 当前帧与上一帧的时间差
float lastFrame = 0.0f; // 上一帧的时间

// -----------------------------------------------------------------------------
// 主函数
// -----------------------------------------------------------------------------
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
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "My Voxel Engine", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // --- 3. 设置回调函数 ---
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // 告诉 GLFW 捕捉并隐藏鼠标光标
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // --- 4. 初始化 GLAD ---
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // --- 5. 配置 OpenGL 全局状态 ---
    glEnable(GL_DEPTH_TEST); // 启用深度测试

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;

    // --- 6. 加载着色器 ---
    Shader chunkShader("/Users/code/MineCraft/ref/shaders/chunk.vert", "/Users/code/MineCraft/ref/shaders/chunk.frag");

    // --- 7. 加载纹理数组 ---
    texture_array blockTextures(128, 128, 10);

    // 加载纹理，并记录它们的层索引
    int stoneLayer = blockTextures.LoadTextureLayer("/Users/code/MineCraft/ref/textures/stone.png");
    int dirtLayer = blockTextures.LoadTextureLayer("/Users/code/MineCraft/ref/textures/dirt.png");
    int grassLayer = blockTextures.LoadTextureLayer("/Users/code/MineCraft/ref/textures/grass.png");
    std::cout << "Loaded stone.png to layer: " << stoneLayer << std::endl;
    std::cout << "Loaded stone.png to layer: " << dirtLayer << std::endl;
    std::cout << "Loaded stone.png to layer: " << grassLayer << std::endl;

    // 激活着色器并设置一次纹理单元
    chunkShader.use();
    chunkShader.setInt("ourTextureArray", 0); // 告诉 GLSL 采样器使用 0 号纹理单元

    // --- 8. 创建世界 ---

    std::cout << "Initializing world..." << std::endl;
    World gameWorld;
    int renderDistance = 4;
    gameWorld.InitWorld(renderDistance);
    std::cout << "World initialization complete!" << std::endl;


    // --- 9. 渲染循环 ---
    while (!glfwWindowShouldClose(window))
    {
        // a. 计算时间差 (DeltaTime)
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // b. 处理输入
        processInput(window);

        // c. 渲染指令
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // 天空蓝
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // d. 激活着色器
        chunkShader.use();

        // e. 设置 MVP (Model-View-Projection) 矩阵
        // 投影 (Projection) 矩阵
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        chunkShader.setMat4("projection", projection);

        // 视图 (View) 矩阵
        glm::mat4 view = camera.GetViewMatrix();
        chunkShader.setMat4("view", view);

        // 模型 (Model) 矩阵
        // 这个区块在世界中的位置是 (0,0,0)
        glm::mat4 model = glm::mat4(1.0f);
        chunkShader.setMat4("model", model);

        // f. 绑定纹理数组
        blockTextures.Bind(0); // 绑定到 0 号纹理单元

        // g. 绘制区块
        gameWorld.Draw(chunkShader);

        // h. 交换缓冲区和事件轮询
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // --- 10. 清理 ---
    // (Chunk, Shader, TextureArray 的析构函数会自动清理 VBO/VAO/Program)
    glfwTerminate();
    return 0;
}

// -----------------------------------------------------------------------------
// 回调函数和输入处理的实现
// -----------------------------------------------------------------------------

// 处理键盘输入
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.ProcessKeyboard(UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWN, deltaTime);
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
    float yoffset = lastY - ypos; // Y 轴坐标从上到下

    lastX = xpos;
    lastY = ypos;

    camera.UpdateMouseMovement(xoffset, yoffset);
}

// 鼠标滚轮的回调
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}