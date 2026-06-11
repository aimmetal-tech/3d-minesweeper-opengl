#pragma once
// ============================================================
// renderer.h — Shader 编译、GL 资源管理、格子渲染
// ============================================================

#include "types.h"
#include <glad/glad.h>
#include <string>

// 编译并链接顶点/片段着色器，返回 program ID
GLuint createProgram(const char* vertexSource, const char* fragmentSource);

// 将 ID 编码为 RGB 颜色（用于颜色拾取）
glm::vec3 encodeIdColor(int id);

// 从 RGB 像素解码出 ID
int decodeIdColor(unsigned char rgb[3]);

// 更新填充 VBO 的顶点数据
void updateFillVBO();

// 更新所有格子的颜色，并重建数字/旗帜几何体
void updateCellVisuals();

// 构建七段数字和旗子的几何体数据
void buildDigitsAndFlags();

// 从细分后的网格构建完整格子数据（顶点、颜色、邻居、游戏数据）
void buildCells(const Mesh& mesh, float radius);
