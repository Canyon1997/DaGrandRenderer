//
// Created by canyo on 11/22/2026.
//

#ifndef DAGRANDRENDERER_CAMERA_H
#define DAGRANDRENDERER_CAMERA_H

#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>


class Camera
{
private:

    glm::vec3 pos;
    glm::vec3 camUp{};
    glm::vec3 camRight{};
    glm::vec3 camForward{};
    float camNear;
    float camFar;

    glm::mat4 viewMatrix{};
    glm::mat4 projMatrix{};

    float fov{};
    float pitch;
    float yaw;
    float roll{};
    float lastMouseXpos{};
    float lastMouseYpos{};


    int windowWidth;
    int windowHeight;
    bool bFirstFrame;


public:
    Camera(glm::vec3 position, glm::vec3 worldOrigin, glm::vec3 worldUp, int windowWidth, int windowHeight)
    : pos(position), camNear(0.1f), camFar(100.0f), pitch(0.0f), yaw(-90.0f), windowWidth(windowWidth), windowHeight(windowHeight), bFirstFrame(false)
    {
        camForward = glm::normalize(worldOrigin - position);
        camRight = glm::normalize(glm::cross(camForward, worldUp));
        camUp = glm::normalize(glm::cross(camRight, camForward));

        viewMatrix = glm::mat4(1.0f);
        viewMatrix = glm::lookAt(position, position + camForward, camUp);
    };

    void rotateLeft();
    void rotateRight();


    [[nodiscard]] inline glm::mat4 GetViewMatrix() const
    {
        return viewMatrix;
    }

    [[nodiscard]] inline glm::mat4 GetProjectionMatrix() const
    {
        return glm::perspective(glm::radians(fov), static_cast<float>(windowWidth) / static_cast<float>(windowHeight), camNear, camFar);
    }

};


#endif //DAGRANDRENDERER_CAMERA_H