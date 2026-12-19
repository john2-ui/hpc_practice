import math
import pathlib
import random
import subprocess
import sys

dst = pathlib.Path(sys.argv[1]).resolve()
subprocess.run(["sh","build.sh"],cwd=dst,check=True,timeout=45)
rng = random.Random(907)
for m,k,n in [(1,1,1),(5,7,11),(8,3,4),(17,1,3),(3,13,18),(16,16,16)]:
    a = [rng.randint(-15,15)/8 for _ in range(m*k)]
    b = [rng.randint(-15,15)/8 for _ in range(k*n)]
    c = [sum(a[i*k+p]*b[p*n+j] for p in range(k)) for i in range(m) for j in range(n)]
    data = " ".join(map(str,[m,k,n]+a+b))+"\n"
    values = list(map(float,subprocess.check_output([dst/"pack"],input=data,text=True,timeout=5).split()))
    expected = a+b+c
    if len(values)!=len(expected) or any(not math.isclose(x,y,abs_tol=1e-6,rel_tol=1e-6)
                                         for x,y in zip(values,expected)):
        raise ValueError((m,k,n,"unpack or product"))
print("CHECKS OK")
