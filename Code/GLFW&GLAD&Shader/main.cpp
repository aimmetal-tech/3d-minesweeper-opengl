// ============================================================
// main.cpp — 程序入口：初始化、主循环、资源清理
// ============================================================

#include "types.h"
#include "mesh.h"
#include "game.h"
#include "renderer.h"
#include "skybox.h"
#include "overlay.h"
#include "input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#ifdef APIENTRY
#undef APIENTRY
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// ---- 全局变量定义 ----

// 游戏状态
CellGameData *g_cellData = NULL;
int g_cellCount = 0;
int g_mineCount = 20;
int g_gameOver = 0;
int g_firstMove = 1;
int g_difficultyMode = 0;

// Shader 程序
unsigned int displayProgram = 0;
unsigned int pickProgram = 0;
unsigned int skyboxProgram = 0;
unsigned int overlayProgram = 0;

// GL 资源句柄
unsigned int VAO_fill = 0, VBO_fill = 0;
unsigned int VAO_edges = 0, VBO_edges = 0;
unsigned int VAO_pick = 0, VBO_pick = 0;
unsigned int VAO_digits = 0, VBO_digits = 0;
unsigned int VAO_flags = 0, VBO_flags = 0;
unsigned int VAO_overlay = 0, VBO_overlay = 0;
unsigned int VAO_skybox = 0, VBO_skybox = 0;
unsigned int skyboxTexture = 0;
unsigned int overlayTexture = 0;
int overlayTextureState = 0;
unsigned int difficultyOverlayTexture = 0;
int difficultyOverlayMode = -1;

// 渲染计数
int gTotalFillVertices = 0;
int gEdgeVertexCount = 0;
int gDigitVertexCount = 0;
int gFlagVertexCount = 0;
bool gSkyboxReady = false;

// 格子数据
std::vector<CellInfo> gCells;
std::vector<float> g_positions;
std::vector<float> g_colors;
std::vector<float> g_pickColors;
std::vector<glm::vec3> g_cellCenters;

// 相机 / 交互
glm::vec3 cameraUp = glm::vec3(0.0f,1.0f,0.0f);
float deltaTime = 0.0f, lastFrame = 0.0f;
float cameraDistance = 3.0f;
bool isDragging = false;
bool dragMoved = false;
double dragStartX = 0.0, dragStartY = 0.0;
float dragThreshold = 2.5f;
glm::vec3 lastSphereVec(0.0f);
glm::quat currRotation = glm::quat(1.0f,0.0f,0.0f,0.0f);

// ---- 内联 Shader 源码 ----
static const char* vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;
    out vec3 vColor;
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    void main() {
        gl_Position = projection * view * model * vec4(aPos, 1.0);
        vColor = aColor;
    }
)";

static const char* fragmentShaderSource = R"(
    #version 330 core
    in vec3 vColor;
    out vec4 FragColor;
    void main() {
        FragColor = vec4(vColor, 1.0);
    }
)";

static const char* overlayVertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec2 aPos;
    layout (location = 1) in vec2 aUV;
    out vec2 vUV;
    uniform mat4 projection;
    void main() {
        vUV = aUV;
        gl_Position = projection * vec4(aPos.xy, 0.0, 1.0);
    }
)";

static const char* overlayFragmentShaderSource = R"(
    #version 330 core
    in vec2 vUV;
    out vec4 FragColor;
    uniform sampler2D overlayTex;
    void main() {
        FragColor = texture(overlayTex, vUV);
    }
)";

// ---- 辅助函数：初始化 VAO/VBO 并设置顶点属性 ----
static void initVAO(unsigned int& vao, unsigned int& vbo, bool dynamic = false) {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, dynamic ? 6 * 4 * sizeof(float) : 1, nullptr,
                 dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
    if (!dynamic) {
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0); glEnableVertexAttribArray(0);
        glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float))); glEnableVertexAttribArray(1);
    } else {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0); glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float))); glEnableVertexAttribArray(1);
    }
    glBindVertexArray(0);
}

