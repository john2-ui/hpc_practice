# 09.08 · 寄存器分块

研究级 · ARM64 · 模式 C　｜　先修 09.07

**目标**　实现标量微内核族并估算活跃寄存器。检查溢出读写与尺寸选择。

## 讲义

寄存器块用局部和替代频繁的 C 读写，能同时推进多条累加链。

标量累加器数量为 MR×NR，还要给地址、计数和输入留空间。

**手算与反例**　2×4 输出块有八个标量部分和。若输出只剩一行两列，则只有两项可以写回。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F register_mm(const F&a,const F&b,int m,int k,int n);
```

实现 2×4 局部输出块，K 遍历后再写回。

## 实验与验收

比较 2×4、4×4、4×8，在热循环内定位栈读写。

**先写下预测**　哪几个值需要贯穿整个 K 循环而保持活跃？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.08`。先读[公开验收用例](../../tests/cases/09.08.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

哪几个值需要贯穿整个 K 循环而保持活跃？

</details>

<details><summary>2 · 核心关系</summary>

标量累加器数量为 MR×NR，还要给地址、计数和输入留空间。

</details>

<details><summary>3 · 独立验证</summary>

检查溢出读写与尺寸选择。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

把累加器放在深度循环之前，循环结束后统一写回有效子矩形。

</details>

<details><summary>5 · 排错</summary>

源代码的局部数组不保证真的存于寄存器。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
