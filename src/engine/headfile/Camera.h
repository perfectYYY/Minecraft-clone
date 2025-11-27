//
// Created by leon on 25-10-29.
//

#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

constexpr float YAW         = -90.0f; // 初始偏航角，Y 轴旋转
constexpr float PITCH       = 0.0f;   // 初始俯仰角，X 轴旋转
constexpr float ZOOM        = 45.0f;  // 视野
constexpr float SPEED       = 5.0f;   // 摄像机移动速度
constexpr float SENSITIVITY = 0.1f;   // 鼠标灵敏度


struct CameraConfig {
    glm::vec3 Position      = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 WorldUp       = glm::vec3(0.0f, 1.0f, 0.0f);
    float Yaw               = YAW;
    float Pitch             = PITCH;
    float MovementSpeed     = SPEED;
    float MouseSensitivity  = SENSITIVITY;
    float Zoom              = ZOOM;
};


// 定义摄像机移动方向
enum class Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class Camera {
    public:
        // 摄像机属性
        glm::vec3 Position;
        glm::vec3 Front;
        glm::vec3 Up;
        glm::vec3 Right;
        glm::vec3 WorldUp; // 世界坐标系中的上方向量

        // 欧拉角
        float Yaw;
        float Pitch;

        // 摄像机选项
        float MovementSpeed;
        float MouseSensitivity;
        float Zoom;

        // 构造函数
        explicit Camera(const CameraConfig& config);

        // 返回由欧拉角计算出的视图矩阵
        [[nodiscard]] glm::mat4 GetViewMatrix() const;

        // 根据从键盘输入系统接收到的方向处理输入
        void ProcessKeyboard(Camera_Movement direction, float deltaTime);

        // 根据从鼠标输入系统接收到的偏移值处理输入
        void UpdateMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

        // 处理鼠标滚轮事件
        void ProcessMouseScroll(float yoffset);

    private:
        // 计算摄像机的 Front, Right 和 Up 向量
        void updateCameraVectors();
};



#endif //CAMERA_H
