// ============================================================
// skybox.cpp — 天空盒加载与渲染
// ============================================================

#include "skybox.h"
#include "renderer.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <algorithm>
#ifdef APIENTRY
#undef APIENTRY
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")

// 从当前目录或可执行文件目录向上搜索 assets/skybox
std::filesystem::path findSkyboxDirectory() {
    namespace fs = std::filesystem;
    std::vector<fs::path> roots;
    roots.push_back(fs::current_path());
    char exePath[MAX_PATH] = {};
    DWORD length = GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    if (length > 0) roots.push_back(fs::path(exePath).parent_path());

    for (const auto& root : roots) {
        fs::path probe = root;
        for (int i = 0; i < 6; ++i) {
            fs::path candidate = probe / "assets" / "skybox";
            if (fs::exists(candidate) && fs::is_directory(candidate)) return candidate;
            if (!probe.has_parent_path()) break;
            probe = probe.parent_path();
        }
    }
    return {};
}

// 使用 WIC 加载图片并转换为 BGRA 像素数据
bool loadImageWithWIC(const std::filesystem::path& imagePath, int& width, int& height,
                      std::vector<unsigned char>& pixels, int forcedSize) {
    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* scaler = nullptr;

    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
    if (FAILED(hr)) return false;
    hr = factory->CreateDecoderFromFilename(imagePath.wstring().c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder);
    if (FAILED(hr)) { factory->Release(); return false; }
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr)) { decoder->Release(); factory->Release(); return false; }
    hr = factory->CreateFormatConverter(&converter);
    if (FAILED(hr)) { frame->Release(); decoder->Release(); factory->Release(); return false; }
    hr = converter->Initialize(frame, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) { converter->Release(); frame->Release(); decoder->Release(); factory->Release(); return false; }

    UINT w = 0, h = 0;
    hr = converter->GetSize(&w, &h);
    if (FAILED(hr)) { converter->Release(); frame->Release(); decoder->Release(); factory->Release(); return false; }

    UINT outputSize = (forcedSize > 0) ? static_cast<UINT>(forcedSize) : ((w == h) ? w : (std::min)(w, h));
    IWICBitmapSource* source = converter;
    if (w != outputSize || h != outputSize) {
        hr = factory->CreateBitmapScaler(&scaler);
        if (FAILED(hr)) { converter->Release(); frame->Release(); decoder->Release(); factory->Release(); return false; }
        hr = scaler->Initialize(converter, outputSize, outputSize, WICBitmapInterpolationModeFant);
        if (FAILED(hr)) { scaler->Release(); converter->Release(); frame->Release(); decoder->Release(); factory->Release(); return false; }
        source = scaler;
        std::cout << "Resized skybox face " << imagePath.filename().string()
                  << " from " << w << "x" << h << " to " << outputSize << "x" << outputSize << "\n";
    }

    pixels.resize(static_cast<size_t>(outputSize) * static_cast<size_t>(outputSize) * 4);
    hr = source->CopyPixels(nullptr, outputSize * 4, static_cast<UINT>(pixels.size()), pixels.data());

    if (scaler) scaler->Release();
    converter->Release(); frame->Release(); decoder->Release(); factory->Release();
    if (FAILED(hr)) { pixels.clear(); return false; }

    width = static_cast<int>(outputSize);
    height = static_cast<int>(outputSize);
    return true;
}

// 加载立方体贴图（6个面的图片）
GLuint loadCubemap(const std::array<std::string, 6>& faces) {
    namespace fs = std::filesystem;
    fs::path skyboxDir = findSkyboxDirectory();
    if (skyboxDir.empty()) {
        std::cerr << "Skybox folder not found. Expected an assets/skybox directory.\n";
        return 0;
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
    int baseFaceSize = 0;

    for (unsigned int i = 0; i < faces.size(); ++i) {
        fs::path facePath = skyboxDir / faces[i];
        int w = 0, h = 0;
        std::vector<unsigned char> px;
        int targetSize = (i > 0) ? baseFaceSize : 0;
        if (!loadImageWithWIC(facePath, w, h, px, targetSize)) {
            std::cerr << "Failed to load skybox face: " << facePath.string() << "\n";
            glDeleteTextures(1, &textureId);
            return 0;
        }
        if (i == 0) {
            baseFaceSize = w;
            std::cout << "Skybox base face size set to: " << w << "x" << h << "\n";
        }
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, w, h, 0, GL_BGRA, GL_UNSIGNED_BYTE, px.data());
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    if (glGetError() != GL_NO_ERROR) {
        std::cerr << "OpenGL cubemap upload error\n";
        glDeleteTextures(1, &textureId);
        return 0;
    }
    std::cout << "Skybox assets loaded from: " << skyboxDir.string() << "\n";
    return textureId;
}

// 初始化天空盒（创建立方体 VBO + 加载纹理）
bool initializeSkybox() {
    const float skyboxVertices[] = {
        -1.0f,  1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,   1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,   1.0f,  1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,  -1.0f, -1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,  -1.0f,  1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,   1.0f, -1.0f,  1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,   1.0f,  1.0f, -1.0f,   1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,   1.0f, -1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,   1.0f,  1.0f, -1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f
    };
    std::array<std::string, 6> faces = {
        "right.jpg", "left.jpg", "top.jpg", "bottom.jpg", "front.jpg", "back.jpg"
    };

    skyboxProgram = createProgram(
        "#version 330 core\nlayout(location=0)in vec3 aPos;out vec3 TexCoords;uniform mat4 view;uniform mat4 projection;void main(){TexCoords=aPos;vec4 pos=projection*view*vec4(aPos,1.0);gl_Position=pos.xyww;}\n",
        "#version 330 core\nin vec3 TexCoords;out vec4 FragColor;uniform samplerCube skybox;void main(){FragColor=texture(skybox,TexCoords);}\n"
    );
    skyboxTexture = loadCubemap(faces);
    if (skyboxProgram == 0 || skyboxTexture == 0) return false;

    glGenVertexArrays(1, &VAO_skybox);
    glGenBuffers(1, &VBO_skybox);
    glBindVertexArray(VAO_skybox);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_skybox);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    glUseProgram(skyboxProgram);
    glUniform1i(glGetUniformLocation(skyboxProgram, "skybox"), 0);
    glUseProgram(0);
    return true;
}

// 渲染天空盒：深度测试设为 LEQUAL，用模型旋转的逆转置矩阵
void renderSkybox(const glm::mat4& view, const glm::mat4& projection, const glm::mat4& worldRotation) {
    if (!gSkyboxReady) return;
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glUseProgram(skyboxProgram);
    glm::mat4 skyboxView = glm::mat4(glm::mat3(view * worldRotation));
    glUniformMatrix4fv(glGetUniformLocation(skyboxProgram, "view"), 1, GL_FALSE, glm::value_ptr(skyboxView));
    glUniformMatrix4fv(glGetUniformLocation(skyboxProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glBindVertexArray(VAO_skybox);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
    glUseProgram(0);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
}
