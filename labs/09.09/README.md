# 09.09 · NEON 微内核

研究级 · ARM64 · 模式 C　｜　先修 09.08

**目标**　用向量 FMA 累积多个输出行列。按实际运算量算吞吐，核对边角正确性。

## 讲义

一次标量广播乘加可同时更新四列。连续加载 B 能减少重排。

每个 k 步对四列做八次浮点运算，最后不足四列必须走安全路径。

**手算与反例**　N=5 时前四列组成完整向量，第五列单独计算。K=3 时这一行数学上共 30 FLOP。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F neon_mm(const F&a,const F&b,int m,int k,int n);
```

以 1×4 NEON 微内核实现紧密 FP32 行主序 GEMM，保留余列路径。

## 实验与验收

比较编译器自动向量化和显式内在函数，加入 N=3、4、5。

**先写下预测**　连续四列来自同一行的哪段 B 地址？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.09`。先读[公开验收用例](../../tests/cases/09.09.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

连续四列来自同一行的哪段 B 地址？

</details>

<details><summary>2 · 核心关系</summary>

每个 k 步对四列做八次浮点运算，最后不足四列必须走安全路径。

</details>

<details><summary>3 · 独立验证</summary>

按实际运算量算吞吐，核对边角正确性。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

以 pN+j 加载四项，以 A 的第 iK+p 个值广播累乘。

</details>

<details><summary>5 · 排错</summary>

只按完整向量计 FLOPs 会遗漏尾列。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
