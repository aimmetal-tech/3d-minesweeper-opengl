#pragma once
// ============================================================
// types.h — 全局数据结构、常量与外部状态声明
// ============================================================

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>
#include <array>

// ---- 格子状态常量 ----
#define STATE_HIDDEN   0  // 未翻开
#define STATE_REVEALED 1  // 已翻开
#define STATE_FLAGGED  2  // 已标记旗子

// ---- 操作类型常量 ----
#define ACTION_REVEAL       1  // 左键：翻开格子
#define ACTION_TOGGLE_FLAG  2  // 右键：标记/取消标记

// ---- 游戏数据 ----
struct CellGameData {
    int id;
    int state;
    int hasMine;
    int adjacentMines;
    int neighborCount;
    int neighbors[6]; // 每个格子最多6个邻居
};

// ---- 格子渲染信息 ----
struct CellInfo {
    int id;
    int startVertex;   // 在顶点数组中的起始位置
    int vertexCount;   // 该格子占有的顶点数
    glm::vec3 baseColor; // 基础颜色（按纬度渐变）
};

// ---- 网格数据 ----
struct Mesh {
    std::vector<glm::vec3> positions;
    std::vector<std::array<int,3>> faces;
};

// ---- 全局游戏状态 ----
extern CellGameData *g_cellData;
extern int g_cellCount;
extern int g_mineCount;
extern int g_gameOver;        // 0: 进行中, 1: 失败, 2: 胜利
extern int g_firstMove;       // 是否还未点击过
extern int g_difficultyMode;  // 0: 简单, 1: 困难

// ---- 全局渲染状态 ----
extern unsigned int displayProgram;
extern unsigned int pickProgram;
extern unsigned int skyboxProgram;
extern unsigned int overlayProgram;

extern unsigned int VAO_fill, VBO_fill;
extern unsigned int VAO_edges, VBO_edges;
extern unsigned int VAO_pick, VBO_pick;
extern unsigned int VAO_digits, VBO_digits;
extern unsigned int VAO_flags, VBO_flags;
extern unsigned int VAO_overlay, VBO_overlay;
extern unsigned int VAO_skybox, VBO_skybox;
extern unsigned int skyboxTexture;
extern unsigned int overlayTexture;
extern int overlayTextureState;
extern unsigned int difficultyOverlayTexture;
extern int difficultyOverlayMode;

extern int gTotalFillVertices;
extern int gEdgeVertexCount;
extern int gDigitVertexCount;
extern int gFlagVertexCount;
extern bool gSkyboxReady;

extern std::vector<CellInfo> gCells;
extern std::vector<float> g_positions;
extern std::vector<float> g_colors;
extern std::vector<float> g_pickColors;
extern std::vector<glm::vec3> g_cellCenters;

// ---- 相机 / 交互状态 ----
extern glm::vec3 cameraUp;
extern float deltaTime, lastFrame;
extern float cameraDistance;
extern bool isDragging;
extern bool dragMoved;
extern double dragStartX, dragStartY;
extern float dragThreshold;
extern glm::vec3 lastSphereVec;
extern glm::quat currRotation;
