# 09.13 · Accelerate 对照

研究级 · macOS · 模式 C　｜　先修 09.09

**目标**　用相同布局和精度调用系统 GEMM。记录可核实的线程条件，区分系统级与单核结果。

## 讲义

成熟库可能选择不同指令、后端和线程配置。系统调用的成绩是该配置下的参照。

对齐精度、布局、α=1 和 β=0。用相同矩形尺寸和操作数计吞吐。

**手算与反例**　M=2、K=3、N=5 时三个行距依次是 3、5、5。错误地传入行数在方阵测试里可能不暴露。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F accelerate_mm(const F&a,const F&b,int m,int k,int n);
```

用 Accelerate cblas_sgemm 计算紧密行主序，处理零维度。

## 实验与验收

将冷启动、热运行及是否确认线程数分别列出，控制库调用外的内存准备。

**先写下预测**　API 期望的布局枚举与实际存储一致吗？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.13`。先读[公开验收用例](../../tests/cases/09.13.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

API 期望的布局枚举与实际存储一致吗？

</details>

<details><summary>2 · 核心关系</summary>

用相同矩形尺寸和操作数计吞吐。

</details>

<details><summary>3 · 独立验证</summary>

记录可核实的线程条件，区分系统级与单核结果。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

先用小非方阵验证 cblas_sgemm 参数，随后再增加规模。

</details>

<details><summary>5 · 排错</summary>

线程数不明时不能标为单核峰值。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
