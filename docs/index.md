# 149 个主线任务

[练习与测量约定](runner.md) · [五维评分](grading.md)

## 性能测量与可复现性

| 任务 | 平台 | 难度 | 状态 |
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

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [02.01 依赖链](../labs/02.01/README.md) | ARM64 | 进阶 | 可练习 |
| [02.02 独立累加器](../labs/02.02/README.md) | ARM64 | 进阶 | 可练习 |
| [02.03 展开极限](../labs/02.03/README.md) | ARM64 | 进阶 | 可练习 |
| [02.04 运算混合](../labs/02.04/README.md) | ARM64 | 进阶 | 可练习 |
| [02.05 分支规律](../labs/02.05/README.md) | ARM64 | 进阶 | 可练习 |
| [02.06 无分支替代](../labs/02.06/README.md) | ARM64 | 进阶 | 可练习 |
| [02.07 访存并行](../labs/02.07/README.md) | ARM64 | 进阶 | 可练习 |
| [02.08 指令工作集](../labs/02.08/README.md) | ARM64 | 进阶 | 可练习 |
| [02.09 间接调用](../labs/02.09/README.md) | ARM64 | 进阶 | 可练习 |
| [02.10 反例复核](../labs/02.10/README.md) | ARM64 | 进阶 | 可练习 |
| [02.11 异构核调度](../labs/02.11/README.md) | macOS | 进阶 | 可练习 |
| [02.12 分支事件](../labs/02.12/README.md) | Linux | 进阶 | 可练习 |
| [P02 CPU Explorer · 微架构探测套件](../projects/P02/README.md) | ARM64 | 进阶 | 可练习 |

## 缓存、TLB 与带宽

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [03.01 工作集扫描](../labs/03.01/README.md) | ARM64 | 进阶 | 可练习 |
| [03.02 步长扫描](../labs/03.02/README.md) | ARM64 | 进阶 | 可练习 |
| [03.03 空间局部性](../labs/03.03/README.md) | ARM64 | 进阶 | 可练习 |
| [03.04 冲突缺失](../labs/03.04/README.md) | ARM64 | 进阶 | 可练习 |
| [03.05 页工作集](../labs/03.05/README.md) | ARM64 | 进阶 | 可练习 |
| [03.06 预取距离](../labs/03.06/README.md) | ARM64 | 进阶 | 可练习 |
| [03.07 流式带宽](../labs/03.07/README.md) | ARM64 | 进阶 | 可练习 |
| [03.08 写入策略](../labs/03.08/README.md) | ARM64 | 进阶 | 可练习 |
| [03.09 分块转置](../labs/03.09/README.md) | ARM64 | 进阶 | 可练习 |
| [03.10 缓存拓扑](../labs/03.10/README.md) | macOS | 进阶 | 可练习 |
| [03.11 内存占用](../labs/03.11/README.md) | macOS | 进阶 | 可练习 |
| [03.12 大页提示](../labs/03.12/README.md) | Linux | 进阶 | 可练习 |
| [P03 Memory Profiler · 内存画像工具](../projects/P03/README.md) | ARM64 | 进阶 | 可练习 |

## 内存管理与对象布局

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [04.01 对齐与界限](../labs/04.01/README.md) | ARM64 | 工程 | 可练习 |
| [04.02 Arena](../labs/04.02/README.md) | ARM64 | 工程 | 可练习 |
| [04.03 空闲链表](../labs/04.03/README.md) | ARM64 | 工程 | 可练习 |
| [04.04 尺寸分级](../labs/04.04/README.md) | ARM64 | 工程 | 可练习 |
| [04.05 Slab](../labs/04.05/README.md) | ARM64 | 工程 | 可练习 |
| [04.06 对象生命周期](../labs/04.06/README.md) | ARM64 | 工程 | 可练习 |
| [04.07 轨迹回放](../labs/04.07/README.md) | ARM64 | 工程 | 可练习 |
| [04.08 热冷分离](../labs/04.08/README.md) | ARM64 | 工程 | 可练习 |
| [04.09 macOS 分配追踪](../labs/04.09/README.md) | macOS | 工程 | 可练习 |
| [04.10 Linux 映射归还](../labs/04.10/README.md) | Linux | 工程 | 可练习 |
| [P04 MiniMalloc · 可回放的分配器](../projects/P04/README.md) | ARM64 | 工程 | 可练习 |

