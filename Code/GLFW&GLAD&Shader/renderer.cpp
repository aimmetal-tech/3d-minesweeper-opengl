// ============================================================
// renderer.cpp — Shader 编译、GL 资源管理、格子渲染
// ============================================================

#include "renderer.h"
#include "game.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <cmath>

// 编译着色器
static GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024] = {};
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "Shader compile failed: " << infoLog << "\n";
    }
    return shader;
}

// 编译并链接着色器程序
GLuint createProgram(const char* vertexSource, const char* fragmentSource) {
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[1024] = {};
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "Program link failed: " << infoLog << "\n";
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return program;
}

// ID 编码为 RGB 颜色
glm::vec3 encodeIdColor(int id) {
    int r = id & 0xFF;
    int g = (id >> 8) & 0xFF;
    int b = (id >> 16) & 0xFF;
    return glm::vec3(r / 255.0f, g / 255.0f, b / 255.0f);
}

// RGB 颜色解码为 ID
int decodeIdColor(unsigned char rgb[3]) {
    return rgb[0] + (rgb[1] << 8) + (rgb[2] << 16);
}

// 更新填充 VBO：将顶点位置和颜色交织上传
void updateFillVBO() {
    int vertexCount = static_cast<int>(g_positions.size() / 3);
    std::vector<float> interleaved;
    interleaved.reserve(vertexCount * 6);
    for (int i = 0; i < vertexCount; ++i) {
        interleaved.push_back(g_positions[i*3 + 0]);
        interleaved.push_back(g_positions[i*3 + 1]);
        interleaved.push_back(g_positions[i*3 + 2]);
        if ((int)g_colors.size() >= i*3 + 3) {
            interleaved.push_back(g_colors[i*3 + 0]);
            interleaved.push_back(g_colors[i*3 + 1]);
            interleaved.push_back(g_colors[i*3 + 2]);
        } else {
            interleaved.push_back(0.5f); interleaved.push_back(0.5f); interleaved.push_back(0.5f);
        }
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO_fill);
    glBufferData(GL_ARRAY_BUFFER, interleaved.size() * sizeof(float), interleaved.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// 构建七段数字和旗子的几何体
void buildDigitsAndFlags() {
    std::vector<float> digitVerts;
    std::vector<float> flagVerts;

    // 七段显示器各段的位置定义（归一化坐标）
    const std::array<std::pair<glm::vec2,glm::vec2>,7> segPos = {{
        std::make_pair(glm::vec2(-0.35f,0.6f), glm::vec2(0.35f,0.6f)),     // 上
        std::make_pair(glm::vec2(0.35f,0.6f), glm::vec2(0.35f,0.05f)),     // 右上
        std::make_pair(glm::vec2(0.35f,0.05f), glm::vec2(0.35f,-0.5f)),    // 右下
        std::make_pair(glm::vec2(-0.35f,-0.5f), glm::vec2(0.35f,-0.5f)),   // 下
        std::make_pair(glm::vec2(-0.35f,0.05f), glm::vec2(-0.35f,-0.5f)),  // 左下
        std::make_pair(glm::vec2(-0.35f,0.6f), glm::vec2(-0.35f,0.05f)),   // 左上
        std::make_pair(glm::vec2(-0.35f,0.05f), glm::vec2(0.35f,0.05f))    // 中
    }};
    // 数字0-9的七段映射（1=亮，0=灭）
    const std::array<std::array<int,7>,10> digitMap = {{
        std::array<int,7>{1,1,1,1,1,1,0}, // 0
        std::array<int,7>{0,1,1,0,0,0,0}, // 1
        std::array<int,7>{1,1,0,1,1,0,1}, // 2
        std::array<int,7>{1,1,1,1,0,0,1}, // 3
        std::array<int,7>{0,1,1,0,0,1,1}, // 4
        std::array<int,7>{1,0,1,1,0,1,1}, // 5
        std::array<int,7>{1,0,1,1,1,1,1}, // 6
        std::array<int,7>{1,1,1,0,0,0,0}, // 7
        std::array<int,7>{1,1,1,1,1,1,1}, // 8
        std::array<int,7>{1,1,1,1,0,1,1}  // 9
    }};

    for (int ci = 0; ci < g_cellCount; ++ci) {
        CellGameData &cd = g_cellData[ci];
        glm::vec3 center = g_cellCenters[ci];
        glm::vec3 n = glm::normalize(center);
        // 计算切线和副切线坐标系
        glm::vec3 tangent = glm::normalize(
            std::abs(n.y) < 0.999f
                ? glm::cross(glm::vec3(0.0f,1.0f,0.0f), n)
                : glm::cross(glm::vec3(1.0f,0.0f,0.0f), n));
        glm::vec3 bitangent = glm::normalize(glm::cross(n, tangent));
        glm::vec3 base = glm::normalize(center) * 1.0007f;

        // 已翻开且相邻雷数 > 0：绘制数字
        if (cd.state == STATE_REVEALED && cd.adjacentMines > 0) {
            int num = cd.adjacentMines;
            if (num < 0) num = 0;
            if (num > 9) num = 9;
            const auto &map = digitMap[num % 10];
            float scale = 0.11f;
            float halfWidth = 0.018f;
            glm::vec3 segColor = glm::vec3(0.02f, 0.02f, 0.02f);

            for (int s = 0; s < 7; ++s) {
                if (map[s] == 0) continue;
                glm::vec2 a2 = segPos[s].first * scale;
                glm::vec2 b2 = segPos[s].second * scale;
                glm::vec3 A = base + tangent * a2.x + bitangent * a2.y;
                glm::vec3 B = base + tangent * b2.x + bitangent * b2.y;
                glm::vec2 dir2 = b2 - a2;
                glm::vec2 perp2 = glm::normalize(glm::vec2(-dir2.y, dir2.x));
                glm::vec3 perpWorld = (tangent * perp2.x + bitangent * perp2.y) * halfWidth;
                glm::vec3 v0 = A - perpWorld;
                glm::vec3 v1 = A + perpWorld;
                glm::vec3 v2 = B + perpWorld;
                glm::vec3 v3 = B - perpWorld;
                // 两个三角形组成一个矩形段
                auto pushVert = [&](const glm::vec3& v) {
                    digitVerts.push_back(v.x); digitVerts.push_back(v.y); digitVerts.push_back(v.z);
                    digitVerts.push_back(segColor.r); digitVerts.push_back(segColor.g); digitVerts.push_back(segColor.b);
                };
                pushVert(v0); pushVert(v1); pushVert(v2);
                pushVert(v0); pushVert(v2); pushVert(v3);
            }
        }

        // 已标记：绘制红色旗子
        if (cd.state == STATE_FLAGGED) {
            glm::vec3 poleBottom = base + tangent * (-0.03f) + bitangent * 0.0f;
            glm::vec3 poleTop = base + tangent * (-0.03f) + bitangent * 0.11f;
            glm::vec3 flagA = poleTop + tangent * 0.04f + bitangent * -0.03f;
            glm::vec3 flagB = poleTop + tangent * 0.09f + bitangent * 0.02f;
            glm::vec3 poleColor = glm::vec3(0.15f,0.08f,0.02f);
            glm::vec3 flagColor = glm::vec3(0.9f, 0.12f, 0.12f);

            auto pushFlagVert = [&](const glm::vec3& v, const glm::vec3& c) {
                flagVerts.push_back(v.x); flagVerts.push_back(v.y); flagVerts.push_back(v.z);
                flagVerts.push_back(c.r); flagVerts.push_back(c.g); flagVerts.push_back(c.b);
            };
            // 旗杆
            glm::vec3 pA = poleBottom + tangent * -0.008f;
            glm::vec3 pB = poleBottom + tangent * 0.008f;
            glm::vec3 pC = poleTop + tangent * 0.008f;
            glm::vec3 pD = poleTop + tangent * -0.008f;
            pushFlagVert(pA, poleColor); pushFlagVert(pB, poleColor); pushFlagVert(pC, poleColor);
            pushFlagVert(pA, poleColor); pushFlagVert(pC, poleColor); pushFlagVert(pD, poleColor);
            // 旗面
            pushFlagVert(flagA, flagColor); pushFlagVert(flagB, flagColor); pushFlagVert(poleTop, flagColor);
        }
    }

    // 上传数字顶点数据
    gDigitVertexCount = (int)(digitVerts.size() / 6);
    glBindVertexArray(VAO_digits);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_digits);
    if (!digitVerts.empty()) glBufferData(GL_ARRAY_BUFFER, digitVerts.size() * sizeof(float), digitVerts.data(), GL_STATIC_DRAW);
    else glBufferData(GL_ARRAY_BUFFER, 1, nullptr, GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0); glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float))); glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // 上传旗子顶点数据
    gFlagVertexCount = (int)(flagVerts.size() / 6);
    glBindVertexArray(VAO_flags);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_flags);
    if (!flagVerts.empty()) glBufferData(GL_ARRAY_BUFFER, flagVerts.size() * sizeof(float), flagVerts.data(), GL_STATIC_DRAW);
    else glBufferData(GL_ARRAY_BUFFER, 1, nullptr, GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0); glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float))); glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

