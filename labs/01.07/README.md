# 01.07 · 分段观测

macOS　/　进阶　/　先修 01.03

**本次实验**　用 macOS signpost 标记准备与计算区间。将 Instruments 时间线与进程内计时对齐。

## 讲义

采样剖析按间隔观察调用栈，短操作可能恰好落在采样点之间。区间事件用起止标记记录逻辑阶段，能与线程调度和采样栈对齐。

日志对象、名称和标识共同描述一次区间。重复调用应能区分不同实例；提前返回或异常遗漏结束事件会留下错误的长区间。

回调内部读钟与外部标记的边界不同。标记本身、采样和调度都可能使两者有差异，应看阶段排序和数量级。

## 你要完成的接口

在 [solution.hpp](solution.hpp) 实现以下约定。可修改实验驱动或另加测试，保留原验收用例。

phases 按顺序执行两个回调。用 os_signpost 标记 prepare 和 compute 两个区间，异常时也关闭相应区间并原样抛出。准备失败后不能继续。

## 对照实验

运行测试并保存 20 对分段耗时。有完整 Xcode 时在 Instruments 的 os_signpost 轨道录制 build/student/lab07，检查每次 prepare 后跟一个 compute，异常路径只有 prepare。没有 Instruments 时标注时间线未核验。

在仓库根目录运行 `make grade ID=01.07`。查看 [公开验收程序](../../tests/01.07.cpp)。把命令、原始数据、解释及反例写入 [报告](report.md)。自动检查仅覆盖接口行为。

## 分层提示

<details><summary>提示 1 · 知识回顾</summary>

阅读 os/signpost.h。

</details>

<details><summary>提示 2 · 分析方向</summary>

复用日志，给调用创建标识。

</details>

<details><summary>提示 3 · 关键关系</summary>

每个 begin 对应相同名称和 id 的 end。

</details>

<details><summary>提示 4 · 实现顺序</summary>

包裹回调并处理异常。

</details>

<details><summary>提示 5 · 故障排查</summary>

看不到事件时检查录制的进程、子系统和轨道。

</details>

## 复盘

怎样测量插桩带来的额外开销？为什么极短区间需要批量化？

[按主题延伸阅读](../../docs/reading.md) · [课程目录](../../docs/index.md)
