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

## 当前可练习范围

| 阶段 | 任务 | 状态 |
|---|---|---|
| [01 性能测量](docs/volume1.md) | [计时](labs/01.01/README.md) · [消除](labs/01.02/README.md) · [冷启动](labs/01.03/README.md) · [配对](labs/01.04/README.md) · [统计](labs/01.05/README.md) · [重放](labs/01.06/README.md) | 6 个双平台 Lab |
| 01 平台观测 | [macOS 标记](labs/01.07/README.md) · [Linux 调度](labs/01.08/README.md) | 两个专项各在对应平台运行 |
| 01 阶段项目 | [P01 MiniBenchmark](projects/P01/README.md) | C++ 测量器和 Python 分析器 |
| [04 工程级抽样](labs/04.03/README.md) | 04.03 空闲链表与块合并 | 只提供外部接口，自行设计内存池 |
| [09 研究级抽样](labs/09.07/README.md) | 09.07 矩阵打包 | 自建工程和基准，黑盒验收 |

课程共 136 个 Lab、12 个阶段项目和 1 个毕业项目。当前有 **11 项可实际练习**，其余 138 项提供设计规格。[上卷](docs/volume1.md) 覆盖测量和硬件，[中卷](docs/volume2.md) 覆盖系统工程，[下卷](docs/volume3.md) 覆盖计算内核、MPI 和毕业研究。抽样题无需提前完成整卷，先阅读各自的能力要求。

## 常用命令

| 命令 | 作用 |
|---|---|
| `make list` | 列出全部 149 项，区分练习和设计 |
| `make show ID=09.07` | 查看先修、题目和验收要求 |
| `make grade ID=P01` | 构建并检查自己的项目 |
| `make reference ID=04.03` | 只运行该题参考实现 |
| `make verify` | 检查课程结构，运行当前平台全部已交付参考实现 |
| `make sanitize` | 用 ASan 和 UBSan 检查受 CMake 管理的参考程序，禁止拿此构建测速 |
| `make score ID=01.01 POINTS="25 22 12 16 6"` | 录入人工评审分，须先通过自己的自动检查 |

各项记录位于 reports/模式/编号/时间戳。不同机器的结果单独分析。对速度结论有疑问时，先读[同一段代码为什么会测出速度差](docs/evidence/README.md)。

## 切换到 Linux

需要支持 C++20 的 GCC 或 Clang、CMake 3.16+、Make、Python 3.9+。在 Linux 独立工作目录中使用相同命令。避免共享 macOS 生成的 CMake 缓存。本机若使用已配置的 Lima default，可在仓库根目录执行以下命令，将题面和自己的代码复制到来宾临时目录。请先在宿主机保存修改，临时目录里的修改不会反向同步。

```sh
limactl start default
limactl shell default -- bash -c 'set -e; d=$(mktemp -d); echo "$d"; cp -R CMakeLists.txt Makefile include labs tests tools projects docs solutions "$d/"; cd "$d"; make doctor; make grade ID=01.08'
```

Linux 题尚未作答时也会显示 TODO。只想验证环境可把 grade 换成 reference。用完并确认没有其他任务占用后，可执行 `limactl stop default`。
