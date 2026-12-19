# 09.01 · 误差尺度

研究级 · ARM64 · 模式 C　｜　先修 能实现标量矩阵乘法，掌握 NEON 和分块概念。统一矩阵布局、精度及转置约定。

**目标**　比较顺序、成对与补偿求和。用高精度对照，在抵消和近零输入上选择误差界。

## 讲义

巨大量之间夹着小量，先加小量可能完全舍掉它。补偿保存丢失的低位，最后加回。

令 t=s+x；若 |s|≥|x|，局部残差可用 (s−t)+x 表示，反之交换。

**手算与反例**　在双精度下，数列 [10¹⁶,1,−10¹⁶] 的精确结果是 1，顺序求和可能给出 0。

对 M×K 与 K×N 的稠密乘法，常用约定计 2MKN 次浮点操作。分块改善数据复用，但不会减少这个计数。计时以纳秒为单位时，操作数除以纳秒数恰好得到 GFLOP/s。标量或向量题按自身算术量另计。

## 实现契约

从空目录自建工程。按[独立构建约定](../../docs/runner.md) 提交 solution.hpp 与 build.sh，自己组织其他编译单元、单元测试及基准。

```cpp

double sum_method(const D&x,int method);
```

方法 0 顺序、1 成对、2 Neumaier 补偿求和。

## 实验与验收

对同一多重集升序、降序和打乱，用 Python math.fsum 复核，比较误差与时间。

**先写下预测**　哪次加法使低位不可逆地丢失？ 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=09.01`。先读[公开验收用例](../../tests/cases/09.01.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

哪次加法使低位不可逆地丢失？

</details>

<details><summary>2 · 核心关系</summary>

令 t=s+x；若 |s|≥|x|，局部残差可用 (s−t)+x 表示，反之交换。

</details>

<details><summary>3 · 独立验证</summary>

用高精度对照，在抵消和近零输入上选择误差界。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

保存每步新旧和，用较大项先相减恢复低位，最终把补偿量加回。

</details>

<details><summary>5 · 排错</summary>

Apple 平台 long double 未必比 double 更精确。

</details>

## 复盘与延伸

对照 Goto 与 van de Geijn 的 Anatomy of High-Performance Matrix Multiplication。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
