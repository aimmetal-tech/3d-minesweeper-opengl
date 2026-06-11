// ============================================================
// game.cpp — 3D球面扫雷游戏逻辑
// ============================================================

#include "game.h"
#include <glm/glm.hpp>
#include <cstring>
#include <random>
#include <chrono>
#include <cmath>

// 构建邻居关系：遍历所有格子对，用球面角度判断是否相邻
void buildNeighbors() {
    if (g_cellCount == 0) return;
    for (int i = 0; i < g_cellCount; ++i) {
        CellGameData &cd = g_cellData[i];
        cd.neighborCount = 0;
        std::memset(cd.neighbors, 0, sizeof(cd.neighbors));
    }
    for (int i = 0; i < g_cellCount; ++i) {
        glm::vec3 ci = glm::normalize(g_cellCenters[i]);
        for (int j = 0; j < g_cellCount; ++j) {
            if (i == j) continue;
            glm::vec3 cj = glm::normalize(g_cellCenters[j]);
            float dot = glm::clamp(glm::dot(ci, cj), -1.0f, 1.0f);
            float angle = std::acos(dot);
            // 角度在合理范围内视为邻居
            if (angle > 0.08f && angle < 0.45f) {
                CellGameData &cd = g_cellData[i];
                if (cd.neighborCount < 6) cd.neighbors[cd.neighborCount++] = j + 1;
            }
        }
    }
}

// 布雷：在首次点击后调用，随机放置地雷并计算相邻雷数
void initMines(int firstCellId) {
    if (g_cellCount == 0) return;
    for (int i = 0; i < g_cellCount; ++i) {
        g_cellData[i].hasMine = 0;
        g_cellData[i].adjacentMines = 0;
    }
    int totalMines = g_mineCount;
    if (totalMines > g_cellCount - 1) totalMines = g_cellCount - 1;
    // 收集除首次点击外的所有格子作为候选
    std::vector<int> candidates;
    candidates.reserve(g_cellCount);
    for (int i = 0; i < g_cellCount; ++i)
        if (i+1 != firstCellId) candidates.push_back(i);
    // 随机打乱并取前 totalMines 个放置地雷
    static std::mt19937 rng((unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::shuffle(candidates.begin(), candidates.end(), rng);
    for (int i = 0; i < totalMines; ++i) g_cellData[candidates[i]].hasMine = 1;
    // 计算每个非雷格子的相邻雷数
    for (int i = 0; i < g_cellCount; ++i) {
        if (g_cellData[i].hasMine) { g_cellData[i].adjacentMines = -1; continue; }
        int cnt = 0;
        for (int k = 0; k < g_cellData[i].neighborCount; ++k) {
            int nb = g_cellData[i].neighbors[k] - 1;
            if (nb >= 0 && nb < g_cellCount && g_cellData[nb].hasMine) cnt++;
        }
        g_cellData[i].adjacentMines = cnt;
    }
}

// 翻开格子：踩雷则游戏结束，否则标记为已翻开
// 若相邻雷数为0，递归翻开所有邻居
void revealCell(int cellId) {
    if (g_gameOver) return;
    if (cellId < 1 || cellId > g_cellCount) return;
    CellGameData *cd = &g_cellData[cellId-1];
    if (cd->state == STATE_REVEALED || cd->state == STATE_FLAGGED) return;
    if (cd->hasMine) {
        g_gameOver = 1;
        // 游戏结束：翻开所有地雷
        for (int i = 0; i < g_cellCount; ++i)
            if (g_cellData[i].hasMine) g_cellData[i].state = STATE_REVEALED;
        return;
    }
    cd->state = STATE_REVEALED;
    if (cd->adjacentMines == 0) {
        for (int k = 0; k < cd->neighborCount; ++k) {
            int nbId = cd->neighbors[k];
            if (nbId > 0) revealCell(nbId);
        }
    }
}

// 切换标记状态：隐藏 -> 标记 -> 隐藏
void toggleFlag(int cellId) {
    if (g_gameOver) return;
    if (cellId < 1 || cellId > g_cellCount) return;
    CellGameData *cd = &g_cellData[cellId-1];
    if (cd->state == STATE_REVEALED) return;
    if (cd->state == STATE_FLAGGED) cd->state = STATE_HIDDEN;
    else cd->state = STATE_FLAGGED;
}

// 胜利判定：所有非雷格子已翻开，且没有雷被翻开
int checkWin() {
    for (int i = 0; i < g_cellCount; ++i) {
        CellGameData *cd = &g_cellData[i];
        if (!cd->hasMine && cd->state != STATE_REVEALED) return 0;
        if (cd->hasMine && cd->state == STATE_REVEALED) return 0;
    }
    return 1;
}

// 根据难度模式计算雷数：简单16%，困难28%
int getMineCountForCurrentDifficulty() {
    if (g_cellCount <= 1) return 1;
    float ratio = (g_difficultyMode == 1) ? 0.28f : 0.16f;
    int mines = (int)std::round(g_cellCount * ratio);
    if (mines < 1) mines = 1;
    if (mines > g_cellCount - 1) mines = g_cellCount - 1;
    return mines;
}
