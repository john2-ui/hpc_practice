# 10.10 · 预条件

研究级 · ARM64 · 模式 C　｜　先修 10.09

**目标**　加入对角预条件和非均匀系数样例。比较相同容差下的总耗时与迭代次数。

## 讲义

预条件器用便宜的近似逆改变谱分布。对角全等时，简单缩放可能没有收益。

置 z=D⁻¹r，α=(rᵀz)/(pᵀAp)，β 使用新旧 rᵀz 之比。

**手算与反例**　若 A=diag(1,100)，用其对角作预条件可将两维缩到同一尺度；若对角全为 4，则仅有统一缩放。

在稀疏计算中，存储索引、访问向量和同步也消耗带宽。若每行长度不同，平均行长不能代表最慢线程。求解器应比较相同残差容差下的总成本，包含格式转换和预处理。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

tuple<D,int,double> solver(const CSR&a,const D&b,double eps,int limit,bool pre);
```

在 10.09 入口加入 pre=true 的 Jacobi 预条件，检查对角正值。

## 实验与验收

比较常系数与跨数量级对角的 SPD 矩阵，单列准备时间与迭代步数。

**先写下预测**　预处理是否改变了不同方向之间的比例？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=10.10`。先读[公开验收用例](../../tests/cases/10.10.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

预处理是否改变了不同方向之间的比例？

</details>

<details><summary>2 · 核心关系</summary>

置 z=D⁻¹r，α=(rᵀz)/(pᵀAp)，β 使用新旧 rᵀz 之比。

</details>

<details><summary>3 · 独立验证</summary>

比较相同容差下的总耗时与迭代次数。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

每轮先解简单对角系统得到 z，把内积 rᵀz 贯穿步长与方向更新。

</details>

<details><summary>5 · 排错</summary>

仅减少步数不能证明总耗时下降。

</details>

## 复盘与延伸

参读 Saad 的 Iterative Methods for Sparse Linear Systems。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
