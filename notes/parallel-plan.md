# 渲染器并行化实现路径

> 目的：记录并行化的实现顺序与检查点，代码由学习者自己完成。

## 背景

- 当前渲染是单线程：`camera` 的渲染循环逐行逐像素计算，并直接写入 `std::cout`。
- 机器为 2 核，线程数超过核心数通常不会加速，还会让系统（SSH、VS Code 服务端）响应变慢。
- 并行化的三个核心问题：**任务怎么切、随机数怎么隔离、输出怎么保序**。

## 第 0 步：建立基线

- 用 `std::chrono::steady_clock` 给渲染函数计时，记录单线程耗时。
- 用固定参数（如 400×225、10 spp）生成参考图，之后每一步都与它对比。

## 第 1 步：计算与输出分离

- 在 `camera`（`src/camera.h`）中增加 framebuffer（如 `std::vector<color>`），大小为 `image_width × image_height`。
- 渲染时把颜色写入 framebuffer，而不是直接 `write_color(std::cout, ...)`。
- 渲染结束后，按行顺序统一输出 PPM header 和像素。
- 检查点：串行结果与基线逐字节相同。

## 第 2 步：去掉全局随机数

- `random_double()`（`src/rtweekend.h`）使用全局 `std::rand()`，多线程并发调用存在数据竞争。
- 改造方向：
  - 每个线程持有独立的生成器（如 `std::mt19937`），种子由线程编号决定；
  - 或使用 `thread_local` 生成器；
  - 或把 RNG 作为参数传给 `ray_color`、`scatter`、`random_unit_vector`、`random_in_unit_disk` 等函数。
- 注意：`vec3::random()`、`random_in_unit_disk()` 等工具函数都要一起改，漏掉一个就会留下竞争。
- 检查点：固定种子下，串行结果可复现。

## 第 3 步：加入并行循环

- 把行循环（或以后的 tile 循环）分给多个线程。常见写法：
  - `std::thread` 手动分配：按行区间切分；
  - `std::atomic<int>` 计数器：线程每次领取一行，负载更均衡；
  - OpenMP：`#pragma omp parallel for schedule(dynamic)`，编译时加 `-fopenmp`。
- 每个线程只写自己负责的 framebuffer 行，避免使用锁。
- 进度输出（`std::clog`）只由主线程打印，或用原子计数器统计已完成行数。
- 编译选项：使用 `std::thread` 时加 `-pthread`；使用 OpenMP 时加 `-fopenmp`。

## 第 4 步：验证

- 正确性：并行结果与串行结果（相同 RNG 策略下）视觉一致；由于采样顺序不同，像素值会有小幅差异。
- 数据竞争：多次运行结果稳定；可用 `-fsanitize=thread` 编译检测。
- 加速比：同一组参数下对比不同线程数的耗时，记录线程数与加速比。

## 第 5 步：可选优化

- 动态 tile 切分（如 32×32 像素一块），适合复杂场景的负载均衡。
- BVH 加速结构：场景球数较多时，收益通常大于多线程，建议在并行化稳定后考虑。
- 分层采样：同样 spp 下减少噪点。

## 项目注意事项

- `camera::initialize()` 计算出的 `pixel00_loc`、`defocus_disk_u` 等成员在渲染期间只读，不要在线程中修改。
- `hittable_list`、`material` 为只读数据，可安全共享给多线程。
- 唯一需要隔离的共享可变状态是随机数生成器，先处理好它，其余并行化相对直接。

## 线程数建议（2 核机器）

- 不超过核心数，默认使用 `std::thread::hardware_concurrency()`（这里为 2）。
- 如需给系统留余量，可用 1 个线程，或配合 `nice -n 19` 降低渲染优先级。
- 用同一组参数对比 1、2、4 线程耗时，验证线程数超过核心数是否变慢。

## 服务器运行建议

```bash
nohup nice -n 19 ./你的程序 > out.ppm 2> log.txt &
```

- `nohup` 让进程脱离 SSH 会话；`nice -n 19` 让 sshd 等系统进程优先获得 CPU。
- 先用小分辨率和低 spp 测试耗时和内存，再逐步加大参数。
