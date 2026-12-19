"""Build isolated exercise drivers. Never add solutions to student include paths."""
import concurrent.futures as futures
import datetime
import hashlib
import json
import os
from pathlib import Path
import platform
import shlex
import shutil
import subprocess
import sys

ROOT=Path(__file__).resolve().parents[1]
MAC=sys.platform=="darwin"


def execute(key, mode, report=None, args=None):
    project="." not in key
    stage=int(key.split(".")[0] if not project else key[1:] if key.startswith("P") else 12)
    mpi=stage==12 and key!="C01"
    omp=key in ("07.05","10.12")
    src=ROOT/("solutions" if mode!="student" else "projects" if project else "labs")/key
    exe=ROOT/"build"/mode/("task-"+key)
    exe.parent.mkdir(exist_ok=True,parents=True)
    cc=os.environ.get("MPICXX" if mpi else "CXX","mpicxx" if mpi else "c++")
    flags=["-std=c++20","-pthread","-I"+str(src),"-I"+str(ROOT/"include")]
    if mode=="sanitized":
        flags+=["-g","-O1","-fsanitize=address,undefined","-fno-omit-frame-pointer"]
    else:
        flags+=shlex.split(os.environ.get("HPC_FLAGS","-O3 -DNDEBUG"))
    if mpi:
        flags+=["-DHPC_MPI","-DOMPI_SKIP_MPICXX=1"]
    if MAC:
        flags+=["-framework","Accelerate"]
    else:
        flags+=["-ldl"]
    if omp:
        if MAC:
            prefix=Path(os.environ.get("LIBOMP","/opt/homebrew/opt/libomp"))
            flags+=["-Xpreprocessor","-fopenmp","-I"+str(prefix/"include"),
                    "-L"+str(prefix/"lib"),"-lomp","-Wl,-rpath,"+str(prefix/"lib")]
        else:
            flags+=["-fopenmp"]
    if key=="05.03":
        flags.append(str(ROOT/"include/link_step.cpp"))
    if key=="05.12":
        flags+=["-rdynamic"]
    driver=ROOT/"tests"/"cases"/(key+".cpp")
    cmd=[cc,*flags,str(driver),"-o",str(exe)]
    if stage>=9:
        cmd=["sh","build.sh",str(driver),*flags]
    if args is not None:
        cmd=args
    out=report or ROOT/"reports"/mode/key/datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S.%fZ")
    out.mkdir(parents=True,exist_ok=True)
    meta=dict(task=key,mode=mode,system=platform.platform(),compile=cmd,passed=False)
    env=dict(os.environ,CXX=cc,HPC_TARGET=str(exe),OMP_NUM_THREADS="2",OMP_DYNAMIC="FALSE")
    if mode=="sanitized":
        env["UBSAN_OPTIONS"]="halt_on_error=1"
        if mpi:
            env["ASAN_OPTIONS"]="detect_leaks=0"
    commands=[]
    try:
        if stage>=9 and not (src/"build.sh").exists():
            raise ValueError("请按 docs/runner.md 创建 build.sh 与 solution.hpp")
        if exe.exists():
            exe.unlink()
        with (out/"compile.log").open("w") as log:
            subprocess.run(cmd,cwd=src,env=env,stdout=log,stderr=subprocess.STDOUT,
                           timeout=150,check=True)
        meta["sha256"]=hashlib.sha256(exe.read_bytes()).hexdigest()
        runs=[int(os.environ.get("HPC_RANKS","2"))] if mpi else [1]
        if mpi and key!="12.02" and runs[0]!=1:
            runs.insert(0,1)
        for count in runs:
            run=(["mpiexec","-n",str(count)] if mpi else [])+[str(exe)]
            commands.append(run)
            r=subprocess.run(run,env=env,cwd=src,timeout=100,text=True,
                             stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
            with (out/"output.txt").open("a") as log:
                print(shlex.join(run),file=log)
                print(r.stdout,file=log)
            if r.returncode or "CHECKS OK" not in r.stdout or "runtime error:" in r.stdout:
                raise ValueError(r.stdout[-800:])
        meta["passed"]=True
    except (OSError,subprocess.SubprocessError,ValueError) as error:
        meta["error"]=str(error)
        print(key,str(error)[-450:],flush=True)
        if (out/"compile.log").exists():
            print((out/"compile.log").read_text()[:800],flush=True)
    finally:
        meta["commands"]=commands
        (out/"result.json").write_text(json.dumps(meta,ensure_ascii=False,indent=2))
    print(key,"PASS" if meta["passed"] else "FAIL",out,flush=True)
    return meta["passed"]


def batch(keys,mode):
    with futures.ThreadPoolExecutor(max_workers=int(os.getenv("HPC_JOBS","3"))) as pool:
        results=list(pool.map(lambda k:execute(k,mode),keys))
    failed=[k for k,ok in zip(keys,results) if not ok]
    print("checked",len(keys),"failed",failed)
    return not failed


if __name__=="__main__":
    data=json.loads((ROOT/"docs/catalog.json").read_text())
    keys=[x["id"] for x in data if x["platform"] in ("ARM64","macOS" if MAC else "Linux")
          and (ROOT/"tests/cases"/(x["id"]+".cpp")).is_file()
          and (len(sys.argv)==1 or any(x["id"].startswith(p) for p in sys.argv[1:]))]
    if not keys or not batch(keys,os.getenv("HPC_MODE","reference")):
        sys.exit(1)