// 格子颜色定义
static const std::array<glm::vec3, 10> numberColors = {{
    glm::vec3(0.06f, 0.06f, 0.06f), // 0
    glm::vec3(0.06f, 0.7f, 0.06f),  // 1 -> 绿色
    glm::vec3(0.06f, 0.45f, 0.95f), // 2 -> 蓝色
    glm::vec3(1.00f, 0.45f, 0.06f), // 3 -> 橙色
    glm::vec3(0.6f, 0.06f, 0.6f),   // 4 -> 紫色
    glm::vec3(0.65f, 0.28f, 0.18f), // 5 -> 棕色
    glm::vec3(0.06f, 0.7f, 0.7f),   // 6 -> 青色
    glm::vec3(0.08f, 0.08f, 0.08f), // 7 -> 近黑
    glm::vec3(0.15f, 0.15f, 0.15f), // 8 -> 深灰
    glm::vec3(0.12f, 0.12f, 0.12f)  // 9 -> 深灰2
}};

// 更新格子颜色，并重建数字/旗帜几何体
void updateCellVisuals() {
    if (g_cellCount == 0) return;
    int vertexCount = static_cast<int>(g_positions.size() / 3);
    if ((int)g_colors.size() != vertexCount * 3) g_colors.assign(vertexCount * 3, 0.0f);

    for (int i = 0; i < g_cellCount; ++i) {
        CellGameData *cd = &g_cellData[i];
        CellInfo &ci = gCells[i];
        glm::vec3 color;
        if (cd->state == STATE_REVEALED) {
            if (cd->hasMine) {
                color = glm::vec3(1.0f,0.6f,0.6f); // 地雷背景：浅红
            } else {
                int num = cd->adjacentMines;
                if (num == 0) {
                    color = glm::vec3(0.35f, 0.35f, 0.35f); // 空格子：深灰
                } else {
                    // 数字背景色与基础色混合
                    int idx = glm::clamp(num, 0, 9);
                    glm::vec3 nc = numberColors[idx];
                    color = nc * 0.85f + ci.baseColor * 0.15f;
                }
            }
        } else if (cd->state == STATE_FLAGGED) {
            color = ci.baseColor * 0.85f; // 标记状态：略暗
        } else {
            color = ci.baseColor;
        }
        for (int vi = 0; vi < ci.vertexCount; ++vi) {
            int idx = (ci.startVertex + vi) * 3;
            g_colors[idx + 0] = color.r;
            g_colors[idx + 1] = color.g;
            g_colors[idx + 2] = color.b;
        }
    }
    updateFillVBO();
    buildDigitsAndFlags();
}