int main()
{
    const int SUBDIVISIONS = 2;
    const float SPHERE_RADIUS = 1.0f;

    // 初始化 COM（WIC 图片加载需要）
    HRESULT comInitResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool comInitialized = SUCCEEDED(comInitResult);

    // 创建细分球面网格
    Mesh ico = createIcosahedron();
    Mesh subdiv;
    subdivideMesh(ico, subdiv, SUBDIVISIONS);

    // 初始化 GLFW 窗口
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(900, 700, "Sphere Minesweeper", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        if (comInitialized) CoUninitialize();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, cursor_pos_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // 初始化 GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to init GLAD\n";
        if (comInitialized) CoUninitialize();
        return -1;
    }

    // 编译着色器程序
    displayProgram = createProgram(vertexShaderSource, fragmentShaderSource);
    pickProgram = displayProgram;
    overlayProgram = createProgram(overlayVertexShaderSource, overlayFragmentShaderSource);

    // 初始化所有 VAO/VBO
    initVAO(VAO_fill, VBO_fill);
    initVAO(VAO_edges, VBO_edges);
    initVAO(VAO_pick, VBO_pick);
    initVAO(VAO_digits, VBO_digits);
    initVAO(VAO_flags, VBO_flags);
    initVAO(VAO_overlay, VBO_overlay, true);

    glUseProgram(overlayProgram);
    glUniform1i(glGetUniformLocation(overlayProgram, "overlayTex"), 0);
    glUseProgram(0);

    // 初始化天空盒
    updateDifficultyOverlayTexture();
    gSkyboxReady = initializeSkybox();
    if (!gSkyboxReady) {
        std::cout << "Skybox disabled. Add six cubemap images under assets/skybox to enable it.\n";
    }

    // 构建格子
    buildCells(subdiv, SPHERE_RADIUS);
    std::cout << "Cells built: " << gCells.size() << ", vertices: " << gTotalFillVertices << "\n";

    glEnable(GL_DEPTH_TEST);
    glLineWidth(6.0f);

    // ---- 主渲染循环 ----
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glClearColor(0.12f,0.14f,0.15f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 计算 MVP 矩阵
        glm::mat4 model = glm::mat4_cast(currRotation);
        glm::vec3 camPos = glm::vec3(0.0f,0.0f,cameraDistance);
        glm::mat4 view = glm::lookAt(camPos, glm::vec3(0.0f), cameraUp);
        glm::mat4 proj = glm::perspective(glm::radians(45.0f),(float)width/(float)height,0.1f,100.0f);

        // 渲染天空盒
        renderSkybox(view, proj, model);

        // 渲染球面格子
        glUseProgram(displayProgram);
        glUniformMatrix4fv(glGetUniformLocation(displayProgram, "model"),1,GL_FALSE,glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(displayProgram, "view"),1,GL_FALSE,glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(displayProgram, "projection"),1,GL_FALSE,glm::value_ptr(proj));

        if (gTotalFillVertices > 0) {
            glBindVertexArray(VAO_fill);
            glDrawArrays(GL_TRIANGLES, 0, gTotalFillVertices);
        }
        if (gEdgeVertexCount > 0) {
            glLineWidth(2.0f);
            glBindVertexArray(VAO_edges);
            glDrawArrays(GL_LINES, 0, gEdgeVertexCount);
        }
        if (gDigitVertexCount > 0) {
            glBindVertexArray(VAO_digits);
            glDrawArrays(GL_TRIANGLES, 0, gDigitVertexCount);
        }
        if (gFlagVertexCount > 0) {
            glBindVertexArray(VAO_flags);
            glDrawArrays(GL_TRIANGLES, 0, gFlagVertexCount);
        }

        // 渲染 UI overlay
        renderDifficultyOverlay(width, height);
        renderGameOverOverlay(width, height);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ---- 资源清理 ----
    glDeleteVertexArrays(1,&VAO_fill); glDeleteBuffers(1,&VBO_fill);
    glDeleteVertexArrays(1,&VAO_edges); glDeleteBuffers(1,&VBO_edges);
    glDeleteVertexArrays(1,&VAO_pick); glDeleteBuffers(1,&VBO_pick);
    glDeleteVertexArrays(1,&VAO_digits); glDeleteBuffers(1,&VBO_digits);
    glDeleteVertexArrays(1,&VAO_flags); glDeleteBuffers(1,&VBO_flags);
    glDeleteVertexArrays(1,&VAO_overlay); glDeleteBuffers(1,&VBO_overlay);
    glDeleteVertexArrays(1,&VAO_skybox); glDeleteBuffers(1,&VBO_skybox);
    if (skyboxTexture != 0) glDeleteTextures(1, &skyboxTexture);
    if (skyboxProgram != 0) glDeleteProgram(skyboxProgram);
    clearGameOverOverlay();
    clearDifficultyOverlay();
    if (overlayProgram != 0) glDeleteProgram(overlayProgram);
    glDeleteProgram(displayProgram);
    if (g_cellData) { delete [] g_cellData; g_cellData = NULL; }
    glfwTerminate();
    if (comInitialized) CoUninitialize();
    return 0;
}
