"""Course navigation, isolated builds and local assessment."""
import argparse
import extended
import datetime
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
os.chdir(root)
items = json.loads(Path("docs/catalog.json").read_text())
catalog = {item["id"]: item for item in items}
host = "macOS" if sys.platform == "darwin" else platform.system()
weights = {"correctness":25, "performance":30, "engineering":15, "analysis":20, "research":10}


def shell(args, **kw):
    return subprocess.run(args, check=True, **kw)


def stamp():
    return datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S.%fZ")


def supported(item):
    return item["platform"] in ("ARM64", host)


def usable(key):
    if key not in catalog:
        raise SystemExit("未知编号，请运行 make list")
    item = catalog[key]
    if not item["ready"]:
        raise SystemExit("此任务只有设计规格，见 " + item["path"])
    if not supported(item):
        raise SystemExit("此题需要 " + item["platform"] + "，本机为 " + host)


def prepare(mode):
    directory = root/"build"/mode
    args = ["cmake", "-S", ".", "-B", directory,
            "-DREFERENCE=" + ("OFF" if mode=="student" else "ON"),
            "-DSANITIZE=" + ("ON" if mode=="sanitized" else "OFF"),
            "-DCMAKE_BUILD_TYPE=" + ("Debug" if mode=="sanitized" else "Release"),
            "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON"]
    if not (directory/"CMakeCache.txt").exists() and shutil.which("ninja"):
        args += ["-G", "Ninja"]
    shell(args)
    return directory


def evaluate(key, directory):
    mode = directory.name
    if (root/"tests/cases"/(key+".cpp")).exists():
        return extended.execute(key,mode)
    target = {"P01":"kernels","04.03":"pool"}.get(key, "lab"+key[-2:])
    out = Path("reports")/mode/key/stamp()
    out.mkdir(parents=True)
    meta = dict(task=key, mode=mode, machine=platform.machine(),
                system=platform.platform(), timestamp=out.name, passed=False)
    command = [directory/target]
    if key=="P01":
        src = "projects" if mode=="student" else "solutions"
        command = [sys.executable,"tests/project.py",directory/target,src+"/P01/analysis.py",out]
    if key=="09.07":
        src = "labs" if mode=="student" else "solutions"
        command = [sys.executable,"tests/packing.py",src+"/09.07"]
    try:
        if key!="09.07":
            shell(["cmake","--build",directory,"--target",target,"--parallel","4"])
        commands = json.loads((directory/"compile_commands.json").read_text())
        meta["compile"] = [c["command"] for c in commands if target+".dir" in c["command"]]
        if key=="09.07":
            meta["compile"] = ["sh build.sh"]
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, timeout=90)
        (out/"output.txt").write_text(result.stdout)
        print(result.stdout if key=="P01" else result.stdout[-350:])
        meta["passed"] = result.returncode==0 and "CHECKS OK" in result.stdout
    finally:
        (out/"result.json").write_text(json.dumps(meta, indent=2))
        print(key, "自动检查通过，报告待评" if meta["passed"] else "未通过", out)
    return meta["passed"]


def score(key, points):
    paths = sorted((Path("reports/student")/key).glob("*/result.json"))
    if not paths or not json.loads(paths[-1].read_text())["passed"]:
        raise SystemExit("请先通过学生版自动检查")
    if len(points)!=5 or any(not 0<=v<=m for v,m in zip(points,weights.values())):
        raise SystemExit("按顺序填入五项评审分，上限 25 30 15 20 10")
    record = dict(points=dict(zip(weights,points)), total=sum(points),
                  eligible=points[0]==25, source="manual review")
    (paths[-1].parent/("review-"+stamp()+".json")).write_text(json.dumps(record,indent=2))
    print(record, "正确性门槛通过" if record["eligible"] else "需修正正确性")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices="list doctor show grade reference verify sanitize score".split())
    parser.add_argument("id", nargs="?", default="01.01")
    parser.add_argument("points", nargs="*", type=int)
    opt = parser.parse_args()
    action, key = opt.action, opt.id.upper()
    if action=="list":
        for x in items:
            state = "练习" if x["ready"] else "设计"
            print(x["id"], state, x["platform"], x["title"])
        return
    if action=="doctor":
        print(platform.platform(), platform.machine(), "Python",platform.python_version())
        for exe in ("c++","cmake","make","ninja","perf","mpicxx","mpiexec"):
            print(exe, shutil.which(exe) or "未发现")
        if host=="macOS":
            probe = subprocess.run(["xcrun","--find","xctrace"], capture_output=True,text=True)
            print("xctrace", probe.stdout.strip() or "不可用，仅影响 Instruments 时间线")
        shell(["c++","--version"])
        shell(["cmake","--version"])
        shell(["c++","-std=c++20","-x","c++","-fsyntax-only","-"],
              input="#include <memory>\nint main(){auto p=std::make_unique_for_overwrite<int[]>(2);}",text=True)
        print("目录",len(catalog),"可练习",sum(x["ready"] for x in items))
        return
    if action=="show" and key in catalog:
        print(json.dumps(catalog[key],ensure_ascii=False,indent=2))
        return
    if action in ("verify","sanitize"):
        shell([sys.executable,"tests/check_course.py"])
        mode = "reference" if action=="verify" else "sanitized"
        directory = prepare(mode)
        keys = [k for k,x in catalog.items() if x["ready"] and supported(x)]
        new_keys = [k for k in keys if (root/"tests/cases"/(k+".cpp")).exists()]
        keys = [k for k in keys if k not in new_keys]
        if mode=="sanitized":
            # Guard memory correctness separately from the performance decision.
            shell(["cmake","--build",directory,"--parallel","4"])
            shell(["ctest","--output-on-failure"],cwd=directory)
            for case in ("empty","copy","dot"):
                shell([directory/"kernels",case,"5","1","0"],stdout=subprocess.DEVNULL)
        else:
            results=[evaluate(k,directory) for k in keys]
            if not all(results):
                raise SystemExit(1)
        if not extended.batch(new_keys,mode):
            raise SystemExit(1)
        return
    usable(key)
    if action=="score":
        return score(key,opt.points)
    mode = "student" if action=="grade" else "reference"
    directory = root/"build"/mode if (root/"tests/cases"/(key+".cpp")).exists() else prepare(mode)
    if not evaluate(key,directory):
        raise SystemExit(1)


if __name__=="__main__":
    main()
