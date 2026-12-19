# HPC Practice · ARM64 性能工程

从测量第一段循环开始，逐步写出能验证、能复跑、能解释性能变化的计算软件。主要环境为 M2 Mac 和 ARM64 Linux。使用 C++20、CMake、Make 和 Python 标准库，装有 Ninja 时自动选用。

[从 01.01 开始](labs/01.01/README.md) · [149 项课程导航](docs/index.md) · [评分标准](docs/grading.md) · [平台验证记录](docs/validation.md)

## 第一次练习

在本仓库根目录打开终端，运行以下命令。

```sh
make doctor
make show ID=01.01
make grade ID=01.01
```

第一次看到 **FAIL: TODO 01.01** 属于预期结果。打开 [01.01 讲义](labs/01.01/README.md)，实现 [per_call](labs/01.01/solution.hpp)，重新执行最后一条命令。自动检查通过后，查看 reports/student/01.01 下最新的 output.txt，把批量曲线、稳定区间和解释记入 [report.md](labs/01.01/report.md)。

想先看一次通过的运行，可执行 `make reference ID=01.01`。它使用独立构建目录，不会把答案写进学生文件。先自行完成再查看 solutions。学生版报告、参考报告和人工评分分别留档，默认不提交本机测量数据。

## 12 个阶段与毕业研究

全课 **136 个 Lab、12 个阶段项目、1 个毕业研究**。108 个通用 Lab 加 13 个项目可在两端进行；14 个 macOS 和 14 个 Linux 专项各用对应环境。单个平台可跑 135 个任务。每阶段从对应的第一个 Lab 进入，实验按先修推进，综合项目可独立提交。

| 阶段 | 第一课 | Lab 数 | 综合项目 | 验收重点 |
|---|---|---:|---|---|
| 01 | [计时下限](labs/01.01/README.md) | 8 | [MiniBenchmark](projects/P01/README.md) | 重放、噪声与配对 |
| 02 | [依赖链](labs/02.01/README.md) | 12 | [CPU Explorer](projects/P02/README.md) | 指令级并行与反例 |
| 03 | [工作集扫描](labs/03.01/README.md) | 12 | [Memory Profiler](projects/P03/README.md) | 地址序列与拐点证据 |
| 04 | [对齐与界限](labs/04.01/README.md) | 10 | [MiniMalloc](projects/P04/README.md) | 碎片、回放与对象寿命 |
| 05 | [优化流水线](labs/05.01/README.md) | 12 | [MiniLibC](projects/P05/README.md) | AArch64、ABI 与页边界 |
| 06 | [通道与装载](labs/06.01/README.md) | 12 | [Vector Math Library](projects/P06/README.md) | NEON、尾部与精度预算 |
| 07 | [并行分区](labs/07.01/README.md) | 10 | [Parallel Runtime](projects/P07/README.md) | 调度、DAG、异常与退出 |
| 08 | [批量布局](labs/08.01/README.md) | 10 | [列式查询引擎](projects/P08/README.md) | 空值、重复键与有限输出批 |
| 09 | [误差尺度](labs/09.01/README.md) | 14 | [MiniBLAS](projects/P09/README.md) | 面板、微内核与多线程 |
| 10 | [离散算子](labs/10.01/README.md) | 12 | [Sparse Solver](projects/P10/README.md) | 真实残差与求解成本 |
| 11 | [频域参考](labs/11.01/README.md) | 14 | [CPU 推理引擎](projects/P11/README.md) | FFT、卷积、量化和算子图 |
| 12 | [进程分区](labs/12.01/README.md) | 10 | [多进程计算引擎](projects/P12/README.md) | MPI、流水与调优缓存 |
| 毕业 | [课题选择及答辩](projects/C01/README.md) | — | [真实测量实例](docs/evidence/capstone/README.md) | 预先登记、消融与保留集 |

**如何学习**　前 3 阶段在现成驱动里填写核心函数。第 4～8 阶段保留公共接口，自行拆分工程。第 9 阶段起请先读[独立构建约定](docs/runner.md)，自己创建工程、基准与补充测试。研究题首次评分缺少 build.sh 是正常状态。09.07 使用独立的命令行协议。所有阶段都保留五级提示、实验报告和单独的参考实现。

**如何解读成绩**　自动通过表示已满足公开行为测试。优化机制、实验规模、汇编证据、工程质量与研究结论还需要按[五维评分](docs/grading.md)评审。[课程全景](docs/index.md)可直接打开每一题，三卷设计稿供复查原始规格。

## 环境

M2 上以 Apple Clang 为主。macOS 完整验证还需 Homebrew 的 open-mpi 和 libomp。Linux 需要支持 C++20 的 g++、cmake、make、python3、libopenmpi-dev 与 openmpi-bin。Apple Silicon 默认从 /opt/homebrew/opt/libomp 寻找 OpenMP，其他路径设置 LIBOMP。性能计数器与 Instruments 属于平台观测工具，缺测项要在报告中标明。单机 MPI 只用于学习进程间协作，不代表多节点网络性能。

**若已完成第一阶段**，从 `make show ID=02.01` 开始。完整验收可运行数分钟，限制并发用 `HPC_JOBS=2 make verify`。仅回归某个阶段的新增任务可用 `python3 tools/extended.py 09 P09`，09.07 原有独立协议另用 `make reference ID=09.07`。

## 常用命令

| 命令 | 作用 |
|---|---|
| `make list` | 列出全部 149 项及支持平台 |
| `make progress` | 按学生提交记录查看各阶段进度 |
| `make show ID=09.07` | 查看先修、题目和验收要求 |
| `make grade ID=P01` | 构建并检查自己的项目 |
| `make reference ID=04.03` | 只运行该题参考实现 |
| `make verify` | 检查课程结构，运行当前平台全部已交付参考实现 |
| `make sanitize` | 用 ASan 和 UBSan 检查 C++ 参考程序，范围见平台记录 |
| `make score ID=01.01 POINTS="25 22 12 16 6"` | 录入人工评审分，须先通过自己的自动检查 |

各项记录位于 reports/模式/编号/时间戳。不同机器的结果单独分析。对速度结论有疑问时，先读[同一段代码为什么会测出速度差](docs/evidence/README.md)。

## 切换到 Linux

需要支持 C++20 的 GCC 或 Clang、CMake 3.16+、Make、Python 3.9+。在 Linux 独立工作目录中使用相同命令。避免共享 macOS 生成的 CMake 缓存。本机若使用已配置的 Lima default，可在仓库根目录执行以下命令，将题面和自己的代码复制到来宾临时目录。请先在宿主机保存修改，临时目录里的修改不会反向同步。

```sh
limactl start default
limactl shell default -- bash -c 'set -e; d=$(mktemp -d); echo "$d"; cp -R CMakeLists.txt Makefile include labs tests tools projects docs solutions "$d/"; cd "$d"; make doctor; make grade ID=01.08'
```

Linux 题尚未作答时也会显示 TODO。只想验证环境可把 grade 换成 reference。用完并确认没有其他任务占用后，可执行 `limactl stop default`。
