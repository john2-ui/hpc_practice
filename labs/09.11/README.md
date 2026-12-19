# 09.11 · 并行划分

研究级 · ARM64 · 模式 C　｜　先修 09.09

**目标**　实现输出块分配和共享只读面板。检查并发写区间，测量线程扩展与打包复用。

## 讲义

拆 K 会产生多个部分和及额外归约，拆输出通常更容易免锁。

线程 t 的输出区为 [floor(tM/p),floor((t+1)M/p))。

**手算与反例**　M=2、线程数 3 时一个分区为空。空线程不可写其他线程负责的输出，也不应重复创建共享面板。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F threaded_mm(const F&a,const F&b,int m,int k,int n,int threads);
```

按输出行并行，每个工作线程独占 C 区间，共用只读 B 面板。

## 实验与验收

扫描线程数及面板准备次数，分别计准备与计算。

**先写下预测**　如何证明写地址集合两两不交？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.11`。先读[公开验收用例](../../tests/cases/09.11.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

如何证明写地址集合两两不交？

</details>

<details><summary>2 · 核心关系</summary>

线程 t 的输出区为 [floor(tM/p),floor((t+1)M/p))。

</details>

<details><summary>3 · 独立验证</summary>

检查并发写区间，测量线程扩展与打包复用。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

按行边界切割，所有线程只读 B，在进入并行区前完成共享准备。

</details>

<details><summary>5 · 排错</summary>

M 小于线程数时部分工人空闲，扩展上限由活跃分区决定。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
