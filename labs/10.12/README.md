# 10.12 · Linux 线程放置

研究级 · Linux · 模式 C　｜　先修 10.06

**目标**　用 OpenMP 绑定策略对照稀疏分区。记录实际放置、线程负载和无法绑定的情况。

## 讲义

绑定策略改变线程放置，实际可用 CPU 仍受进程允许集合约束。

比较 close 与 spread 时同时保留 OMP_PLACES、线程数和实际观测。

**手算与反例**　4 个线程落在两个虚拟 CPU 上，即使分到相同非零数也可能互相抢占。

在稀疏计算中，存储索引、访问向量和同步也消耗带宽。若每行长度不同，平均行长不能代表最慢线程。求解器应比较相同残差容差下的总成本，包含格式转换和预处理。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

pair<D,V> omp_mv(const CSR&a,const D&x);
```

Linux OpenMP 静态分区 SpMV，返回结果与每行执行时 CPU 编号。

## 实验与验收

用 OMP_PROC_BIND 的不同值启动独立进程，记录线程负载与迁移。

**先写下预测**　运行库实际使用了几条计算线程？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=10.12`。先读[公开验收用例](../../tests/cases/10.12.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

运行库实际使用了几条计算线程？

</details>

<details><summary>2 · 核心关系</summary>

比较 close 与 spread 时同时保留 OMP_PLACES、线程数和实际观测。

</details>

<details><summary>3 · 独立验证</summary>

记录实际放置、线程负载和无法绑定的情况。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

先用静态行分区，在诊断版写每行 CPU 编号，测速版去除记录。

</details>

<details><summary>5 · 排错</summary>

每行调用 sched_getcpu 有成本，另做无采样对照。

</details>

## 复盘与延伸

参读 Saad 的 Iterative Methods for Sparse Linear Systems。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
