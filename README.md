# 用 C++ 写一个小型光线追踪器

基于《Ray Tracing in One Weekend》第一本，通过一个规模可控、逐步可见成果的项目，从 Python 过渡到 C++。

## 学习背景与目标

已有 Python 编程经验，刷过 534 道题。重点不是重新学习循环和条件判断，而是练习：

- 定义自己的类，组织头文件和源文件；
- 理解引用、`const`、对象生命周期和所有权；
- 使用运算符重载、继承、虚函数、标准容器和智能指针；
- 编译、调试、测试一个持续增长的程序；
- 把向量、点积、球体求交、反射与折射等数学表达转成代码。

只做第一本，不要求一个周末完成，不同时维护 C 和 C++ 两个版本。

## 教程与参考

以下是本项目采用的学习资料（链接由项目需求提供）：

- [官方教程：Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
- [官方 GitHub 仓库](https://github.com/RayTracing/raytracing.github.io)

先自己新建项目实现，不克隆整套参考答案。官方代码用于事后对照，不把所有写法都视为最佳实践。

## 从这里开始

1. 阅读 [ROADMAP.md](ROADMAP.md)，了解六个里程碑与验收标准。
2. 查看 [PROGRESS.md](PROGRESS.md)，确认当前只推进一个目标。
3. 打开官方教程的输出图片部分。
4. 自己在 `src/` 编写程序，输出第一张 PPM 渐变图到 `output/`。
5. 保存编译命令、运行命令、实际结果与自己的解释，再请导航会话验收。

**当前状态（2026-12-06）：阶段①输出图片已验收通过；阶段②向量与射线待开始。详情见 PROGRESS.md。**

学习者已实现 `src/printpmm.cpp`；首次验收使用 MinGW g++ 6.3.0，通过 `std::ofstream` 直接输出 PPM。2026-12-06 按用户要求改为教程的 `std::cout` 标准输出方式，通过终端重定向保存图片，颜色逻辑保持不变，已编译并验证与原图一致。后续仍不预先提供整章实现或参考答案。

## 目录

```text
ray-tracing-in-one-weekend/
├── AGENTS.md       # 本项目中助手的导航与教学约定
├── README.md       # 项目入口
├── ROADMAP.md      # 六阶段路线及验收要求
├── PROGRESS.md     # 当前任务、证据与进度
├── src/            # 自己实现的 C++ 源码（初始为空）
├── tests/          # 阶段②测试用例、运行脚本与说明
├── output/         # 渲染产物与验收输出（忽略版本控制）
└── notes/          # 理解、实验与问题记录
```

## 阶段②测试入口

已提供 29 个测试用例和分阶段运行脚本，详见 [tests/README.md](tests/README.md)。自己实现 `src/vec3.h`、`src/ray.h` 后运行；不会预先提供这两个类的实现。

```powershell
# 先检测最小 vec3：构造函数与 x/y/z 读取
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite basic

# 完成两个类后运行全部测试
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite all
```

## 每节做三遍

1. **读懂目标：**先回答“这一节要给程序增加什么能力？”
2. **独立实现：**关掉代码示例后自己写；可以查询 C++ 语法和标准库。
3. **对照、解释、改动：**实现后对照参考，并做一次可解释的小实验。

随着相应概念出现，要能解释：为什么使用引用？为什么加 `const`？谁持有对象？参数变化为什么影响结果？不要在第一节强行引入后续概念。

“示例能运行”不等于“已经学会”。验收既看结果，也看解释与独立修改能力。
