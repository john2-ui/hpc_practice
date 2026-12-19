# 04.09 · macOS 分配追踪

工程级 · macOS · 模式 B　｜　先修 04.07

**目标**　给轨迹打阶段标记并用 Allocations 分析。核对仍存活对象与池内已释放对象的差异。

## 讲义

分配器保留自由块可减少后续系统调用，因此存活对象减少不意味着驻留曲线立刻下降。

存活数 n、floor(n/2)、0 是独立计数基准。与 Allocations 的时间范围对齐。

**手算与反例**　五个对象保留一半时应剩两个。若框架里出现了额外对象，先按调用栈过滤，再核对这个预期。

容量、活跃载荷、分配器保留空间和进程驻留集是四种口径。性能测试复用同一条请求轨迹，按请求编号而非地址配对。调试版本每步检查覆盖与生命周期，计时版本把检查移到区间外。

## 实现契约

只规定[外部入口](solution.hpp)。在本目录设计内部模块与单独的回归测试，允许拆分头文件。

```cpp

W tracked(int n);
```

分配 n 个独立 1 KiB 对象，保留一半后清空，返回三处存活计数。加入 signpost 标记。

## 实验与验收

在 Instruments 分三段拍快照，对比重复运行是否仍有未释放对象。

**先写下预测**　引用仍在容器里时，clear 和释放容量有什么差别？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=04.09`。先读[公开验收用例](../../tests/cases/04.09.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

引用仍在容器里时，clear 和释放容量有什么差别？

</details>

<details><summary>2 · 核心关系</summary>

与 Allocations 的时间范围对齐。

</details>

<details><summary>3 · 独立验证</summary>

核对仍存活对象与池内已释放对象的差异。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

依次创建、缩容、清空，在每个阶段边界保存数量及事件标签。

</details>

<details><summary>5 · 排错</summary>

采样记录和分配跟踪作用不同，不能把运行库内部对象算进负载。

</details>

## 复盘与延伸

参读 Wilson 等的 Dynamic Storage Allocation: A Survey and Critical Review。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
