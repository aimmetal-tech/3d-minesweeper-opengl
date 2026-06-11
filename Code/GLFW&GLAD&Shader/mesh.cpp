// ============================================================
// mesh.cpp — 正二十面体创建与网格细分
// ============================================================

#include "mesh.h"
#include <cmath>
#include <map>

// 获取边的规范化键值（小号在前），用于中点缓存
inline std::pair<int,int> edge_key(int a, int b) {
    return a < b ? std::make_pair(a,b) : std::make_pair(b,a);
}

Mesh createIcosahedron()
{
    Mesh m;
    const float t = (1.0f + std::sqrt(5.0f)) / 2.0f;
    // 正二十面体的12个顶点（归一化到单位球面）
    std::vector<glm::vec3> v = {
        glm::normalize(glm::vec3(-1,  t,  0)),
        glm::normalize(glm::vec3( 1,  t,  0)),
        glm::normalize(glm::vec3(-1, -t,  0)),
        glm::normalize(glm::vec3( 1, -t,  0)),
        glm::normalize(glm::vec3( 0, -1,  t)),
        glm::normalize(glm::vec3( 0,  1,  t)),
        glm::normalize(glm::vec3( 0, -1, -t)),
        glm::normalize(glm::vec3( 0,  1, -t)),
        glm::normalize(glm::vec3( t,  0, -1)),
        glm::normalize(glm::vec3( t,  0,  1)),
        glm::normalize(glm::vec3(-t,  0, -1)),
        glm::normalize(glm::vec3(-t,  0,  1))
    };
    // 正二十面体的20个三角面
    std::vector<std::array<int,3>> f = {
        {0,11,5},{0,5,1},{0,1,7},{0,7,10},{0,10,11},
        {1,5,9},{5,11,4},{11,10,2},{10,7,6},{7,1,8},
        {3,9,4},{3,4,2},{3,2,6},{3,6,8},{3,8,9},
        {4,9,5},{2,4,11},{6,2,10},{8,6,7},{9,8,1}
    };
    m.positions = v;
    m.faces = f;
    return m;
}

void subdivideMesh(const Mesh& in, Mesh& out, int subdivisions)
{
    out = in;
    for (int s = 0; s < subdivisions; ++s) {
        Mesh next;
        next.positions = out.positions;
        std::map<std::pair<int,int>, int> midpointCache;

        for (const auto& face : out.faces) {
            int v0 = face[0], v1 = face[1], v2 = face[2];

            // 获取或创建边中点
            auto getMid = [&](int a, int b)->int {
                auto key = edge_key(a,b);
                auto it = midpointCache.find(key);
                if (it != midpointCache.end()) return it->second;
                glm::vec3 pa = next.positions[a];
                glm::vec3 pb = next.positions[b];
                // 中点归一化到球面
                glm::vec3 m = glm::normalize((pa + pb) * 0.5f);
                next.positions.push_back(m);
                int idx = static_cast<int>(next.positions.size()) - 1;
                midpointCache[key] = idx;
                return idx;
            };

            int a = getMid(v0, v1);
            int b = getMid(v1, v2);
            int c = getMid(v2, v0);

            // 一个三角面细分为四个
            next.faces.push_back({v0, a, c});
            next.faces.push_back({a, v1, b});
            next.faces.push_back({c, b, v2});
            next.faces.push_back({a, b, c});
        }

        out = std::move(next);
    }
}
