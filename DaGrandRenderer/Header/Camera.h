#ifndef DAGRANDRENDERER_CAMERA_H
#define DAGRANDRENDERER_CAMERA_H

#include <iostream>
#include <ostream>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include "Input.h"



class Camera
{
private:

    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 camPos;
    glm::vec3 camUp{};
    glm::vec3 camRight{};
    glm::vec3 camForward{};
    float camNear;
    float camFar;

    glm::mat4 viewMatrix{};
    glm::mat4 projMatrix{};

    float fov;
    float pitch;
    float yaw;
    float roll{};
    float lastMouseXpos{};
    float lastMouseYpos{};

    float camMoveSpeed = 5.0f;
    float camMouseSensitivity = 5.0f;

    int windowWidth;
    int windowHeight;
    bool bFirstFrame;

    Input* camInput;


public:
    explicit Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
                    glm::vec3 lookAtTarget = glm::vec3(0.0f, 0.0f, 0.0f),
                    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f),
                    glm::mat4 viewMatrix = glm::mat4(1.0f),
                    int windowWidth = 800,
                    int windowHeight = 600,
                    Input* camInput = new Input())
    : camPos(position), camNear(0.1f), camFar(100.0f),
      viewMatrix(viewMatrix), fov(45.0f), pitch(0.0f), yaw(-90.0f),
      windowWidth(windowWidth), windowHeight(windowHeight), bFirstFrame(false),
      camInput(camInput)
    {
        camForward = glm::normalize(lookAtTarget - position);
        camRight = glm::normalize(glm::cross(camForward, worldUp));
        camUp = glm::normalize(glm::cross(camRight, camForward));
        lastMouseXpos = windowWidth / 2.0f;
        lastMouseYpos = windowHeight / 2.0f;
    };


    [[nodiscard]] inline glm::mat4 GetViewMatrix() const
    {
        return glm::lookAt(camPos, camPos + camForward, camUp);
    }

    [[nodiscard]] inline glm::mat4 GetProjectionMatrix() const
    {
        return glm::perspective(glm::radians(fov), static_cast<float>(windowWidth) / static_cast<float>(windowHeight), camNear, camFar);
    }

    [[nodiscard]] inline Input* GetInput() const {
        return camInput;
    }

    inline void SetInput(Input* newInput) {
        if (newInput) {
            std::cerr << "Error: input passed in is null" << std::endl;
            return;
        }

        camInput = newInput;
    }

    void RotateCamera(const float mouseXPos, const float mouseYPos, const float deltaTime);
    void MoveCamera(const int inputKey, const float deltaTime);

};


#endif //DAGRANDRENDERER_CAMERA_H