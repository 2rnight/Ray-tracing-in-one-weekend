# 阶段②：vec3 与 ray 测试

这些测试只提供输入和预期结果，不提供类的实现。不需要安装测试框架，不需要引入 CMake。

## 文件约定

自己在 `src/vec3.h` 中实现 `vec3`，在 `src/ray.h` 中实现 `ray`。两个头文件应能独立包含，并使用 include guard 或 `#pragma once` 防止重复定义。`ray.h` 自己包含 `vec3.h`。

可以像教程一样在头文件中实现；如果分离声明和定义，脚本也会自动编译 `src/vec3.cpp`、`src/ray.cpp`（存在时）。不要在这些文件中放 `main()`；测试文件已经各自提供入口。其他自定义 `.cpp` 依赖需要自行补到脚本或手动编译命令中。

脚本不会编译第一阶段的 `printpmm.cpp`，不会修改它或已有图片。

## 怎么运行

在项目根目录的 PowerShell 终端中执行：

```powershell
# 1. 只写完构造函数与 x/y/z 读取接口后，就能跑
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite basic

# 2. 完成 vec3 运算后（同时运行基础与完整 vec3 测试）
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite vec3

# 3. 完成 ray 后单独检测
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite ray

# 4. 最终全部检测；不传 Suite 时也默认 all
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run_stage2.ps1 -Suite all
```

`-ExecutionPolicy Bypass` 仅作用于此次启动的 PowerShell 进程，不修改系统的永久执行策略。脚本先使用 PATH 中的 g++，否则尝试本机已有的 `C:\Program Files\Mingw\bin\g++.exe`；可用 `-Compiler '完整编译器路径'` 指定其他 g++。

## 测试内容与接口

| 测试文件 | 用例数 | 检查内容 |
| --- | ---: | --- |
| `vec3_basic_tests.cpp` | 6 | 默认零值、三参数构造、分量顺序、负数和小数、const 读取、复制与赋值 |
| `vec3_tests.cpp` | 16 | const/可写下标、复制独立性、取负、加减、逐分量乘法、两侧数乘、除法、三种复合赋值、长度、点积、叉积、归一化、流输出 |
| `ray_tests.cpp` | 7 | 默认值、起点/方向保存、at(0)、正数/小数/负数参数、非单位方向、值持有、复制 |

需要与前面约定匹配的名称：

- `vec3()`、`vec3(double, double, double)`，`x()/y()/z()`；读取操作可用于 const 对象。
- 下标 0/1/2 可读取；非 const 对象的下标可以赋值。
- 一元 `-`；向量 `+`、`-`、逐分量 `*`；向量与数的双侧 `*`；向量除以数的 `/`。
- `+=`（向量）、`*=`（数）、`/=`（数）。
- `length()`、`length_squared()`、`dot(u, v)`、`cross(u, v)`、`unit_vector(v)`。
- `std::ostream << vec3` 输出三个以空白分隔的数字，支持链式输出；不强制空格或换行的具体布局。
- `point3` 是 `vec3` 的别名，供 `ray` 使用。`color` 别名不在这两个类的测试范围内，可以在后续 `color.h` 中定义。
- `ray()`、`ray(const point3&, const vec3&)`（等效的按值构造也可），以及 const 可调用的 `origin()`、`direction()`、`at(double)`。

不强制数组还是三个成员变量，不强制每个函数写在类内还是类外；但对外行为应一致。测试不会要求 `-=`, 下标越界处理、除零、零向量归一化、随机向量、反射或折射。ray 的负参数测试仅验证 at 的公式，不表示渲染时必须接受背向交点。

## 核心预期数据

- u=(1,2,3)，v=(4,5,6)：u+v=(5,7,9)，u-v=(-3,-3,-3)，dot=32，cross=(-3,6,-3)。
- (3,4,0)：长度=5，长度平方=25，单位向量=(0.6,0.8,0)。
- 起点=(1,2,3)，方向=(0,0,-2)：at(0)=(1,2,3)，at(1)=(1,2,1)，at(2.5)=(1,2,-2)。方向不自动归一化。

浮点比较使用 `1e-9 * max(1, |实际值|, |期望值|)` 容差，NaN/无穷视为失败。用例检查不会被 `NDEBUG` 关闭。

## 如何读结果

- `[NOT READY]`：缺少头文件；当前尚未创建类时，这是预期结果。
- `[COMPILE ERROR]`：所选测试需要的接口尚未实现、签名不匹配或其他编译/链接错误。此时没有运行测试，不算 PASS。
- `[PASS] 用例名`：该用例全部检查通过。
- `[FAIL] 用例名`：查看其附近的 expected/got 或解释；其余用例仍继续执行。
- 最后汇总通过数。退出码 0=全部通过，1=编译或测试失败，2=缺文件/编译器或脚本环境问题。

可执行文件放在 `output/stage2-tests/`。每次生成新名称，避免编译失败后误运行旧程序。

**全部通过是阶段②的功能验收证据，不会自动勾选里程碑。** 还需自己解释 const、引用、向量与点的含义，以及为什么 ray 的 t 不一定等于距离。
