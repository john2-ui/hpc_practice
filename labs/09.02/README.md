# 09.02 · BLAS 向量层

研究级 · ARM64 · 模式 C　｜　先修 09.01

**目标**　实现带步长的缩放、AXPY 和点积。覆盖非单位步长与空向量，报告有效带宽。

## 讲义

步长让子向量不必复制却损失连续性。保持未选位置不变是接口语义的一部分。

最后读到的下标为 (n−1)s；n=0 时不读任何元素。

**手算与反例**　x=[1,9,2]、y=[3,8,4]、步长 2 时原点积为 11。α=3 后 y 应为 [6,8,10]。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

pair<F,float> level1(const F&x,F y,int n,int sx,int sy,float alpha);
```

取正步长 sx、sy 的 n 项，先用原值做点积，再按 y←y+αx 更新，返回完整 y 和点积。另实现缩放。

## 实验与验收

从 1 到 32 扫步长，对比融合与分开执行，报告有效带宽。

**先写下预测**　第二个物理位置是否该被改动？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.02`。先读[公开验收用例](../../tests/cases/09.02.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

第二个物理位置是否该被改动？

</details>

<details><summary>2 · 核心关系</summary>

最后读到的下标为 (n−1)s；n=0 时不读任何元素。

</details>

<details><summary>3 · 独立验证</summary>

覆盖非单位步长与空向量，报告有效带宽。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

先读取两个原操作数并累加点积，再写回更新值。

</details>

<details><summary>5 · 排错</summary>

先更新后求点积会多出 α||x||²。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
