

#include "../Header/Camera.h"

void Camera::RotateCamera(const float mouseXPos, const float mouseYPos, const float deltaTime) {
    if (bFirstFrame) {
        lastMouseXpos = mouseXPos;
        lastMouseYpos = mouseYPos;
        bFirstFrame = false;
    }

    float xOffset = mouseXPos - lastMouseXpos;
    float yOffset = lastMouseYpos - mouseYPos;
    lastMouseXpos = mouseXPos;
    lastMouseYpos = mouseYPos;

    xOffset *= camMouseSensitivity;
    yOffset *= camMouseSensitivity;

    pitch += yOffset;
    yaw += xOffset;

    if (pitch > 89.0f) {
        pitch = 89.0f;
    }

    if (pitch < -89.0f) {
        pitch = -89.0f;
    }

    glm::vec3 direction;
    direction.x = glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
    direction.y = glm::sin(glm::radians(pitch));
    direction.z = glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch));

    camForward = glm::normalize(direction);
    camRight = glm::normalize(glm::cross(camForward, worldUp));
    camUp = glm::normalize(glm::cross(camRight, camForward));
}

void Camera::MoveCamera(const int inputKey, const float deltaTime) {
    switch (inputKey) {
        case GLFW_KEY_W:
            camPos += camMoveSpeed * camForward * deltaTime;
            break;

        case GLFW_KEY_S:
            camPos -= camMoveSpeed * camForward * deltaTime;
            break;

        case GLFW_KEY_D:
            camRight += camMoveSpeed * camRight * deltaTime;
            break;

        case GLFW_KEY_A:
            camRight -= camMoveSpeed * camRight * deltaTime;
            break;

        default:
            std::cerr << "Error: Unknown input passed in" << std::endl;
            break;
    }
}
