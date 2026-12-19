# 149 个主线任务

题面中的阶段号与目录一致。标记“设计”的条目仅有目标和验收规格。

## 性能测量与可复现性

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [01.01 计时下限](../labs/01.01/README.md) | ARM64 | 进阶 | 可练习 |
| [01.02 消失的工作](../labs/01.02/README.md) | ARM64 | 进阶 | 可练习 |
| [01.03 冷启动与稳态](../labs/01.03/README.md) | ARM64 | 进阶 | 可练习 |
| [01.04 配对采样](../labs/01.04/README.md) | ARM64 | 进阶 | 可练习 |
| [01.05 统计误差](../labs/01.05/README.md) | ARM64 | 进阶 | 可练习 |
| [01.06 运行清单](../labs/01.06/README.md) | ARM64 | 进阶 | 可练习 |
| [01.07 分段观测](../labs/01.07/README.md) | macOS | 进阶 | 可练习 |
| [01.08 调度干扰](../labs/01.08/README.md) | Linux | 进阶 | 可练习 |
| [P01 MiniBenchmark · 可信的微基准工具](../projects/P01/README.md) | ARM64 | 进阶 | 可练习 |

## CPU 微架构与指令级并行

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [02.01 依赖链](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.02 独立累加器](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.03 展开极限](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.04 运算混合](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.05 分支规律](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.06 无分支替代](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.07 访存并行](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.08 指令工作集](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.09 间接调用](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.10 反例复核](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [02.11 异构核调度](../docs/volume1.md) | macOS | 进阶 | 设计 |
| [02.12 分支事件](../docs/volume1.md) | Linux | 进阶 | 设计 |
| [P02 CPU Explorer · 微架构探测套件](../docs/volume1.md) | ARM64 | 进阶 | 设计 |

## 缓存、TLB 与带宽

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [03.01 工作集扫描](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.02 步长扫描](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.03 空间局部性](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.04 冲突缺失](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.05 页工作集](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.06 预取距离](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.07 流式带宽](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.08 写入策略](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.09 分块转置](../docs/volume1.md) | ARM64 | 进阶 | 设计 |
| [03.10 缓存拓扑](../docs/volume1.md) | macOS | 进阶 | 设计 |
| [03.11 内存占用](../docs/volume1.md) | macOS | 进阶 | 设计 |
| [03.12 大页提示](../docs/volume1.md) | Linux | 进阶 | 设计 |
| [P03 Memory Profiler · 内存画像工具](../docs/volume1.md) | ARM64 | 进阶 | 设计 |

## 内存管理与对象布局

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [04.01 对齐与界限](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.02 Arena](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.03 空闲链表](../labs/04.03/README.md) | ARM64 | 工程 | 可练习 |
| [04.04 尺寸分级](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.05 Slab](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.06 对象生命周期](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.07 轨迹回放](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.08 热冷分离](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [04.09 macOS 分配追踪](../docs/volume2.md) | macOS | 工程 | 设计 |
| [04.10 Linux 映射归还](../docs/volume2.md) | Linux | 工程 | 设计 |
| [P04 MiniMalloc · 可回放的分配器](../docs/volume2.md) | ARM64 | 工程 | 设计 |

## 编译器与 AArch64 汇编

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [05.01 优化流水线](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.02 别名与依赖](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.03 内联与链接](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.04 向量化诊断](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.05 叶函数](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.06 非叶函数](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.07 字节复制](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.08 重叠移动](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.09 字节查找](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.10 编译器差异](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [05.11 Mach-O 接口](../docs/volume2.md) | macOS | 工程 | 设计 |
| [05.12 ELF 接口](../docs/volume2.md) | Linux | 工程 | 设计 |
| [P05 MiniLibC · 内存与字节内核](../docs/volume2.md) | ARM64 | 工程 | 设计 |

## NEON 与向量数学

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [06.01 通道与装载](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.02 饱和与窄化](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.03 洗牌网络](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.04 水平归约](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.05 融合乘加](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.06 向量掩码](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.07 倒数近似](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.08 多项式求值](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.09 指数函数](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.10 稳定归一化](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [06.11 系统数学库对照](../docs/volume2.md) | macOS | 工程 | 设计 |
| [06.12 Linux 特性探测](../docs/volume2.md) | Linux | 工程 | 设计 |
| [P06 Vector Math Library · 带误差契约的向量库](../docs/volume2.md) | ARM64 | 工程 | 设计 |

## 多核并行与任务调度

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [07.01 并行分区](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.02 伪共享](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.03 并行归约](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.04 常驻工作线程](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.05 粒度选择](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.06 工作窃取](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.07 依赖图](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [07.08 QoS 与负载](../docs/volume2.md) | macOS | 工程 | 设计 |
| [07.09 CPU 亲和性](../docs/volume2.md) | Linux | 工程 | 设计 |
| [07.10 调度时间线](../docs/volume2.md) | Linux | 工程 | 设计 |
| [P07 Parallel Runtime · 并行任务运行时](../docs/volume2.md) | ARM64 | 工程 | 设计 |

## 高性能算法与列式查询

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [08.01 批量布局](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.02 选择向量](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.03 字典压缩](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.04 基数分区](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.05 基数排序](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.06 哈希聚合](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.07 分区连接](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.08 算子融合](../docs/volume2.md) | ARM64 | 工程 | 设计 |
| [08.09 macOS 采样归因](../docs/volume2.md) | macOS | 工程 | 设计 |
| [08.10 Linux 映射扫描](../docs/volume2.md) | Linux | 工程 | 设计 |
| [P08 Columnar Query Engine · 列式查询引擎](../docs/volume2.md) | ARM64 | 工程 | 设计 |

## 浮点数值与稠密线性代数

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [09.01 误差尺度](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.02 BLAS 向量层](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.03 矩阵向量乘](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.04 GEMM 契约](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.05 循环顺序](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.06 多级分块](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.07 矩阵打包](../labs/09.07/README.md) | ARM64 | 研究 | 可练习 |
| [09.08 寄存器分块](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.09 NEON 微内核](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.10 汇编调度](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.11 并行划分](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.12 形状分派](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [09.13 Accelerate 对照](../docs/volume3.md) | macOS | 研究 | 设计 |
| [09.14 Linux 页行为](../docs/volume3.md) | Linux | 研究 | 设计 |
| [P09 MiniBLAS · 从微内核到矩阵库](../docs/volume3.md) | ARM64 | 研究 | 设计 |

## 稀疏矩阵与科学计算

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [10.01 离散算子](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.02 稀疏构建](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.03 格式转换](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.04 SpMV](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.05 分块稀疏](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.06 行负载均衡](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.07 无矩阵计算](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.08 Jacobi 迭代](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.09 共轭梯度](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.10 预条件](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [10.11 向量库替换](../docs/volume3.md) | macOS | 研究 | 设计 |
| [10.12 Linux 线程放置](../docs/volume3.md) | Linux | 研究 | 设计 |
| [P10 Sparse Solver · 可验证的泊松求解器](../docs/volume3.md) | ARM64 | 研究 | 设计 |

## FFT、卷积与 CPU 推理

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [11.01 频域参考](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.02 蝶形网络](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.03 变换计划](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.04 频域卷积](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.05 流式卷积](../docs/volume3.md) | Linux | 研究 | 设计 |
| [11.06 张量视图](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.07 直接卷积](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.08 展开卷积](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.09 内核融合](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.10 稳定注意力](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.11 INT8 量化](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.12 图执行](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [11.13 vDSP 变换](../docs/volume3.md) | macOS | 研究 | 设计 |
| [11.14 Linux 运行剖析](../docs/volume3.md) | Linux | 研究 | 设计 |
| [P11 CPU Inference Engine · 小型时序推理引擎](../docs/volume3.md) | ARM64 | 研究 | 设计 |

## MPI、性能建模与自动调优

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [12.01 进程分区](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.02 往返通信](../docs/volume3.md) | Linux | 研究 | 设计 |
| [12.03 集合通信](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.04 行分布 GEMM](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.05 异步流水](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.06 扩展性](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.07 Roofline](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.08 自动调优](../docs/volume3.md) | ARM64 | 研究 | 设计 |
| [12.09 macOS 多进程预算](../docs/volume3.md) | macOS | 研究 | 设计 |
| [12.10 系统库后端](../docs/volume3.md) | macOS | 研究 | 设计 |
| [P12 Distributed Compute Engine · 可调优的多进程计算引擎](../docs/volume3.md) | ARM64 | 研究 | 设计 |

## 毕业

| 任务 | 适用平台 | 难度 | 进度 |
|---|---|---|---|
| [C01 毕业研究](../docs/volume3.md) | ARM64 | 研究 | 设计 |
