"""Public behavioral tests and an experiment record for MiniBenchmark."""
import importlib.util
import json
import pathlib
import platform
import subprocess
import sys

binary, module, destination = map(pathlib.Path, sys.argv[1:])
spec = importlib.util.spec_from_file_location("analysis", module)
impl = importlib.util.module_from_spec(spec)
spec.loader.exec_module(impl)


def check(ok, message):
    if not ok:
        raise ValueError(message)


def invalid(f):
    try:
        f()
    except ValueError:
        return
    raise AssertionError("invalid data accepted")


fixture = "pair,arm,count,ns\n0,B,2,8\n0,A,2,8\n1,A,2,6\n1,B,2,6\n"
r = impl.analyze(fixture, 2, 42)
check(r["verdict"] == "uncertain" and r["median"] == 0, "A/A")
for bad in [fixture[:-4], fixture.replace("0,A", "0,B"),
            fixture.replace(",2,", ",0,"), fixture.replace(",8", ",-1"),
            fixture.replace("1,B", "2,B")]:
    invalid(lambda: impl.analyze(bad, 2, 42))
for value, label in [(12, "B slower"), (4, "A slower")]:
    raw = fixture.replace("B,2,8", "B,2," + str(value)).replace("B,2,6", "B,2," + str(value-2))
    r = impl.analyze(raw, 2, 42)
    check(r["median"] == (value-8)/2 and r["verdict"] == label, "sign or unit")

destination.mkdir(parents=True, exist_ok=True)
for name in ["empty", "copy", "dot"]:
    for delay in [0, 1000]:
        tag = name + "-" + str(delay)
        raw = subprocess.check_output([str(binary), name, "31", "71", str(delay)],
                                      text=True, timeout=20)
        (destination / (tag+".csv")).write_text(raw)
        r = impl.analyze(raw, 31, 71)
        check(abs(r["order"].count("AB")-r["order"].count("BA")) <= 1, "balance")
        if delay:
            check(r["verdict"] == "B slower", "injected delay not detected")
        manifest = dict(case=name, pairs=31, seed=71, delay_us=delay,
                        host=platform.platform(), **r)
        (destination / (tag+".json")).write_text(json.dumps(manifest, indent=2))
        second, again = impl.replay(binary, manifest)
        check(again["order"] == r["order"], "seed replay")
        (destination / (tag+"-repeat.csv")).write_text(second)
        invalid(lambda: impl.replay(binary, dict(manifest, order=[])))
        print(tag, r["verdict"], "B-A ns/call", r["median"], [r["low"],r["high"]])
print("CHECKS OK")
