//
// Created by leon on 25-10-29.
//

#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

const float YAW         = -90.0f; // 初始偏航角，Y 轴旋转
const float PITCH       = 0.0f;   // 初始俯仰角，X 轴旋转
const float SPEED       = 5.0f;   // 摄像机移动速度
const float SENSITIVITY = 0.1f;   // 鼠标灵敏度
const float ZOOM        = 45.0f;  // 视野 (Field of View)

// 定义摄像机移动的可能方向
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,   // 添加 UP 移动
    DOWN  // 添加 DOWN 移动
};

class Camera {
    public:
        // 摄像机属性
        glm::vec3 Position;
        glm::vec3 Front;
        glm::vec3 Up;
        glm::vec3 Right;
        glm::vec3 WorldUp; // 世界坐标系中的上方向量 (通常是 (0, 1, 0))

        // 欧拉角
        float Yaw;
        float Pitch;

        // 摄像机选项
        float MovementSpeed;
        float MouseSensitivity;
        float Zoom; // FOV

        // 构造函数
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH);
        Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch);

        // 返回由欧拉角计算出的视图矩阵
        glm::mat4 GetViewMatrix();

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
