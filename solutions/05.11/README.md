# 05.11 · 实现导读

[参考代码](solution.hpp) · [公开测试](../../tests/cases/05.11.cpp)

用 extern C 关闭 C++ 改名，在 Darwin 汇编中添加前导下划线。

**思路**　先验证 .globl 与标签一致，再查看调用位置是否通过正确的外部符号。

**独立核验**　C 侧声明 darwin_step，目标文件里常见 _darwin_step。两端拼写相同反而未必能链接。

**复测**　`make reference ID=05.11`。用 nm 和 otool -tvV 查验导出符号、调用位置与返回寄存器。

**解释限制**　避免把 ELF 的 .type 指令直接复制到 Mach-O。
