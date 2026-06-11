// ============================================================
// overlay.cpp — 游戏结束 / 难度选择 overlay 纹理与渲染
// ============================================================

#include "overlay.h"
#include "renderer.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#ifdef APIENTRY
#undef APIENTRY
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// ---- 游戏结束 overlay ----

void clearGameOverOverlay() {
    overlayTextureState = 0;
    if (overlayTexture != 0) {
        glDeleteTextures(1, &overlayTexture);
        overlayTexture = 0;
    }
}

// 使用 GDI 在内存 DC 上绘制游戏结束文字，再上传为 OpenGL 纹理
void updateGameOverOverlayTexture() {
    if (g_gameOver == 0 || overlayTextureState == g_gameOver) return;
    clearGameOverOverlay();

    const int texW = 1024, texH = 512;
    HDC screenDC = GetDC(nullptr);
    if (!screenDC) return;
    HDC memDC = CreateCompatibleDC(screenDC);
    if (!memDC) { ReleaseDC(nullptr, screenDC); return; }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = texW;
    bmi.bmiHeader.biHeight = -texH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(memDC); ReleaseDC(nullptr, screenDC); return;
    }

    HGDIOBJ oldBitmap = SelectObject(memDC, dib);
    if (!oldBitmap || oldBitmap == HGDI_ERROR) {
        DeleteObject(dib); DeleteDC(memDC); ReleaseDC(nullptr, screenDC); return;
    }

    // 绘制背景
    HBRUSH bgBrush = CreateSolidBrush(RGB(16, 18, 24));
    RECT fullRect = {0, 0, texW, texH};
    FillRect(memDC, &fullRect, bgBrush);
    DeleteObject(bgBrush);

    // 绘制面板
    HBRUSH panelBrush = CreateSolidBrush(RGB(34, 38, 48));
    HPEN panelPen = CreatePen(PS_SOLID, 4, RGB(235, 235, 235));
    HGDIOBJ oldBrush = SelectObject(memDC, panelBrush);
    HGDIOBJ oldPen = SelectObject(memDC, panelPen);
    RoundRect(memDC, 48, 48, texW - 48, texH - 48, 28, 28);
    SelectObject(memDC, oldBrush); SelectObject(memDC, oldPen);
    DeleteObject(panelBrush); DeleteObject(panelPen);

    SetBkMode(memDC, TRANSPARENT);

    // 居中绘制文字的辅助 lambda
    auto drawCenteredLine = [&](const std::wstring& text, int fontSize, int y, COLORREF color) {
        HFONT font = CreateFontW(fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HGDIOBJ oldFont = SelectObject(memDC, font);
        SetTextColor(memDC, color);
        SIZE size{};
        GetTextExtentPoint32W(memDC, text.c_str(), static_cast<int>(text.size()), &size);
        int x = (texW - size.cx) / 2;
        TextOutW(memDC, x, y, text.c_str(), static_cast<int>(text.size()));
        SelectObject(memDC, oldFont); DeleteObject(font);
    };

    drawCenteredLine(L"Game over", 64, 120, RGB(245, 245, 245));
    drawCenteredLine(g_gameOver == 2 ? L"you Win!" : L"you loss!", 72, 220,
                     g_gameOver == 2 ? RGB(90, 220, 120) : RGB(240, 90, 90));
    drawCenteredLine(L"enter [ space ] to play again", 28, 335, RGB(220, 220, 220));

    // 上传为 OpenGL 纹理
    glGenTextures(1, &overlayTexture);
    glBindTexture(GL_TEXTURE_2D, overlayTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texW, texH, 0, GL_BGRA, GL_UNSIGNED_BYTE, bits);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    overlayTextureState = g_gameOver;
    SelectObject(memDC, oldBitmap);
    DeleteObject(dib); DeleteDC(memDC); ReleaseDC(nullptr, screenDC);
}

void renderGameOverOverlay(int width, int height) {
    if (g_gameOver == 0) return;
    if (overlayTextureState != g_gameOver || overlayTexture == 0) updateGameOverOverlayTexture();
    if (overlayTexture == 0) return;

    float panelW = (std::min)(width * 0.84f, height * 0.60f * 2.0f);
    float panelH = panelW * 0.5f;
    float x0 = (width - panelW) * 0.5f, y0 = (height - panelH) * 0.5f;

    float quad[] = {
        x0, y0, 0.0f, 0.0f,  x0+panelW, y0, 1.0f, 0.0f,  x0+panelW, y0+panelH, 1.0f, 1.0f,
        x0, y0, 0.0f, 0.0f,  x0+panelW, y0+panelH, 1.0f, 1.0f,  x0, y0+panelH, 0.0f, 1.0f
    };

    glDisable(GL_DEPTH_TEST);
    glUseProgram(overlayProgram);
    glm::mat4 ortho = glm::ortho(0.0f, (float)width, (float)height, 0.0f);
    glUniformMatrix4fv(glGetUniformLocation(overlayProgram, "projection"), 1, GL_FALSE, glm::value_ptr(ortho));
    glBindVertexArray(VAO_overlay);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_overlay);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(quad), quad);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, overlayTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    glUseProgram(0);
    glEnable(GL_DEPTH_TEST);
}

