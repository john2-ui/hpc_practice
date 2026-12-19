# 10.09 · 共轭梯度

研究级 · ARM64 · 模式 C　｜　先修 10.04

**目标**　在对称正定样例上实现 CG 与异常终止。重算真实残差，验证零右端和迭代上限。

## 讲义

共轭方向减少重复搜索，浮点下残差递推会逐渐偏离真实残差。

α=(rᵀr)/(pᵀAp)，β 为新旧残差平方比。对非正曲率拒绝继续。

**手算与反例**　A 为单位阵且 b 非零时，第一轮 α=1，解等于 b，残差归零。若 b=0，连第一次除法也不应执行。

在稀疏计算中，存储索引、访问向量和同步也消耗带宽。若每行长度不同，平均行长不能代表最慢线程。求解器应比较相同残差容差下的总成本，包含格式转换和预处理。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

tuple<D,int,double> solver(const CSR&a,const D&b,double eps,int limit,bool pre);
```

对称正定 CSR 上实现 CG，pre=false，零初值。返回解、步数、重算的二范数残差。容差为 eps×max(1,||b||)，限制步数。

## 实验与验收

用已知解、零右端、极低步数上限和非正定输入验证停止。

**先写下预测**　迭代前是否已经满足停止条件？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=10.09`。先读[公开验收用例](../../tests/cases/10.09.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

迭代前是否已经满足停止条件？

</details>

<details><summary>2 · 核心关系</summary>

对非正曲率拒绝继续。

</details>

<details><summary>3 · 独立验证</summary>

重算真实残差，验证零右端和迭代上限。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

每轮只算一次 Ap，校验曲率后更新解和残差，结束时单独重算。

</details>

<details><summary>5 · 排错</summary>

迭代结束后独立计算 b−Ax，不沿用内部递推值。

</details>

## 复盘与延伸

参读 Saad 的 Iterative Methods for Sparse Linear Systems。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
