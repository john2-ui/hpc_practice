# 08.01 · 批量布局

工程级 · ARM64 · 模式 B　｜　先修 掌握数组布局、哈希与排序。提供可生成的订单数据定义，含空值、重复键和偏斜分布。

**目标**　实现行式、列式和分块列式的双向转换。逐行回读校验，分别测转换与扫描。

## 讲义

布局把同一批字段映射到不同连续区间。只扫描一列时，连续字段提高行利用率。

块起点为 3×起始行，列偏移按实际块长乘字段编号。

**手算与反例**　三个记录按两行切块，前两行写 6 个字段，尾块只写 3 个。把尾块仍按完整块长偏移会留洞。

列式算子的局部吞吐与查询总耗时可能相反。若构建时间为 B，单次节约为 Δ，至少要有 RΔ>B 才能抵消准备成本。比较前固定重复键、空值和输出顺序契约。

## 实现契约

只规定[外部入口](solution.hpp)。在本目录设计内部模块与单独的回归测试，允许拆分头文件。

```cpp
struct Row{int key;int value;bool present;};
V layout(const vector<Row>&rows,int block);
```

每块依次输出全部 key、value、present，最后一块按实际长度。block=1 对应行式，block≥行数对应列式。

## 实验与验收

实现逆转换并逐行校验，分开测转换、单列和全行访问。

**先写下预测**　每一块有效的行数是多少？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=08.01`。先读[公开验收用例](../../tests/cases/08.01.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

每一块有效的行数是多少？

</details>

<details><summary>2 · 核心关系</summary>

块起点为 3×起始行，列偏移按实际块长乘字段编号。

</details>

<details><summary>3 · 独立验证</summary>

逐行回读校验，分别测转换与扫描。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

依次遍历块、字段、块内记录，逆转换按同一边界还原。

</details>

<details><summary>5 · 排错</summary>

空值标记不能让其他字段错位。

</details>

## 复盘与延伸

参读 Abadi 等的 Column-Stores vs. Row-Stores: How Different Are They Really? 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
