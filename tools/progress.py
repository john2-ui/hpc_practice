"""Read local student artifacts only. Do not mark reference runs as solved."""
from collections import Counter
import json
from pathlib import Path
import platform

root=Path(__file__).resolve().parents[1]
items=json.loads((root/"docs/catalog.json").read_text())
host="macOS" if platform.system()=="Darwin" else platform.system()
stages={}
next_task=None
for task in items:
    label=task["stage"]
    key=task["id"]
    stage=stages.setdefault(label,Counter())
    runs=sorted((root/"reports/student"/key).glob("*/result.json"))
    if not runs:
        state="new" if task["platform"] in ("ARM64",host) else "other"
    elif not json.loads(runs[-1].read_text())["passed"]:
        state="retry"
    else:
        reviews=sorted(runs[-1].parent.glob("review-*.json"))
        if not reviews:
            state="unreviewed"
        else:
            state="reviewed" if json.loads(reviews[-1].read_text())["eligible"] else "retry"
    if next_task is None and state in ("new","retry") and task["platform"] in ("ARM64",host):
        next_task=key
    stage[state]+=1

print("已评  待评  重试  未做  其他平台   阶段")
for label,c in stages.items():
    print("  ".join(f"{c[s]:>3}" for s in ("reviewed","unreviewed","retry","new","other")), "     ",label)
if next_task:
    print("下一项可练习",next_task," · make show ID="+next_task)
print("仅统计最近一次个人验收，未检查验收后源码的变更。")
