//
// Created by leon on 25-10-29.
//

#include "../headfile/Camera.h"
#include <iostream>

//构造函数
Camera::Camera(const CameraConfig& config)
    : Position(config.Position),
      Front(glm::vec3(0.0f, 0.0f, -1.0f)),
      WorldUp(config.WorldUp),
      Yaw(config.Yaw),
      Pitch(config.Pitch),
      MovementSpeed(config.MovementSpeed),
      MouseSensitivity(config.MouseSensitivity),
      Zoom(config.Zoom)
{
    updateCameraVectors();
}


// 返回由欧拉角计算出的视图矩阵
glm::mat4 Camera::GetViewMatrix()const
{
    return glm::lookAt(Position, Position + Front, Up);
}

// 根据从键盘输入系统接收到的方向处理输入
void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    float velocity = MovementSpeed * deltaTime;
    if (direction == Camera_Movement::FORWARD)
        Position += Front * velocity;
    if (direction == Camera_Movement::BACKWARD)
        Position -= Front * velocity;
    if (direction == Camera_Movement::LEFT)
        Position -= Right * velocity;
    if (direction == Camera_Movement::RIGHT)
        Position += Right * velocity;
    if (direction == Camera_Movement::UP)
        Position += WorldUp * velocity;
    if (direction == Camera_Movement::DOWN)
        Position -= WorldUp * velocity;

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
    Right = glm::normalize(glm::cross(Front, WorldUp));
    Up    = glm::normalize(glm::cross(Right, Front));
}