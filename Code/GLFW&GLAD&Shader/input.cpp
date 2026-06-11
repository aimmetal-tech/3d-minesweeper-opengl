// ============================================================
// input.cpp — 键盘鼠标回调、Arcball 交互、颜色拾取
// ============================================================

#include "input.h"
#include "renderer.h"
#include "game.h"
#include "overlay.h"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>

// 屏幕坐标映射到单位球面
glm::vec3 mapToSphere(double x, double y, int width, int height) {
    float nx = (2.0f * (float)x - (float)width) / (float)width;
    float ny = ((float)height - 2.0f * (float)y) / (float)height;
    float length2 = nx*nx + ny*ny;
    if (length2 <= 1.0f) {
        return glm::vec3(nx, ny, std::sqrt(1.0f - length2));
    } else {
        return glm::normalize(glm::vec3(nx, ny, 0.0f));
    }
}

// 颜色拾取：渲染拾取缓冲区 -> 读取像素 -> 解码 ID -> 执行操作
void performPicking(GLFWwindow* window, double xpos, double ypos, int action) {
    if (g_cellCount == 0) return;
    if (g_gameOver && action == ACTION_REVEAL) return;
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    // 用拾取着色器渲染场景
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(pickProgram);
    glm::mat4 model = glm::mat4_cast(currRotation);
    glm::vec3 camPos = glm::vec3(0.0f,0.0f,cameraDistance);
    glm::mat4 view = glm::lookAt(camPos, glm::vec3(0.0f), cameraUp);
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), width/(float)height, 0.1f, 100.0f);
    glUniformMatrix4fv(glGetUniformLocation(pickProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(pickProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(pickProgram, "projection"), 1, GL_FALSE, glm::value_ptr(proj));
    glBindVertexArray(VAO_pick);
    glDrawArrays(GL_TRIANGLES, 0, gTotalFillVertices);
    glBindVertexArray(0);
    glFlush(); glFinish();

    // 读取点击位置的像素颜色
    unsigned char pixel[3] = {0,0,0};
    int rx = static_cast<int>(xpos), ry = static_cast<int>(ypos);
    ry = height - ry - 1; // OpenGL 坐标系 Y 轴翻转
    glReadPixels(rx, ry, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);

    int id = decodeIdColor(pixel);
    if (id > 0 && id <= g_cellCount) {
        if (action == ACTION_REVEAL) {
            if (g_firstMove) {
                g_firstMove = 0;
                g_mineCount = getMineCountForCurrentDifficulty();
                initMines(id);
            }
            revealCell(id);
            if (!g_gameOver && checkWin()) {
                g_gameOver = 2;
                std::cout << "You win!\n";
                updateGameOverOverlayTexture();
            }
        } else if (action == ACTION_TOGGLE_FLAG) {
            toggleFlag(id);
        }
        updateCellVisuals();
    }
}

// 鼠标按钮回调：左键拖拽旋转/点击翻开，右键标记
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    if (g_gameOver) return;

    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            isDragging = true; dragMoved = false;
            dragStartX = xpos; dragStartY = ypos;
            int w, h; glfwGetFramebufferSize(window, &w, &h);
            lastSphereVec = mapToSphere(dragStartX, dragStartY, w, h);
        } else if (action == GLFW_RELEASE) {
            double dx = xpos - dragStartX, dy = ypos - dragStartY;
            isDragging = false;
            if (std::sqrt(dx*dx + dy*dy) < dragThreshold) {
                performPicking(window, xpos, ypos, ACTION_REVEAL);
            }
        }
    } else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        performPicking(window, xpos, ypos, ACTION_TOGGLE_FLAG);
    }
}

// 鼠标移动回调：Arcball 旋转
void cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
    if (!isDragging) return;
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    glm::vec3 cur = mapToSphere(xpos, ypos, w, h);
    glm::vec3 axis = glm::cross(lastSphereVec, cur);
    float dotv = glm::clamp(glm::dot(lastSphereVec, cur), -1.0f, 1.0f);
    float angle = std::acos(dotv);
    if (glm::length(axis) > 1e-6f && angle > 1e-6f) {
        axis = glm::normalize(axis);
        glm::quat q = glm::angleAxis(angle, axis);
        currRotation = q * currRotation;
        dragMoved = true;
    }
    lastSphereVec = cur;
}

// 滚轮回调：调整相机距离
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    cameraDistance -= (float)yoffset * 0.25f;
    if (cameraDistance < 1.0f) cameraDistance = 1.0f;
    if (cameraDistance > 10.0f) cameraDistance = 10.0f;
}

// 键盘输入处理
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    // 首次移动前：左右键切换难度
    if (g_firstMove && !g_gameOver) {
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            if (g_difficultyMode != 0) {
                g_difficultyMode = 0;
                updateDifficultyOverlayTexture();
            }
        } else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            if (g_difficultyMode != 1) {
                g_difficultyMode = 1;
                updateDifficultyOverlayTexture();
            }
        }
    }
    // 游戏结束后：空格键重新开始
    if (g_gameOver && glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        currRotation = glm::quat(1.0f,0.0f,0.0f,0.0f);
        cameraDistance = 3.0f;
        if (g_cellData) {
            for (int i = 0; i < g_cellCount; ++i) {
                g_cellData[i].state = STATE_HIDDEN;
                g_cellData[i].hasMine = 0;
                g_cellData[i].adjacentMines = 0;
            }
            g_gameOver = 0; g_firstMove = 1;
            clearGameOverOverlay();
            updateDifficultyOverlayTexture();
            updateCellVisuals();
        }
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0,0,width,height);
}
