#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include "Shader.h"
#include <string>
#include "Texture.h"

#include "Camera.h"
#include "Input.h"

// Window
#include <windows.h>
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

// World Variables
const glm::vec3 WORLD_UP_VECTOR = glm::vec3(0.0f, 1.0f, 0.0f);

// Camera
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraForwardDir = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 cameraRight = glm::normalize(glm::cross(cameraForwardDir, cameraUp));

float fov = 45.0f;
float yaw = -90.0f;
float pitch = 0.0f;
float lastMouseX = static_cast<float>(WINDOW_WIDTH) / 2.0f;
float lastMouseY = static_cast<float>(WINDOW_HEIGHT) / 2.0f;
bool firstFrame = true;
void RotateCamera(const double& xPos, const double& yPos);

// global light source
glm::vec3 lightPos(0.0f, 1.0f, 0.0f);
glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

// delta time
static float deltaTime = 0.0f;
static float lastFrame = 0.0f;

// init functions
static bool initGlfw();

static bool initGlad();

// window functions
GLFWwindow* createGlfwWindow(int width, int height, const std::string& windowName);

// input
void ProcessInput(GLFWwindow* currentWindow);



int main(int argc, char* argv[])
{
    // init system
    initGlfw();
    GLFWwindow* mainWindow = createGlfwWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "DaGrandRenderer");
    glfwMakeContextCurrent(mainWindow);
    if (!initGlad())
    {
        return -1;
    }

    // set current viewport
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(mainWindow, [](GLFWwindow*, int width, int height)
    {
        glViewport(0, 0, width, height);
    });

    // Callbacks
    glfwSetInputMode(mainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(mainWindow, [](GLFWwindow* window, double xPos, double yPos)
    {
        RotateCamera(xPos, yPos);
    });

    glfwSetScrollCallback(mainWindow, [](GLFWwindow* window, double xOffset, double yOffset)
    {
       fov -= static_cast<float>(yOffset);
        if (fov < 1.0f)
            fov = 1.0f;
        if (fov > 45.0f)
            fov = 45.0f;
    });


    float vertexData[] = {
        // positions          // normals           // texture coords
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
    };

    // positions all containers
    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    glm::vec3 pointLightPositions[] = {
        glm::vec3(0.7f, 0.2f, 2.0f),
        glm::vec3(2.3f, -3.3f, -4.0f),
        glm::vec3(-4.0f, 2.0f, -12.0f),
        glm::vec3(0.0f, 0.0f, -3.0f)
    };

    unsigned int VBO1;
    unsigned int VAO1;

    // Vertex array and buffer definitions
    glGenBuffers(1, &VBO1);
    glGenVertexArrays(1, &VAO1);
    glBindVertexArray(VAO1);

    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexData), vertexData, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int VBO2;
    unsigned int VAO2;

    glGenBuffers(1, &VBO2);
    glGenVertexArrays(1, &VAO2);
    glBindVertexArray(VAO2);

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexData), vertexData, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

	Texture diffuseMap("container2.png");
	diffuseMap.generate2DTexture_RGBA();
    glBindTexture(GL_TEXTURE_2D, 0);

    Texture specularMap("container2_specular.png");
    specularMap.generate2DTexture_RGBA();
	glBindTexture(GL_TEXTURE_2D, 1);

    // shaders
    Shader::flipVerticallyOnLoad(true);

    Shader objectShader("vObject.glsl", "fObject.glsl");
    Shader lightSourceShader("vLightSource.glsl", "fLightSource.glsl");

    glEnable(GL_DEPTH_TEST);


    while (!glfwWindowShouldClose(mainWindow))
    {
        // set delta time
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        ProcessInput(mainWindow);

        // update position
        lightPos.x = 2.0f * sin(glfwGetTime());
        lightPos.z = 2.0f * cos(glfwGetTime());

        glm::mat4 view = glm::mat4(1.0f);
        view = glm::lookAt(cameraPos, cameraPos + cameraForwardDir, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.1f, 100.0f);


        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // render model 1
        objectShader.use();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap.getBuffer());

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap.getBuffer());;

        float objShine = 128.0f;
		glUniform1i(glGetUniformLocation(objectShader.getProgram(), "material.diffuse"), 0);
        glUniform1i(glGetUniformLocation(objectShader.getProgram(), "material.specular"), 1);
        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "material.shininess"), objShine);

        
        glm::vec3 lightAmb(0.0f);
		glm::vec3 lightDiff(0.6f);
		glm::vec3 lightSpec(1.0f);
        glUniform3fv(glGetUniformLocation(objectShader.getProgram(), "light.ambient"), 1, glm::value_ptr(lightAmb));
        glUniform3fv(glGetUniformLocation(objectShader.getProgram(), "light.diffuse"), 1, glm::value_ptr(lightDiff));
        glUniform3fv(glGetUniformLocation(objectShader.getProgram(), "light.specular"), 1, glm::value_ptr(lightSpec));

        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "light.constant"), 1.0f);
        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "light.linear"), 0.09f);
        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "light.quadratic"), 0.032f);


        glm::vec3 lightSpotDir = glm::normalize(view * glm::vec4(cameraForwardDir, 0.0f));
        glUniform3fv(glGetUniformLocation(objectShader.getProgram(), "light.spotDirection"), 1, glm::value_ptr(lightSpotDir));

        glUniform3fv(glGetUniformLocation(objectShader.getProgram(), "light.globalDirection"), 1, glm::value_ptr(glm::vec4(-0.2f, -1.0f, -0.3f, 0.0f)));

        for (int i = 0; i < 4; i++)
        {
            glm::vec3 viewPointPos = view * glm::vec4(pointLightPositions[i], 1.0f);
            glUniform3fv(glGetUniformLocation(objectShader.getProgram(), ("pointLights[" + std::to_string(i) + "].pointViewPosition").c_str()), 1, glm::value_ptr(viewPointPos));
            glUniform1f(glGetUniformLocation(objectShader.getProgram(), ("pointLights[" + std::to_string(i) + "].constant").c_str()), 1.0f);
            glUniform1f(glGetUniformLocation(objectShader.getProgram(), ("pointLights[" + std::to_string(i) + "].linear").c_str()), 0.09f);
            glUniform1f(glGetUniformLocation(objectShader.getProgram(), ("pointLights[" + std::to_string(i) + "].quadratic").c_str()), 0.032f);
        }


        glm::vec3 viewLightPos = glm::vec3(view * glm::vec4(cameraPos, 1.0));
        glUniform3f(glGetUniformLocation(objectShader.getProgram(), "light.position"), viewLightPos.x, viewLightPos.y, viewLightPos.z);
        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "light.innerCutOff"), glm::cos(glm::radians(12.5f)));
        glUniform1f(glGetUniformLocation(objectShader.getProgram(), "light.outerCutOff"), glm::cos(glm::radians(17.5f)));

        glUniformMatrix4fv(glGetUniformLocation(objectShader.getProgram(), "view"), 1, false, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(objectShader.getProgram(), "proj"), 1, false, glm::value_ptr(projection));



        glBindVertexArray(VAO1);

        for (uint8_t i = 0; i < 10; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            glUniformMatrix4fv(glGetUniformLocation(objectShader.getProgram(), "model"), 1, false, glm::value_ptr(model));

            glm::mat3 normalMatrix = glm::transpose(glm::inverse(view * model));
            glUniformMatrix3fv(glGetUniformLocation(objectShader.getProgram(), "normalMatrix"), 1, false, glm::value_ptr(normalMatrix));
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }


        // render model 2
        lightSourceShader.use();

        glUniform3f(glGetUniformLocation(lightSourceShader.getProgram(), "lightColor"), lightColor.x, lightColor.y, lightColor.z);

        glm::mat4 lightModel = glm::mat4(1.0f);
        lightModel = glm::translate(lightModel, lightPos);
        lightModel = glm::scale(lightModel, glm::vec3(0.2f));
        glUniformMatrix4fv(glGetUniformLocation(lightSourceShader.getProgram(), "model"), 1, false, glm::value_ptr(lightModel));
        glUniformMatrix4fv(glGetUniformLocation(lightSourceShader.getProgram(), "view"), 1, false, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(lightSourceShader.getProgram(), "proj"), 1, false, glm::value_ptr(projection));

        glBindVertexArray(VAO2);
        glDrawArrays(GL_TRIANGLES, 0, 36);


        // check/call events, swap buffers, etc.
        glfwSwapBuffers(mainWindow);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}


