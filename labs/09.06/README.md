# 09.06 · 多级分块

研究级 · ARM64 · 模式 C　｜　先修 09.05

**目标**　按三个维度切块并补齐余块路径。固定两个块长扫描第三个，记录工作集。

## 讲义

分块将一组输出和所需面板限制在可复用范围内，块太小也会引入控制成本。

活跃字节近似 4(bm×bk+bk×bn+bm×bn)，再留工作区余量。

**手算与反例**　块高 32、深 64、宽 16 时，三个活跃块合计约 14 KiB。放大一个维度只会扩大其中两块。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F tile_mm(const F&a,const F&b,int m,int k,int n,int bm,int bk,int bn);
```

三维独立正块长，紧密行主序。每个 K 子块累加到相同 C。

## 实验与验收

固定两个维度扫另一个，验证非整块与零内维，标注块大小和时间曲线。

**先写下预测**　K 分块后哪一块数据必须跨块保留？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.06`。先读[公开验收用例](../../tests/cases/09.06.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

K 分块后哪一块数据必须跨块保留？

</details>

<details><summary>2 · 核心关系</summary>

活跃字节近似 4(bm×bk+bk×bn+bm×bn)，再留工作区余量。

</details>

<details><summary>3 · 独立验证</summary>

固定两个块长扫描第三个，记录工作集。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

把清零放在最外层，内层边界各取起点加块长和真实维度的较小值。

</details>

<details><summary>5 · 排错</summary>

不要在每个 K 子块开始时清零输出。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
