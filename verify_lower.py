#!/usr/bin/env python3
"""Check a lower-bound certificate: lambda(G) >= k.

Usage: python3 verify_lower.py FIRST_ROW "v1 v2 ... vm" "s1 ... sk"

FIRST_ROW is the first row of a circulant adjacency matrix (0/1 string,
symmetric: row[j] == row[n-j]). The script applies the local
complementations at v1, ..., vm in this order (local complementation at v
toggles every pair of neighbours of v), then checks that {s1, ..., sk} is an
independent set of the resulting graph. Pure Python, no dependency.
"""
import sys, itertools

def circulant(row):
    n = len(row)
    for j in range(1, n):
        if row[j] != row[n - j]:
            sys.exit("first row is not symmetric")
    if row[0] != "0":
        sys.exit("loop at vertex 0")
    return n, {frozenset((i, j)) for i in range(n) for j in range(n)
               if i != j and row[(j - i) % n] == "1"}

def local_complement(n, edges, v):
    nb = [u for u in range(n) if frozenset((u, v)) in edges]
    for a, b in itertools.combinations(nb, 2):
        edges ^= {frozenset((a, b))}
    return edges

row, seq, ind = sys.argv[1], sys.argv[2].split(), sys.argv[3].split()
n, edges = circulant(row)
for v in map(int, seq):
    assert 0 <= v < n
    edges = local_complement(n, edges, v)
S = sorted(set(map(int, ind)))
assert len(S) == len(ind) and all(0 <= s < n for s in S)
ok = all(frozenset((a, b)) not in edges for a, b in itertools.combinations(S, 2))
print(f"n = {n}: after {len(seq)} local complementations, "
      f"{{{', '.join(map(str, S))}}} is independent: {ok}")
sys.exit(0 if ok else 1)
