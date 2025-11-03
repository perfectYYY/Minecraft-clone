//
// Created by leon on 25-10-29.
//

#include "../headfile/Camera.h"
#include <iostream>

// 构造函数，带有向量参数
Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
{
    Position = position;
    WorldUp = up;
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
}

// 构造函数，带有标量参数
Camera::Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch)
    : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
{
    Position = glm::vec3(posX, posY, posZ);
    WorldUp = glm::vec3(upX, upY, upZ);
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
}

// 返回由欧拉角计算出的视图矩阵
glm::mat4 Camera::GetViewMatrix()
{
    // glm::lookAt(摄像机位置, 摄像机看向哪里, 世界坐标系中哪个方向是上方)
    return glm::lookAt(Position, Position + Front, Up);
}

// 根据从键盘输入系统接收到的方向处理输入
void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    float velocity = MovementSpeed * deltaTime;
    if (direction == FORWARD)
        Position += Front * velocity;
    if (direction == BACKWARD)
        Position -= Front * velocity;
    if (direction == LEFT)
        Position -= Right * velocity;
    if (direction == RIGHT)
        Position += Right * velocity;
    if (direction == UP)
        Position += WorldUp * velocity; // 直接向上移动
    if (direction == DOWN)
        Position -= WorldUp * velocity; // 直接向下移动

    // 可选：限制摄像机在 XZ 平面上移动，保持 Y 轴不变 (用于第一人称视角，防止上下飞)
    // 如果是飞行模式，则不需要这行
    // Position.y = 0.0f;
}

// 根据从鼠标输入系统接收到的偏移值处理输入
void Camera::UpdateMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw   += xoffset;
    Pitch += yoffset;

    // 确保俯仰角不会超出范围，这样屏幕就不会翻转
    if (constrainPitch)
    {
        if (Pitch > 89.0f)
            Pitch = 89.0f;
        if (Pitch < -89.0f)
            Pitch = -89.0f;
    }

    // 更新 Front, Right 和 Up 向量
    updateCameraVectors();
}

// 处理鼠标滚轮事件
void Camera::ProcessMouseScroll(float yoffset)
{
    Zoom -= (float)yoffset;
    if (Zoom < 1.0f)
        Zoom = 1.0f;
    if (Zoom > 45.0f)
        Zoom = 45.0f;
}

// 计算摄像机的 Front, Right 和 Up 向量
void Camera::updateCameraVectors()
{
    // 根据欧拉角计算新的 Front 向量
    glm::vec3 front;
    front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    front.y = sin(glm::radians(Pitch));
    front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    Front = glm::normalize(front);

    // 重新计算 Right 和 Up 向量
    Right = glm::normalize(glm::cross(Front, WorldUp));  // 向量叉积，得到 Right 向量
    Up    = glm::normalize(glm::cross(Right, Front));   // 向量叉积，得到 Up 向量
}