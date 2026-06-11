#pragma once
// ============================================================
// mesh.h — 正二十面体创建与网格细分
// ============================================================

#include "types.h"

// 创建正二十面体（20个三角面，12个顶点）
Mesh createIcosahedron();

// 对网格进行递归细分，每次细分将每个三角面分为4个
void subdivideMesh(const Mesh& in, Mesh& out, int subdivisions);
