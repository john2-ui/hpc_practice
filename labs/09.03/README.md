# 09.03 · 矩阵向量乘

研究级 · ARM64 · 模式 C　｜　先修 09.02

**目标**　实现转置和非转置 GEMV。检查非紧密行距，估算算术强度。

## 讲义

矩阵向量乘中每个矩阵元素通常只被消费一次，算术强度低。

忽略向量流量时每个浮点读 4 字节做两次运算，约 0.5 FLOP/B。

**手算与反例**　矩阵第一行 [1,2,3] 后有 −99 填充，第二行起点是 4 而不是 3。向量 [1,2,3] 的第一项输出应为 14。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F gemv(const F&a,int m,int n,int ld,const F&x,bool trans);
```

矩阵按行存放且 ld≥n。计算 A 或 Aᵀ 与向量的乘积，不把填充列当作数据。

## 实验与验收

改变长宽比和行距，比较两种转置路径与先显式转置再复用。

**先写下预测**　转置是改变布局还是改变读出坐标？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.03`。先读[公开验收用例](../../tests/cases/09.03.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

转置是改变布局还是改变读出坐标？

</details>

<details><summary>2 · 核心关系</summary>

忽略向量流量时每个浮点读 4 字节做两次运算，约 0.5 FLOP/B。

</details>

<details><summary>3 · 独立验证</summary>

检查非紧密行距，估算算术强度。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

保留物理索引不变，切换输出下标与向量下标。

</details>

<details><summary>5 · 排错</summary>

转置改变输出长度，不改变原矩阵物理行距。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
