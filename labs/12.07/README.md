# 12.07 · Roofline

研究级 · ARM64 · 模式 C　｜　先修 12.04

**目标**　实测本地带宽与计算基线，估算字节下界。区分本地内核上界、进程通信和实测总时间。

## 讲义

Roofline 用算术强度区分带宽限制和计算限制。实测参考只是当前基准下的包络，其他内核可以超过它。

I=F/Q，P≤min(Ppeak,B×I)。分布式通信时间需在本地模型之外处理。

**手算与反例**　20 GFLOP/s、5 GB/s 时屋脊点为 4 FLOP/B。若任务只有 2 FLOP/B，带宽侧参考是 10 GFLOP/s。

一个集合操作的总时间由落后进程决定。各秩先取本地时间差，再归约最大值，不跨进程相减绝对时间。在 M2 上多进程共享内存子系统，不能据此预测跨节点网络。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

double roof(double gflops,double bandwidth,double flops,double bytes);
```

输入实测参考 GFLOP/s、十进制 GB/s、运算数与字节数，返回较低上界。字节、参考值须正，运算量非负。

## 实验与验收

同时报告有效字节下界和实际配置的操作数，校准本地峰值后解释观测差距。

**先写下预测**　单位换算里有没有混用 GiB 和 GB？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=12.07`。先读[公开验收用例](../../tests/cases/12.07.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

单位换算里有没有混用 GiB 和 GB？

</details>

<details><summary>2 · 核心关系</summary>

分布式通信时间需在本地模型之外处理。

</details>

<details><summary>3 · 独立验证</summary>

区分本地内核上界、进程通信和实测总时间。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

把强度乘以带宽，与实测算术参考取较小值，再另计通信。

</details>

<details><summary>5 · 排错</summary>

用理论最少字节会高估强度，不可称为实测总线流量。

</details>

## 复盘与延伸

对照 MPI 标准的点对点、集合通信与非阻塞请求章节。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
