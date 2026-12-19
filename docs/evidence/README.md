# 一个值得复查的 A/A 结果

M2，macOS 15.6.1，Apple Clang 17，Release。把同一份点积计算分别标成 A 和 B。每轮 31 对，种子 71，额外延迟为 0。先在每对内算 B−A，再按种子抽取 2000 组配对差，报告中位数及百分位区间。

| 数据 | 中位数 ns/次 | 95% 自助区间 ns/次 |
|---|---:|---:|
| [首次](dot-0.csv) | −0.656 | [−4.242, −0.320] |
| [独立进程重放](dot-0-repeat.csv) | −0.160 | [−1.465, 1.301] |

第一轮看上去 B 更快。第二轮的区间包含 0。A 和 B 调用同一个函数，无法从这个结果推出 B 有算法优势。两轮之间还可能有系统活动、热状态、校准批量、样本相关性等差异，仅靠 CSV 无从确认哪一种主导。

**练习**　先按 AB 与 BA 分组。比较先执行者的时间，查看顺序是否足以解释第一轮结果。再提前固定复跑次数和最小有意义差异，不能重复到出现想要的结论为止。

在仓库根目录复算保存的样本。此处会导入参考分析器，建议做完 P01 再看。

```sh
python3 - <<'PY'
from pathlib import Path
from solutions.P01.analysis import analyze
for path in sorted(Path("docs/evidence").glob("*.csv")):
    r = analyze(path.read_text(), 31, 71)
    print(path.name, r["median"], r["low"], r["high"])
PY
```

[首轮所有负载的摘要](summary.txt) · [运行记录](dot-0.json)