## 编译器与 AArch64 汇编

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [05.01 优化流水线](../labs/05.01/README.md) | ARM64 | 工程 | 可练习 |
| [05.02 别名与依赖](../labs/05.02/README.md) | ARM64 | 工程 | 可练习 |
| [05.03 内联与链接](../labs/05.03/README.md) | ARM64 | 工程 | 可练习 |
| [05.04 向量化诊断](../labs/05.04/README.md) | ARM64 | 工程 | 可练习 |
| [05.05 叶函数](../labs/05.05/README.md) | ARM64 | 工程 | 可练习 |
| [05.06 非叶函数](../labs/05.06/README.md) | ARM64 | 工程 | 可练习 |
| [05.07 字节复制](../labs/05.07/README.md) | ARM64 | 工程 | 可练习 |
| [05.08 重叠移动](../labs/05.08/README.md) | ARM64 | 工程 | 可练习 |
| [05.09 字节查找](../labs/05.09/README.md) | ARM64 | 工程 | 可练习 |
| [05.10 编译器差异](../labs/05.10/README.md) | ARM64 | 工程 | 可练习 |
| [05.11 Mach-O 接口](../labs/05.11/README.md) | macOS | 工程 | 可练习 |
| [05.12 ELF 接口](../labs/05.12/README.md) | Linux | 工程 | 可练习 |
| [P05 MiniLibC · 内存与字节内核](../projects/P05/README.md) | ARM64 | 工程 | 可练习 |

## NEON 与向量数学

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [06.01 通道与装载](../labs/06.01/README.md) | ARM64 | 工程 | 可练习 |
| [06.02 饱和与窄化](../labs/06.02/README.md) | ARM64 | 工程 | 可练习 |
| [06.03 洗牌网络](../labs/06.03/README.md) | ARM64 | 工程 | 可练习 |
| [06.04 水平归约](../labs/06.04/README.md) | ARM64 | 工程 | 可练习 |
| [06.05 融合乘加](../labs/06.05/README.md) | ARM64 | 工程 | 可练习 |
| [06.06 向量掩码](../labs/06.06/README.md) | ARM64 | 工程 | 可练习 |
| [06.07 倒数近似](../labs/06.07/README.md) | ARM64 | 工程 | 可练习 |
| [06.08 多项式求值](../labs/06.08/README.md) | ARM64 | 工程 | 可练习 |
| [06.09 指数函数](../labs/06.09/README.md) | ARM64 | 工程 | 可练习 |
| [06.10 稳定归一化](../labs/06.10/README.md) | ARM64 | 工程 | 可练习 |
| [06.11 系统数学库对照](../labs/06.11/README.md) | macOS | 工程 | 可练习 |
| [06.12 Linux 特性探测](../labs/06.12/README.md) | Linux | 工程 | 可练习 |
| [P06 Vector Math Library · 带误差契约的向量库](../projects/P06/README.md) | ARM64 | 工程 | 可练习 |

## 多核并行与任务调度

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [07.01 并行分区](../labs/07.01/README.md) | ARM64 | 工程 | 可练习 |
| [07.02 伪共享](../labs/07.02/README.md) | ARM64 | 工程 | 可练习 |
| [07.03 并行归约](../labs/07.03/README.md) | ARM64 | 工程 | 可练习 |
| [07.04 常驻工作线程](../labs/07.04/README.md) | ARM64 | 工程 | 可练习 |
| [07.05 粒度选择](../labs/07.05/README.md) | ARM64 | 工程 | 可练习 |
| [07.06 工作窃取](../labs/07.06/README.md) | ARM64 | 工程 | 可练习 |
| [07.07 依赖图](../labs/07.07/README.md) | ARM64 | 工程 | 可练习 |
| [07.08 QoS 与负载](../labs/07.08/README.md) | macOS | 工程 | 可练习 |
| [07.09 CPU 亲和性](../labs/07.09/README.md) | Linux | 工程 | 可练习 |
| [07.10 调度时间线](../labs/07.10/README.md) | Linux | 工程 | 可练习 |
| [P07 Parallel Runtime · 并行任务运行时](../projects/P07/README.md) | ARM64 | 工程 | 可练习 |

