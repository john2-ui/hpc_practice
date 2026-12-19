"""Run from any folder. Keep chosen policy fixed before evaluating holdout."""
import csv
import datetime
import json
import os
import platform
import statistics
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[2]
out = root / "reports/study" / datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
out.mkdir(parents=True)
binary = out / "trial"
compiler = os.environ.get("CXX", "c++")
cmd = [compiler, "-O3", "-std=c++20", "-pthread", "-I", str(root/"include"),
       str(Path(__file__).with_name("study.cpp")), "-o", str(binary)]
subprocess.run(cmd, check=True)


def collect(split, seed):
    path = out / f"{split}-{seed}.csv"
    with path.open("w") as f:
        subprocess.run([binary, split, str(seed)], stdout=f, check=True)
    groups = {}
    with path.open() as f:
        for row in csv.DictReader(f):
            shape = tuple(int(row[k]) for k in ("m", "k", "n"))
            groups.setdefault(shape, {}).setdefault(int(row["variant"]), []).append(int(row["time_ns"]))
    assert len(groups)==4
    for arms in groups.values():
        assert set(arms)==set(range(4)) and all(len(a)==21 for a in arms.values())
    return groups


def size_key(shape):
    m,k,n=shape
    return int(m*k*n>=1_000_000)


def medians(arms):
    return [statistics.median(arms[i]) for i in range(4)]


dev = collect("dev", 801)
choice = []
for group in (0,1):
    scores = [medians(v) for s,v in dev.items() if size_key(s)==group]
    choice.append(min(range(4),key=lambda k:sum(v[k]/v[0] for v in scores)))
manifest = {"command":cmd,"platform":platform.platform(),"version":
            subprocess.check_output([compiler,"--version"],text=True).splitlines()[0],
            "rule":"M*K*N >= 1000000", "choice":choice,"tolerance":1e-4,
            "hypothesis":"frozen policy no more than 10% slower than fastest median in all holdouts"}
(out/"frozen.json").write_text(json.dumps(manifest, indent=2))
print("frozen choices",choice)
passed=True
for seed in (802,803):
    for shape,arms in collect("holdout", seed).items():
        med=medians(arms)
        chosen=choice[size_key(shape)]
        ratio=med[chosen]/min(med)
        diffs=[a-b for a,b in zip(arms[chosen],arms[0])]
        print(seed,shape,med,"chosen",chosen,"ratio",round(ratio,3),"paired_ns",statistics.median(diffs))
        passed &= ratio<=1.1
print("within 10% on all held-out cases:",passed)
print("artifacts:",out)
