#pragma once
// ============================================================
// input.h — 键盘鼠标回调、Arcball 交互、颜色拾取
// ============================================================

#include "types.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

// 将屏幕坐标映射到单位球面（Arcball 交互用）
glm::vec3 mapToSphere(double x, double y, int width, int height);

// 执行颜色拾取并执行对应操作（翻开/标记）
void performPicking(GLFWwindow* window, double xpos, double ypos, int action);

// ---- GLFW 回调函数 ----
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void cursor_pos_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
