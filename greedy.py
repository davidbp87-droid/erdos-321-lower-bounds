#!/usr/bin/env python3
"""Heuristic witness search: greedy insertion with exact admissibility
checks by the compiled C relation finder (./relation_finder).
Writes witnesses.json. The search is heuristic; verification is exact
(see verify.py)."""
import json, random, subprocess

def has_relation(A):
    out = subprocess.run(['./relation_finder'], input=' '.join(map(str, A)),
                         capture_output=True, text=True)
    assert out.stdout, out.stderr
    return not out.stdout.startswith('NONE')

def greedy(N, order):
    A = []
    for a in order:
        if not has_relation(A + [a]):
            A.append(a)
    return sorted(A)

def main():
    res = {}
    for N in range(75, 121, 5):
        orders = [list(range(N, 0, -1))]
        for seed in range(4):
            o = list(range(1, N + 1))
            random.Random(1000 * N + seed).shuffle(o)
            orders.append(o)
        best = max((greedy(N, o) for o in orders), key=len)
        res[N] = best
        print(N, len(best), best, flush=True)
    json.dump(res, open('witnesses.json', 'w'))

if __name__ == '__main__':
    main()
