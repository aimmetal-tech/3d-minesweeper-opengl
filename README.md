# 3D Sphere Minesweeper

基于 OpenGL 的 3D 球面扫雷游戏，使用正二十面体细分生成球面网格。

## 技术栈

- C++17
- OpenGL 3.3 (GLAD + GLFW)
- GLM 数学库
- Visual Studio 2022 (MSVC v143)

## 构建方式

1. 用 Visual Studio 2022 打开 `GLTest/GLTest.sln`
2. 选择 `Release | x64` 配置
3. 编译并运行 (Ctrl+F5)

## 游戏操作

- **左键拖拽**：旋转球面
- **左键点击**：翻开格子
- **右键点击**：标记/取消旗子
- **滚轮**：缩放
- **左/右方向键**：切换难度 (Easy/Hard)
- **空格键**：游戏结束后重新开始
- **ESC**：退出

## 项目结构

```
visualization/
├── Code/GLFW&GLAD&Shader/   # 源代码
│   ├── main.cpp             # 入口：初始化 + 主循环
│   ├── types.h              # 数据结构与全局状态
│   ├── mesh.h/cpp           # 球面网格生成
│   ├── game.h/cpp           # 扫雷游戏逻辑
│   ├── renderer.h/cpp       # 渲染与 Shader 管理
│   ├── skybox.h/cpp         # 天空盒
│   ├── overlay.h/cpp        # UI 覆盖层
│   └── input.h/cpp          # 输入处理
├── GLTest/                  # Visual Studio 解决方案
├── 3rdparty/                # 第三方库 (GLFW, GLAD, GLM, GLEW)
├── assets/skybox/           # 天空盒纹理
└── Data/                    # 数据文件
```

## 依赖

所有依赖已包含在 `3rdparty/` 目录中，无需额外安装。

- **GLFW** - 窗口管理与输入
- **GLAD** - OpenGL 函数加载
- **GLM** - 数学运算（矩阵、四元数）
- **GLEW** - 备用 GL 加载器（本项目不直接使用）
