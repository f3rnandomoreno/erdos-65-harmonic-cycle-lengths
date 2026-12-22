#!/usr/bin/env python3
"""Independent finite check, standard library only (graphs come from nauty's geng on stdin).

usage: geng -q [-dD] n m:m | python3 check_cells.py d

For every graph, find the set of cycle lengths by depth-first search from the least
vertex of each cycle, and compare s(G) with B_d = sum_{j=2}^d 1/(2j) in exact rationals.
"""
import sys
from fractions import Fraction


def read_graph6(s):
    n = ord(s[0]) - 63
    bits = [(ord(c) - 63) >> k & 1 for c in s[1:] for k in range(5, -1, -1)]
    adj, i = [set() for _ in range(n)], 0
    for v in range(n):
        for u in range(v):
            if bits[i]:
                adj[u].add(v)
                adj[v].add(u)
            i += 1
    return adj


def cycle_lengths(adj):
    n, found = len(adj), set()

    def walk(root, v, seen, k):
        for w in adj[v]:
            if w == root and k >= 3:
                found.add(k)
            elif w > root and w not in seen:
                walk(root, w, seen | {w}, k + 1)
        return

    for r in range(n):
        if len(found) == n - 2:
            break
        walk(r, r, frozenset([r]), 1)
    return found


def is_complete_bipartite(adj, d):
    n = len(adj)
    small = [v for v in range(n) if len(adj[v]) == n - d]
    for side in ([small] if n != 2 * d else [[v for v in range(n) if v not in adj[0]]]):
        A = set(side)
        if len(A) == d and all(adj[v] == (set(range(n)) - A if v in A else A) for v in range(n)):
            return True
    return False


def main():
    d = int(sys.argv[1])
    bound = sum(Fraction(1, 2 * j) for j in range(2, d + 1))
    total = below = equal = equal_other = 0
    for line in sys.stdin:
        adj = read_graph6(line.strip())
        s = sum(Fraction(1, l) for l in cycle_lengths(adj))
        total += 1
        below += s < bound
        if s == bound:
            equal += 1
            equal_other += not is_complete_bipartite(adj, d)
    print(f"d={d} graphs={total} below={below} equal={equal} equal_not_K={equal_other}")
    sys.exit(bool(below or equal_other))


if __name__ == "__main__":
    main()
