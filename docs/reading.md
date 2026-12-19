# 第一阶段延伸阅读

先读题面再查资料。每次选一条能改变实验设计的论据，写入报告并标注版本。

- **01.01、01.03**　[Google Benchmark 用户指南](https://github.com/google/benchmark/blob/main/docs/user_guide.md) 的运行时间、预热与重复部分。比较每轮准备和每次调用准备。
- **01.02**　[Clang Users Manual](https://clang.llvm.org/docs/UsersManual.html) 中的优化诊断。对照 -O0 和 -O3，定位循环是否保留。
- **01.04、01.05**　[Google Benchmark 用户指南](https://github.com/google/benchmark/blob/main/docs/user_guide.md) 中的随机交错。重做一轮固定顺序采样，讨论差值分布。另读 Efron 与 Tibshirani 的 An Introduction to the Bootstrap，关注成对抽样的单位。
- **01.06**　阅读本机 CMake 生成的 compile_commands.json，区分编译命令、二进制指纹与输入指纹。
- **01.07**　[Apple CPU 分析课程](https://developer.apple.com/videos/play/wwdc2025/308/) 与本机 SDK 的 os/signpost.h。区分采样和区间事件。
- **01.08**　阅读 Linux 的 man 2 getrusage 和 [perf 权限说明](https://docs.kernel.org/admin-guide/perf-security.html)。区分进程累计量与处理器硬件事件。