// ---- 难度选择 overlay ----

void clearDifficultyOverlay() {
    difficultyOverlayMode = -1;
    if (difficultyOverlayTexture != 0) {
        glDeleteTextures(1, &difficultyOverlayTexture);
        difficultyOverlayTexture = 0;
    }
}

void updateDifficultyOverlayTexture() {
    if (!g_firstMove || g_gameOver) { clearDifficultyOverlay(); return; }
    if (difficultyOverlayTexture != 0 && difficultyOverlayMode == g_difficultyMode) return;
    clearDifficultyOverlay();

    const int texW = 1024, texH = 340;
    HDC screenDC = GetDC(nullptr);
    if (!screenDC) return;
    HDC memDC = CreateCompatibleDC(screenDC);
    if (!memDC) { ReleaseDC(nullptr, screenDC); return; }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = texW;
    bmi.bmiHeader.biHeight = -texH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(memDC); ReleaseDC(nullptr, screenDC); return;
    }

    HGDIOBJ oldBitmap = SelectObject(memDC, dib);
    if (!oldBitmap || oldBitmap == HGDI_ERROR) {
        DeleteObject(dib); DeleteDC(memDC); ReleaseDC(nullptr, screenDC); return;
    }

    // 背景
    HBRUSH bgBrush = CreateSolidBrush(RGB(22, 24, 30));
    RECT fullRect = {0, 0, texW, texH};
    FillRect(memDC, &fullRect, bgBrush);
    DeleteObject(bgBrush);

    // 面板
    HBRUSH panelBrush = CreateSolidBrush(RGB(40, 45, 56));
    HPEN panelPen = CreatePen(PS_SOLID, 3, RGB(230, 230, 230));
    HGDIOBJ oldBrush = SelectObject(memDC, panelBrush);
    HGDIOBJ oldPen = SelectObject(memDC, panelPen);
    RoundRect(memDC, 24, 24, texW - 24, texH - 24, 24, 24);
    SelectObject(memDC, oldBrush); SelectObject(memDC, oldPen);
    DeleteObject(panelBrush); DeleteObject(panelPen);

    SetBkMode(memDC, TRANSPARENT);
    auto drawCenteredLine = [&](const std::wstring& text, int fontSize, int y, COLORREF color) {
        HFONT font = CreateFontW(fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HGDIOBJ oldFont = SelectObject(memDC, font);
        SetTextColor(memDC, color);
        SIZE size{};
        GetTextExtentPoint32W(memDC, text.c_str(), static_cast<int>(text.size()), &size);
        int x = (texW - size.cx) / 2;
        TextOutW(memDC, x, y, text.c_str(), static_cast<int>(text.size()));
        SelectObject(memDC, oldFont); DeleteObject(font);
    };

    drawCenteredLine(L"left/right arrorw key to choose the easy/hard mode", 32, 95, RGB(245, 245, 245));
    drawCenteredLine(g_difficultyMode == 1 ? L"Current: HARD" : L"Current: EASY", 42, 165,
                     g_difficultyMode == 1 ? RGB(240, 90, 90) : RGB(120, 220, 140));
    drawCenteredLine(L"left click a cell to start", 28, 240, RGB(220, 220, 220));

    glGenTextures(1, &difficultyOverlayTexture);
    glBindTexture(GL_TEXTURE_2D, difficultyOverlayTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texW, texH, 0, GL_BGRA, GL_UNSIGNED_BYTE, bits);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    difficultyOverlayMode = g_difficultyMode;
    SelectObject(memDC, oldBitmap);
    DeleteObject(dib); DeleteDC(memDC); ReleaseDC(nullptr, screenDC);
}

void renderDifficultyOverlay(int width, int height) {
    if (!g_firstMove || g_gameOver) return;
    if (difficultyOverlayTexture == 0 || difficultyOverlayMode != g_difficultyMode) updateDifficultyOverlayTexture();
    if (difficultyOverlayTexture == 0) return;

    float panelW = (std::min)(width * 0.88f, 760.0f);
    float panelH = panelW / 3.0f;
    float x0 = (width - panelW) * 0.5f, y0 = height * 0.08f;

    float quad[] = {
        x0, y0, 0.0f, 0.0f,  x0+panelW, y0, 1.0f, 0.0f,  x0+panelW, y0+panelH, 1.0f, 1.0f,
        x0, y0, 0.0f, 0.0f,  x0+panelW, y0+panelH, 1.0f, 1.0f,  x0, y0+panelH, 0.0f, 1.0f
    };

    glDisable(GL_DEPTH_TEST);
    glUseProgram(overlayProgram);
    glm::mat4 ortho = glm::ortho(0.0f, (float)width, (float)height, 0.0f);
    glUniformMatrix4fv(glGetUniformLocation(overlayProgram, "projection"), 1, GL_FALSE, glm::value_ptr(ortho));
    glBindVertexArray(VAO_overlay);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_overlay);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(quad), quad);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, difficultyOverlayTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    glUseProgram(0);
    glEnable(GL_DEPTH_TEST);
}