void ProcessInput(GLFWwindow* currentWindow)
{
    // Camera inputs
    float cameraSpeed = 3.0f * deltaTime;
    if (glfwGetKey(currentWindow, GLFW_KEY_W) == GLFW_PRESS)
    {
        cameraPos += cameraSpeed * cameraForwardDir;
    }
    if (glfwGetKey(currentWindow, GLFW_KEY_S) == GLFW_PRESS)
    {
        cameraPos -= cameraSpeed * cameraForwardDir;
    }
    if (glfwGetKey(currentWindow, GLFW_KEY_D) == GLFW_PRESS)
    {
        cameraPos += glm::normalize(glm::cross(cameraForwardDir, cameraUp)) * cameraSpeed;
    }
    if (glfwGetKey(currentWindow, GLFW_KEY_A) == GLFW_PRESS)
    {
        cameraPos -= glm::normalize(glm::cross(cameraForwardDir, cameraUp)) * cameraSpeed;
    }
    if (glfwGetKey(currentWindow, GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        cameraPos += glm::normalize(glm::cross(cameraRight, cameraForwardDir)) * cameraSpeed;
    }
    if (glfwGetKey(currentWindow, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
    {
        cameraPos -= glm::normalize(glm::cross(cameraRight, cameraForwardDir)) * cameraSpeed;
    }

    // Exit input
    if (glfwGetKey(currentWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(currentWindow, GLFW_TRUE);
    }
}

void RotateCamera(const double& xPos, const double& yPos)
{
    // init for first frame so movement doesnt happen initially
    if (firstFrame)
    {
        lastMouseX = xPos;
        lastMouseY = yPos;
        firstFrame = false;
    }

    // set offsets
    float xOffset = static_cast<float>(xPos) - lastMouseX;
    float yOffset = lastMouseY - static_cast<float>(yPos);
    lastMouseX = xPos;
    lastMouseY = yPos;

    // apply delta time influence
    float sensitivity = 15.0f * deltaTime;
    xOffset *= sensitivity;
    yOffset *= sensitivity;

    pitch += yOffset;
    yaw += xOffset;

    // constrain rotation values
    if (pitch > 89.0f)
    {
        pitch = 89.0f;
    }
    if (pitch < -89.0f)
    {
        pitch = -89.0f;
    }

    // apply rotations
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    // update camera cooridnates
    cameraForwardDir = glm::normalize(direction);
    cameraRight = glm::normalize(glm::cross(cameraForwardDir, WORLD_UP_VECTOR));
    cameraUp = glm::normalize(glm::cross(cameraRight, cameraForwardDir));
}

bool initGlfw()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    return true;
}

bool initGlad()
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    return true;
}

GLFWwindow* createGlfwWindow(int width, int height, const std::string& windowName)
{
    GLFWwindow* window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return nullptr;
    }

    return window;
}
