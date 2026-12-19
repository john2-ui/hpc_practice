# 10.12 · 实现导读

[参考代码](solution.hpp) · [公开测试](../../tests/cases/10.12.cpp)

比较 close 与 spread 时同时保留 OMP_PLACES、线程数和实际观测。

**思路**　先用静态行分区，在诊断版写每行 CPU 编号，测速版去除记录。

**独立核验**　4 个线程落在两个虚拟 CPU 上，即使分到相同非零数也可能互相抢占。

**复测**　`make reference ID=10.12`。用 OMP_PROC_BIND 的不同值启动独立进程，记录线程负载与迁移。

**解释限制**　每行调用 sched_getcpu 有成本，另做无采样对照。
