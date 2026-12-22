#!/usr/bin/env python3
"""Part (c) of Proposition 'with a triangle': for k <= 5 the triangle plus any k cycle
lengths in arithmetic progression (difference 1 or 2, all lengths between 3 and 3k+1)
give a harmonic sum above B_k. Exact arithmetic, standard library only.
Prints, for k = 2..8, the minimum over all such progressions and B_k; exits 1 if the
claim fails for some k <= 5."""
from fractions import Fraction as F
import sys

def B(k):
    return sum(F(1, 2 * j) for j in range(2, k + 1))

bad = 0
for k in range(2, 9):
    n = 3 * k + 1
    best = None
    for t in (1, 2):
        for l in range(3, n + 1):
            terms = [l + t * i for i in range(k)]
            if terms[-1] > n:
                break
            s = sum(F(1, x) for x in set(terms) | {3})
            if best is None or s < best[0]:
                best = (s, t, l)
    ok = best[0] > B(k)
    print(f"k={k} min={float(best[0]):.6f} (difference {best[1]}, first length {best[2]}) "
          f"B_k={float(B(k)):.6f} {'above' if ok else 'NOT above'}")
    if k <= 5 and not ok:
        bad = 1
sys.exit(bad)
