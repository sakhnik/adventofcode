import re
from collections import defaultdict
from z3 import Real, Solver, sat

points = defaultdict(lambda: None)


def point(name):
    if points[name] is None:
        points[name] = (Real(f"{name}_x"), Real(f"{name}_y"))
    return points[name]


s = Solver()

with open("07.txt") as f:
    for line in map(str.strip, f):
        if not line:
            continue
        if m := re.fullmatch(r"(\w+) is at (-?\d+),(-?\d+)", line):
            p = point(m[1])
            s.add(p[0] == int(m[2]), p[1] == int(m[3]))
        elif m := re.fullmatch(r"(\w+) is ([+-]\d+),([+-]\d+) from (\w+)", line):
            p, q = point(m[1]), point(m[4])
            s.add(p[0] == q[0] + int(m[2]), p[1] == q[1] + int(m[3]))
        elif m := re.fullmatch(r"(\w+) is between (\w+) and (\w+)", line):
            p, a, b = point(m[1]), point(m[2]), point(m[3])
            s.add(2 * p[0] == a[0] + b[0], 2 * p[1] == a[1] + b[1])
        else:
            raise ValueError(f"Unrecognized line: {line}")

if s.check() != sat:
    raise SystemExit("No integer solution")
model = s.model()

for name in ("SHOVEL", "X"):
    x, y = points[name]
    vx = model.eval(x, model_completion=True)
    vy = model.eval(y, model_completion=True)

    print(f"{name}: {vx},{vy}")