## 高性能算法与列式查询

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [08.01 批量布局](../labs/08.01/README.md) | ARM64 | 工程 | 可练习 |
| [08.02 选择向量](../labs/08.02/README.md) | ARM64 | 工程 | 可练习 |
| [08.03 字典压缩](../labs/08.03/README.md) | ARM64 | 工程 | 可练习 |
| [08.04 基数分区](../labs/08.04/README.md) | ARM64 | 工程 | 可练习 |
| [08.05 基数排序](../labs/08.05/README.md) | ARM64 | 工程 | 可练习 |
| [08.06 哈希聚合](../labs/08.06/README.md) | ARM64 | 工程 | 可练习 |
| [08.07 分区连接](../labs/08.07/README.md) | ARM64 | 工程 | 可练习 |
| [08.08 算子融合](../labs/08.08/README.md) | ARM64 | 工程 | 可练习 |
| [08.09 macOS 采样归因](../labs/08.09/README.md) | macOS | 工程 | 可练习 |
| [08.10 Linux 映射扫描](../labs/08.10/README.md) | Linux | 工程 | 可练习 |
| [P08 Columnar Query Engine · 列式查询引擎](../projects/P08/README.md) | ARM64 | 工程 | 可练习 |

## 浮点数值与稠密线性代数

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [09.01 误差尺度](../labs/09.01/README.md) | ARM64 | 研究 | 可练习 |
| [09.02 BLAS 向量层](../labs/09.02/README.md) | ARM64 | 研究 | 可练习 |
| [09.03 矩阵向量乘](../labs/09.03/README.md) | ARM64 | 研究 | 可练习 |
| [09.04 GEMM 契约](../labs/09.04/README.md) | ARM64 | 研究 | 可练习 |
| [09.05 循环顺序](../labs/09.05/README.md) | ARM64 | 研究 | 可练习 |
| [09.06 多级分块](../labs/09.06/README.md) | ARM64 | 研究 | 可练习 |
| [09.07 矩阵打包](../labs/09.07/README.md) | ARM64 | 研究 | 可练习 |
| [09.08 寄存器分块](../labs/09.08/README.md) | ARM64 | 研究 | 可练习 |
| [09.09 NEON 微内核](../labs/09.09/README.md) | ARM64 | 研究 | 可练习 |
| [09.10 汇编调度](../labs/09.10/README.md) | ARM64 | 研究 | 可练习 |
| [09.11 并行划分](../labs/09.11/README.md) | ARM64 | 研究 | 可练习 |
| [09.12 形状分派](../labs/09.12/README.md) | ARM64 | 研究 | 可练习 |
| [09.13 Accelerate 对照](../labs/09.13/README.md) | macOS | 研究 | 可练习 |
| [09.14 Linux 页行为](../labs/09.14/README.md) | Linux | 研究 | 可练习 |
| [P09 MiniBLAS · 从微内核到矩阵库](../projects/P09/README.md) | ARM64 | 研究 | 可练习 |

