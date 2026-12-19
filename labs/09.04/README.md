# 09.04 · GEMM 契约

研究级 · ARM64 · 模式 C　｜　先修 09.01

**目标**　实现含缩放系数和前导维度的朴素参考。覆盖零尺寸、零系数、非方阵与填充区。

## 讲义

乘以零不等于可以安全读取未初始化元素，NaN×0 仍是 NaN。

先按系数决定可读集合；K 为零时仅应用 β 缩放。

**手算与反例**　A=[2,1]、B=[3,4]ᵀ、C=5，α=2、β=3 时结果为 35。若 β 改成 0 且原 C 为 NaN，目标仍应为 20。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F contract_mm(const F&a,const F&b,int m,int k,int n,F c,int lda,int ldb,int ldc,float alpha,float beta);
```

行主序 C←αAB+βC，三大行距单位为元素，保留填充。α=0 不读 A/B，β=0 不读旧 C。

## 实验与验收

使用 NaN 填充、空维度、不同 ld 与特殊系数构造判据。

**先写下预测**　当系数为零，原缓冲是否可读？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.04`。先读[公开验收用例](../../tests/cases/09.04.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

当系数为零，原缓冲是否可读？

</details>

<details><summary>2 · 核心关系</summary>

先按系数决定可读集合；K 为零时仅应用 β 缩放。

</details>

<details><summary>3 · 独立验证</summary>

覆盖零尺寸、零系数、非方阵与填充区。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

在读旧 C 之前判断 β，α 为零时跳过整个点积。

</details>

<details><summary>5 · 排错</summary>

只检查有效矩形会漏掉对填充区的破坏。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
