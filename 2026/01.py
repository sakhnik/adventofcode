#!/usr/bin/env python

from collections import defaultdict

f = defaultdict(int)

with open('01.txt', 'r') as fin:
    for i in fin:
        f[int(i.strip())] += 1

v = [(c, i) for (i, c) in f.items()]
v.sort()
print(v[-1][1] * v[-2][1] * v[-3][1])
print(v[0][1] * v[1][1] * v[2][1])