## 稀疏矩阵与科学计算

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [10.01 离散算子](../labs/10.01/README.md) | ARM64 | 研究 | 可练习 |
| [10.02 稀疏构建](../labs/10.02/README.md) | ARM64 | 研究 | 可练习 |
| [10.03 格式转换](../labs/10.03/README.md) | ARM64 | 研究 | 可练习 |
| [10.04 SpMV](../labs/10.04/README.md) | ARM64 | 研究 | 可练习 |
| [10.05 分块稀疏](../labs/10.05/README.md) | ARM64 | 研究 | 可练习 |
| [10.06 行负载均衡](../labs/10.06/README.md) | ARM64 | 研究 | 可练习 |
| [10.07 无矩阵计算](../labs/10.07/README.md) | ARM64 | 研究 | 可练习 |
| [10.08 Jacobi 迭代](../labs/10.08/README.md) | ARM64 | 研究 | 可练习 |
| [10.09 共轭梯度](../labs/10.09/README.md) | ARM64 | 研究 | 可练习 |
| [10.10 预条件](../labs/10.10/README.md) | ARM64 | 研究 | 可练习 |
| [10.11 向量库替换](../labs/10.11/README.md) | macOS | 研究 | 可练习 |
| [10.12 Linux 线程放置](../labs/10.12/README.md) | Linux | 研究 | 可练习 |
| [P10 Sparse Solver · 可验证的泊松求解器](../projects/P10/README.md) | ARM64 | 研究 | 可练习 |

## FFT、卷积与 CPU 推理

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [11.01 频域参考](../labs/11.01/README.md) | ARM64 | 研究 | 可练习 |
| [11.02 蝶形网络](../labs/11.02/README.md) | ARM64 | 研究 | 可练习 |
| [11.03 变换计划](../labs/11.03/README.md) | ARM64 | 研究 | 可练习 |
| [11.04 频域卷积](../labs/11.04/README.md) | ARM64 | 研究 | 可练习 |
| [11.05 流式卷积](../labs/11.05/README.md) | Linux | 研究 | 可练习 |
| [11.06 张量视图](../labs/11.06/README.md) | ARM64 | 研究 | 可练习 |
| [11.07 直接卷积](../labs/11.07/README.md) | ARM64 | 研究 | 可练习 |
| [11.08 展开卷积](../labs/11.08/README.md) | ARM64 | 研究 | 可练习 |
| [11.09 内核融合](../labs/11.09/README.md) | ARM64 | 研究 | 可练习 |
| [11.10 稳定注意力](../labs/11.10/README.md) | ARM64 | 研究 | 可练习 |
| [11.11 INT8 量化](../labs/11.11/README.md) | ARM64 | 研究 | 可练习 |
| [11.12 图执行](../labs/11.12/README.md) | ARM64 | 研究 | 可练习 |
| [11.13 vDSP 变换](../labs/11.13/README.md) | macOS | 研究 | 可练习 |
| [11.14 Linux 运行剖析](../labs/11.14/README.md) | Linux | 研究 | 可练习 |
| [P11 CPU Inference Engine · 小型时序推理引擎](../projects/P11/README.md) | ARM64 | 研究 | 可练习 |

## MPI、性能建模与自动调优

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [12.01 进程分区](../labs/12.01/README.md) | ARM64 | 研究 | 可练习 |
| [12.02 往返通信](../labs/12.02/README.md) | Linux | 研究 | 可练习 |
| [12.03 集合通信](../labs/12.03/README.md) | ARM64 | 研究 | 可练习 |
| [12.04 行分布 GEMM](../labs/12.04/README.md) | ARM64 | 研究 | 可练习 |
| [12.05 异步流水](../labs/12.05/README.md) | ARM64 | 研究 | 可练习 |
| [12.06 扩展性](../labs/12.06/README.md) | ARM64 | 研究 | 可练习 |
| [12.07 Roofline](../labs/12.07/README.md) | ARM64 | 研究 | 可练习 |
| [12.08 自动调优](../labs/12.08/README.md) | ARM64 | 研究 | 可练习 |
| [12.09 macOS 多进程预算](../labs/12.09/README.md) | macOS | 研究 | 可练习 |
| [12.10 系统库后端](../labs/12.10/README.md) | macOS | 研究 | 可练习 |
| [P12 Distributed Compute Engine · 可调优的多进程计算引擎](../projects/P12/README.md) | ARM64 | 研究 | 可练习 |

## 毕业

| 任务 | 平台 | 难度 | 状态 |
|---|---|---|---|
| [C01 毕业研究](../projects/C01/README.md) | ARM64 | 研究 | 可练习 |
