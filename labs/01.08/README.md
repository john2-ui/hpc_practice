# 01.08 · 调度干扰

Linux　/　进阶　/　先修 01.03

**本次实验**　在 Linux 采集进程上下文切换和缺页计数。对比空闲与竞争负载，标出受干扰的样本。

## 讲义

墙钟时间包含被抢占的时间。自愿切换可能来自等待，非自愿切换可能来自时间片耗尽。计数只表示次数，不直接给出每次等待多长。

次缺页无需磁盘读入，主缺页涉及 I/O。进程级计数可能包含其他线程；虚拟机内部的统计还看不到宿主机暂停虚拟 CPU 的全过程。

在被测工作前后读取计数器，把差值与同轮耗时关联。先保留所有样本，再分组分析。不得因为慢就删掉某轮。

## 你要完成的接口

在 [solution.hpp](solution.hpp) 实现以下约定。可修改实验驱动或另加测试，保留原验收用例。

snapshot 从 Linux getrusage(RUSAGE_SELF) 读取主动切换、被动切换、次缺页、主缺页四个累计值。调用失败抛 runtime_error。delta 计算后减前，任意字段回退抛 invalid_argument。

## 对照实验

单独运行一次，再让两份相同的 lab08 进程竞争同一允许的虚拟 CPU。保存每轮数据，按是否切换分组。没有观察到切换时可增加轮次，不捏造事件。

在仓库根目录运行 `make grade ID=01.08`。查看 [公开验收程序](../../tests/01.08.cpp)。把命令、原始数据、解释及反例写入 [报告](report.md)。自动检查仅覆盖接口行为。

## 分层提示

<details><summary>提示 1 · 知识回顾</summary>

读 getrusage 的进程作用域。

</details>

<details><summary>提示 2 · 分析方向</summary>

区分 nvcsw 和 nivcsw。

</details>

<details><summary>提示 3 · 关键关系</summary>

每项计算结束减开始。

</details>

<details><summary>提示 4 · 实现顺序</summary>

先取快照，再计时，只在计时结束后输出。

</details>

<details><summary>提示 5 · 故障排查</summary>

若全零，检查计数器来源和任务规模。

</details>

## 复盘

虚拟机停调时为什么可能没有新增来宾上下文切换？

[按主题延伸阅读](../../docs/reading.md) · [课程目录](../../docs/index.md)
