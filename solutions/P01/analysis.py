"""Analyze raw rows without dropping slow samples."""
import csv
import io
import random
import statistics
import subprocess


def analyze(csv_text, pairs, seed):
    rows = list(csv.reader(io.StringIO(csv_text)))
    if pairs < 1 or not rows or rows.pop(0) != ["pair", "arm", "count", "ns"]:
        raise ValueError("header")
    if len(rows) != 2 * pairs:
        raise ValueError("incomplete pairs")
    diffs, order = [], []
    batch = int(rows[0][2]) if len(rows[0]) == 4 else 0
    for i in range(pairs):
        times = {}
        for row in rows[2*i:2*i+2]:
            index, arm, count, duration = row
            if (int(index) != i or arm not in ("A", "B") or arm in times
                    or int(count) != batch or batch <= 0 or int(duration) < 0):
                raise ValueError("invalid row")
            times[arm] = int(duration)
        order.append("".join(times))
        diffs.append((times["B"] - times["A"]) / batch)
    rng = random.Random(seed)
    boot = sorted(statistics.median(rng.choices(diffs, k=pairs)) for _ in range(2000))

    def q(p):
        x = p * (len(boot)-1)
        i = int(x)
        return boot[i] + (x-i)*(boot[i+1]-boot[i])

    lo, hi = q(.025), q(.975)
    return dict(order=order, median=statistics.median(diffs), low=lo, high=hi,
                verdict="B slower" if lo > 0 else "A slower" if hi < 0 else "uncertain")


def replay(binary, manifest):
    command = [str(binary), manifest["case"], str(manifest["pairs"]),
               str(manifest["seed"]), str(manifest["delay_us"])]
    raw = subprocess.check_output(command, text=True, timeout=30)
    result = analyze(raw, manifest["pairs"], manifest["seed"])
    if result["order"] != manifest["order"]:
        raise ValueError("order mismatch")
    return raw, result
