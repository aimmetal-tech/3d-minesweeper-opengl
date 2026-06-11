#pragma once
// ============================================================
// game.h — 3D球面扫雷游戏逻辑
// ============================================================

#include "types.h"

// 根据格子中心坐标构建邻居关系（基于角度阈值）
void buildNeighbors();

// 在首次点击后布雷，firstCellId 为首次点击的格子（保证安全）
void initMines(int firstCellId);

// 翻开格子，若为雷则游戏结束；若相邻雷数为0则递归展开
void revealCell(int cellId);

// 切换格子的标记状态（隐藏 <-> 旗子）
void toggleFlag(int cellId);

// 检查是否所有非雷格子都已翻开（胜利条件）
int checkWin();

// 根据当前难度返回雷的数量
int getMineCountForCurrentDifficulty();
