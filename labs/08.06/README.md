# 08.06 · 哈希聚合

工程级 · ARM64 · 模式 B　｜　先修 08.04

**目标**　实现开放寻址、扩容和按键求和。用碰撞与高偏斜数据记录探测长度。

## 讲义

装载因子越高，空位越稀少，连续碰撞会形成长探测簇。

扩容改变取模掩码，旧槽必须重新插入。用独立标志区分空槽和合法键零。

**手算与反例**　容量 8 时，0、8、16 的低三位都为零。扩容至 16 后 8 的起始桶应改变，不能照搬旧槽。

列式算子的局部吞吐与查询总耗时可能相反。若构建时间为 B，单次节约为 Δ，至少要有 RΔ>B 才能抵消准备成本。比较前固定重复键、空值和输出顺序契约。

## 实现契约

只规定[外部入口](solution.hpp)。在本目录设计内部模块与单独的回归测试，允许拆分头文件。

```cpp
struct Row{int key;int value;bool present;};
map<int,long long> aggregate(const vector<Row>&rows);
```

忽略 present=false 的行，开放寻址按键做 64 位求和，导出有序结果。

## 实验与验收

构造 8 的倍数、均匀和单一热点三类键，跟踪探测长度与扩容。

**先写下预测**　如何区分空槽、合法键 0 和聚合值 0？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=08.06`。先读[公开验收用例](../../tests/cases/08.06.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

如何区分空槽、合法键 0 和聚合值 0？

</details>

<details><summary>2 · 核心关系</summary>

用独立标志区分空槽和合法键零。

</details>

<details><summary>3 · 独立验证</summary>

用碰撞与高偏斜数据记录探测长度。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

显式占用标记，先检查填充率，必要时重建表，再线性探测直到空位或相同键。

</details>

<details><summary>5 · 排错</summary>

重哈希时不能将已有的 64 位和缩回 int。

</details>

## 复盘与延伸

参读 Abadi 等的 Column-Stores vs. Row-Stores: How Different Are They Really? 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
