# 05.11 · Mach-O 接口

工程级 · macOS · 模式 B　｜　先修 05.06

**目标**　为汇编后端写 Darwin 符号与装配适配层。检查导出名、调用链和保留寄存器约束。

## 讲义

源码中的 C 符号和目标文件符号不一定有相同拼写。链接器根据外部符号表匹配定义。

用 extern C 关闭 C++ 改名，在 Darwin 汇编中添加前导下划线。

**手算与反例**　C 侧声明 darwin_step，目标文件里常见 _darwin_step。两端拼写相同反而未必能链接。

C++ 抽象机允许编译器保持可观察行为而改写执行过程。先查语言层合法性，再看 IR、目标汇编、链接后机器码。一个函数符号存在，不能证明热路径经过它。

## 实现契约

只规定[外部入口](solution.hpp)。在本目录设计内部模块与单独的回归测试，允许拆分头文件。

```cpp

U mac_entry(U x);
```

提供可由 C 调用的 Mach-O 汇编符号 darwin_step，实现无符号加五。

## 实验与验收

用 nm 和 otool -tvV 查验导出符号、调用位置与返回寄存器。

**先写下预测**　查看链接器报告的完整缺失符号。 在运行前说明能推翻假设的观测。

在仓库根目录运行 `make grade ID=05.11`。先读[公开验收用例](../../tests/cases/05.11.cpp)，再自选未覆盖的边界。自动测试验证其中列出的行为。把完整实验、原始记录和解释写入[报告](report.md)。[构建、计时与手工验收](../../docs/runner.md)

## 按需展开提示

<details><summary>1 · 从哪里观察</summary>

查看链接器报告的完整缺失符号。

</details>

<details><summary>2 · 核心关系</summary>

用 extern C 关闭 C++ 改名，在 Darwin 汇编中添加前导下划线。

</details>

<details><summary>3 · 独立验证</summary>

检查导出名、调用链和保留寄存器约束。先用纸笔演算或慢速对照建立期望值，记录第一个偏离的位置。

</details>

<details><summary>4 · 实现顺序</summary>

先验证 .globl 与标签一致，再查看调用位置是否通过正确的外部符号。

</details>

<details><summary>5 · 排错</summary>

避免把 ELF 的 .type 指令直接复制到 Mach-O。

</details>

## 复盘与延伸

对照 Clang Users Manual 的优化诊断和 Arm AAPCS64 的寄存器规则。 解释手算例子的结果，再给出一组能区分两种实现的输入。

[返回课程](../../docs/index.md)
