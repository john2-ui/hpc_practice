# 12.04 · 行分布 GEMM

研究级 · ARM64 · 模式 C　｜　先修 12.03

**目标**　实现 B 广播与 A、C 行分布计算。对照串行结果，分解分发、计算和汇集。

## 讲义

行分布免去对 C 的跨秩归约，但所有进程都需访问 B。

行数乘 K 是 A 的元素计数，乘 N 才是 C 的计数。两组位移不能共用。

**手算与反例**　某秩从第 3 行开始，K=5、N=7，它的 A 位移是 15，C 位移是 21。

一个集合操作的总时间由落后进程决定。各秩先取本地时间差，再归约最大值，不跨进程相减绝对时间。在 M2 上多进程共享内存子系统，不能据此预测跨节点网络。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

F distributed(const F&a,const F&b,int m,int k,int n);
```

仅根秩持有紧密 A、B。所有秩传相同维度。Scatterv 行块、广播 B、Gatherv 后只有根返回 C，其余返回空。

## 实验与验收

分开记录分发、局部内核和汇集，加入 M 小于进程数的输入。

**先写下预测**　不同数组的元素步长是否相同？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=12.04`。先读[公开验收用例](../../tests/cases/12.04.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

不同数组的元素步长是否相同？

</details>

<details><summary>2 · 核心关系</summary>

两组位移不能共用。

</details>

<details><summary>3 · 独立验证</summary>

对照串行结果，分解分发、计算和汇集。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

生成两套 counts 与 displacements，按行分发 A、广播 B、按同一行界汇集 C。

</details>

<details><summary>5 · 排错</summary>

MPI_FLOAT 位移按元素，不是字节。

</details>

## 复盘与延伸

对照 MPI 标准的点对点、集合通信与非阻塞请求章节。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
