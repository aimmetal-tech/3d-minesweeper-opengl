#pragma once
// ============================================================
// overlay.h — 游戏结束 / 难度选择 overlay 纹理与渲染
// ============================================================

#include "types.h"

// 更新游戏结束 overlay 纹理（胜利/失败提示）
void updateGameOverOverlayTexture();

// 渲染游戏结束 overlay
void renderGameOverOverlay(int width, int height);

// 清理游戏结束 overlay 纹理
void clearGameOverOverlay();

// 更新难度选择 overlay 纹理
void updateDifficultyOverlayTexture();

// 渲染难度选择 overlay
void renderDifficultyOverlay(int width, int height);

// 清理难度选择 overlay 纹理
void clearDifficultyOverlay();
