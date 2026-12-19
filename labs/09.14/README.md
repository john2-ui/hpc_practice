# 09.14 · Linux 页行为

研究级 · Linux · 模式 C　｜　先修 09.07

**目标**　对打包缓冲区做预触页和按需触页对照。用缺页数据区分准备成本与重复调用成本。

## 讲义

复用缓冲区时，首次触页延迟常被误算成打包算法成本。

分别记录准备时间 T₀、首次写 T₁、重复写 T₂。R 次总成本近似 T₀+T₁+(R−1)T₂。

**手算与反例**　预触页若花 1 ms、首次写由 1.2 ms 降到 0.3 ms，总首调用反而多 0.1 ms。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

W touch_buffer(bool warm);
```

映射 8 MiB 缓冲，可选提前每页写入。返回连续两轮完整写的次缺页增量。

## 实验与验收

以真实矩阵打包替换填充，按两种策略重测。

**先写下预测**　把哪段时间挪到了准备阶段？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.14`。先读[公开验收用例](../../tests/cases/09.14.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

把哪段时间挪到了准备阶段？

</details>

<details><summary>2 · 核心关系</summary>

R 次总成本近似 T₀+T₁+(R−1)T₂。

</details>

<details><summary>3 · 独立验证</summary>

用缺页数据区分准备成本与重复调用成本。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

分别创建映射，采集各自首次和重复写前后的缺页差，测完解除映射。

</details>

<details><summary>5 · 排错</summary>

来宾次缺页不是硬件 TLB 未命中数。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
