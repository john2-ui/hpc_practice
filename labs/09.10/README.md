# 09.10 · 汇编调度

研究级 · ARM64 · 模式 C　｜　先修 09.09

**目标**　手写一个 AArch64 微内核并交错装载与计算。同布局对照 Intrinsics，解释指令差异。

## 讲义

汇编允许控制调度，但过窄的单累加链容易受依赖延迟限制。

加法目标同时是输入，必须声明读写寄存器。将两组 B 预先加载可尝试掩盖等待。

**手算与反例**　设当前输出向量为 [1,1,1,1]，广播 2 后与 [1,2,3,4] 乘加，输出应为 [3,5,7,9]。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F asm_mm(const F&a,const F&b,int m,int k,int n);
```

AArch64 内联或独立汇编实现 1×4 乘加，保留列尾与 K=0。

## 实验与验收

先对齐 09.09 布局，再交错两路装载和计算，列出指令差异。

**先写下预测**　目标向量在汇编开始时是否有有效数据？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.10`。先读[公开验收用例](../../tests/cases/09.10.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

目标向量在汇编开始时是否有有效数据？

</details>

<details><summary>2 · 核心关系</summary>

将两组 B 预先加载可尝试掩盖等待。

</details>

<details><summary>3 · 独立验证</summary>

同布局对照 Intrinsics，解释指令差异。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

指定读写约束，用 .4s 选择四个单精度通道，再检查编译器是否插入多余移动。

</details>

<details><summary>5 · 排错</summary>

出现相同 FMLA 并不保证整个循环的加载顺序也相同。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