// 从网格构建完整格子数据
void buildCells(const Mesh& mesh, float radius) {
    const auto& positions = mesh.positions;
    const auto& faces = mesh.faces;

    // 计算每个面的中心点
    std::vector<glm::vec3> faceCenters(faces.size());
    for (size_t i = 0; i < faces.size(); ++i) {
        glm::vec3 c = (positions[faces[i][0]] + positions[faces[i][1]] + positions[faces[i][2]]) / 3.0f;
        faceCenters[i] = glm::normalize(c) * radius;
    }

    // 构建每个顶点的邻接面列表
    std::vector<std::vector<int>> adjFaces(positions.size());
    for (size_t fi = 0; fi < faces.size(); ++fi) {
        for (int k = 0; k < 3; ++k) adjFaces[faces[fi][k]].push_back(static_cast<int>(fi));
    }

    g_positions.clear(); g_colors.clear(); g_pickColors.clear();
    gCells.clear(); g_cellCenters.clear();
    std::vector<float> edgeInterleaved;

    const float equatorThreshold = 0.10f;
    const glm::vec3 equatorColor = glm::vec3(0.88f, 0.88f, 0.88f);

    int nextId = 1;
    for (size_t vi = 0; vi < positions.size(); ++vi) {
        auto& af = adjFaces[vi];
        if (af.empty()) continue;
        glm::vec3 n = glm::normalize(positions[vi]);
        // 计算切线和副切线
        glm::vec3 tangent = glm::normalize(
            std::abs(n.y) < 0.999f
                ? glm::cross(glm::vec3(0.0f,1.0f,0.0f), n)
                : glm::cross(glm::vec3(1.0f,0.0f,0.0f), n));
        glm::vec3 bitangent = glm::normalize(glm::cross(n, tangent));

        // 按角度排序邻接面
        std::vector<std::pair<float,int>> angleIdx;
        angleIdx.reserve(af.size());
        for (int fi : af) {
            glm::vec3 fc = glm::normalize(faceCenters[fi]);
            float x = glm::dot(fc, tangent);
            float y = glm::dot(fc, bitangent);
            float ang = std::atan2(y, x);
            angleIdx.push_back({ang, fi});
        }
        std::sort(angleIdx.begin(), angleIdx.end(),
            [](const std::pair<float,int>& a, const std::pair<float,int>& b){ return a.first < b.first; });

        // 构建多边形
        std::vector<glm::vec3> poly;
        poly.reserve(af.size());
        for (size_t k = 0; k < angleIdx.size(); ++k)
            poly.push_back(glm::normalize(faceCenters[angleIdx[k].second]) * radius);

        if (af.size() == 6 || af.size() == 5) {
            // 计算质心
            glm::vec3 centroid(0.0f);
            for (const auto& p : poly) centroid += p;
            centroid = glm::normalize(centroid);

            // 根据纬度计算基础颜色（赤道亮，两极渐变）
            float ny = centroid.y;
            glm::vec3 color;
            if (std::fabs(ny) < equatorThreshold) color = equatorColor;
            else if (ny > equatorThreshold) {
                float t = (ny - equatorThreshold) / (1.0f - equatorThreshold);
                float v = 0.84f + 0.12f * t;
                color = glm::vec3(v, v, v);
            } else {
                float t = (-ny - equatorThreshold) / (1.0f - equatorThreshold);
                float gg = 0.76f - 0.08f * t;
                color = glm::vec3(gg, gg, gg);
            }

            int startVertex = static_cast<int>(g_positions.size() / 3);
            int added = 0;
            const glm::vec3 edgeColor(0.05f, 0.05f, 0.05f);
            const float edgeOffset = 1.0015f;

            // 将多边形三角化（扇形分解）
            for (size_t k = 0; k < poly.size(); ++k) {
                const glm::vec3& p1 = poly[k];
                const glm::vec3& p2 = poly[(k+1)%poly.size()];
                auto push = [&](const glm::vec3& p) {
                    g_positions.push_back(p.x); g_positions.push_back(p.y); g_positions.push_back(p.z);
                };
                push(centroid); push(p1); push(p2); added += 3;

                // 边线
                glm::vec3 e1 = glm::normalize(p1) * edgeOffset;
                glm::vec3 e2 = glm::normalize(p2) * edgeOffset;
                edgeInterleaved.push_back(e1.x); edgeInterleaved.push_back(e1.y); edgeInterleaved.push_back(e1.z);
                edgeInterleaved.push_back(edgeColor.r); edgeInterleaved.push_back(edgeColor.g); edgeInterleaved.push_back(edgeColor.b);
                edgeInterleaved.push_back(e2.x); edgeInterleaved.push_back(e2.y); edgeInterleaved.push_back(e2.z);
                edgeInterleaved.push_back(edgeColor.r); edgeInterleaved.push_back(edgeColor.g); edgeInterleaved.push_back(edgeColor.b);
            }

            // 为拾取缓冲区设置颜色
            glm::vec3 pickColor = encodeIdColor(nextId);
            for (int i = 0; i < added; ++i) {
                g_pickColors.push_back(pickColor.r); g_pickColors.push_back(pickColor.g); g_pickColors.push_back(pickColor.b);
                g_colors.push_back(color.r); g_colors.push_back(color.g); g_colors.push_back(color.b);
            }

            CellInfo ci;
            ci.id = nextId++;
            ci.startVertex = startVertex;
            ci.vertexCount = added;
            ci.baseColor = color;
            gCells.push_back(ci);
            g_cellCenters.push_back(centroid);
        }
    }

    gTotalFillVertices = static_cast<int>(g_positions.size() / 3);

    // 初始化游戏数据
    g_cellCount = static_cast<int>(gCells.size());
    if (g_cellData) { delete [] g_cellData; g_cellData = NULL; }
    if (g_cellCount > 0) {
        g_cellData = new CellGameData[g_cellCount];
        for (int i = 0; i < g_cellCount; ++i) {
            CellGameData &cd = g_cellData[i];
            cd.id = i+1; cd.state = STATE_HIDDEN; cd.hasMine = 0;
            cd.adjacentMines = 0; cd.neighborCount = 0;
            std::memset(cd.neighbors, 0, sizeof(cd.neighbors));
        }
        buildNeighbors();
    }
    updateCellVisuals();

    // 上传拾取缓冲区 VBO
    std::vector<float> pickInterleaved;
    pickInterleaved.reserve(gTotalFillVertices * 6);
    for (int i = 0; i < gTotalFillVertices; ++i) {
        pickInterleaved.push_back(g_positions[i*3 + 0]);
        pickInterleaved.push_back(g_positions[i*3 + 1]);
        pickInterleaved.push_back(g_positions[i*3 + 2]);
        pickInterleaved.push_back(g_pickColors[i*3 + 0]);
        pickInterleaved.push_back(g_pickColors[i*3 + 1]);
        pickInterleaved.push_back(g_pickColors[i*3 + 2]);
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO_pick);
    glBufferData(GL_ARRAY_BUFFER, pickInterleaved.size() * sizeof(float), pickInterleaved.data(), GL_STATIC_DRAW);

    // 上传边线 VBO
    gEdgeVertexCount = static_cast<int>(edgeInterleaved.size() / 6);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_edges);
    if (!edgeInterleaved.empty())
        glBufferData(GL_ARRAY_BUFFER, edgeInterleaved.size() * sizeof(float), edgeInterleaved.data(), GL_STATIC_DRAW);
    else glBufferData(GL_ARRAY_BUFFER, 1, nullptr, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
