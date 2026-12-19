# 09.05 · 循环顺序

研究级 · ARM64 · 模式 C　｜　先修 09.04

**目标**　实现三种循环次序和局部累加。用相同布局识别连续访问与写回代价。

## 讲义

把 j 放到最内层能让 B 和 C 连续。k 在最外层可能反复遍历整个 C。

一次更新的下标为 iK+p、pN+j、iN+j。逐个写出内循环的地址增量。

**手算与反例**　当 N=1024 时，沿 k 访问 B 的地址间隔为 4096 字节，沿 j 则仅隔 4 字节。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F ordering(const F&a,const F&b,int m,int k,int n,int order);
```

紧密行主序，模式 0、1、2 依次为 ijk、ikj、kij。返回 m×n。

## 实验与验收

同算术量改变 M、N 的比例，记录编译器向量化和回写路径。

**先写下预测**　哪条循环使 B 的相邻元素成为连续访问？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.05`。先读[公开验收用例](../../tests/cases/09.05.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

哪条循环使 B 的相邻元素成为连续访问？

</details>

<details><summary>2 · 核心关系</summary>

逐个写出内循环的地址增量。

</details>

<details><summary>3 · 独立验证</summary>

用相同布局识别连续访问与写回代价。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

提取固定的 A 标量，在 j 循环内更新整行 C。

</details>

<details><summary>5 · 排错</summary>

调换循环后 C 若未清零会积入上次结果。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
