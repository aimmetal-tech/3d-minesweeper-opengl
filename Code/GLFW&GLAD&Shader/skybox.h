#pragma once
// ============================================================
// skybox.h — 天空盒加载与渲染
// ============================================================

#include "types.h"
#include <glad/glad.h>
#include <string>
#include <array>
#include <filesystem>

// 查找天空盒纹理目录（从当前目录向上搜索 assets/skybox）
std::filesystem::path findSkyboxDirectory();

// 使用 Windows WIC 加载图片，可选缩放到指定尺寸
bool loadImageWithWIC(const std::filesystem::path& imagePath, int& width, int& height,
                      std::vector<unsigned char>& pixels, int forcedSize = 0);

// 加载立方体贴图的6个面
GLuint loadCubemap(const std::array<std::string, 6>& faces);

// 初始化天空盒 VBO 和纹理
bool initializeSkybox();

// 渲染天空盒（在主循环中调用）
void renderSkybox(const glm::mat4& view, const glm::mat4& projection, const glm::mat4& worldRotation);
