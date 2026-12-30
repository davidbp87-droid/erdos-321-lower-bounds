#!/usr/bin/env python3
"""Independent exact verifier (second implementation, pure Python).

A set A has distinct reciprocal subset sums iff there is no nonzero
eps in {-1,0,1}^A with sum eps_a / a = 0.

Partition A into the core (largest prime factor <= 13) and groups
G_p = {a in A : largest prime factor of a is p} for primes p > 13.
For N <= 120 such a p occurs in at most one prime factor slot of any
a <= N with multiplicity one in the sense that no other element of A
outside G_p is divisible by p unless it is in G_p itself... more
precisely: if a <= 120 is divisible by p > 13 and has a prime factor
q > p, then a >= p*q > 13*17 = 221 > 120, impossible; if a is
divisible by p^2 then a >= 17^2 = 289 > 120.  Hence the elements of
A divisible by p are exactly G_p, each of the form p*m with p not
dividing m.

In a relation sum eps_a/a = 0, multiply by p and reduce in the local
ring Z_(p): with S_p = sum_{a in G_p} eps_a / (a/p), we need
S_p = -p*T where T has denominator coprime to p, so S_p = 0 or
p divides the numerator of S_p in lowest terms.  We enumerate the
finitely many sign patterns on each G_p satisfying this, and for the
core we enumerate all signed sums of each half exactly as scaled
integers (scale = lcm of core elements, Python big integers) and
meet in the middle.  No floating point anywhere.
"""
import itertools, json, sys
from fractions import Fraction
from math import gcd

def lpf(a):
    d, m = 2, 1
    while d * d <= a:
        while a % d == 0:
            m = d; a //= d
        d += 1
    return max(m, a)

def find_relation(A):
    A = sorted(A)
    core = [a for a in A if lpf(a) <= 13]
    groups = {}
    for a in A:
        p = lpf(a)
        if p > 13:
            groups.setdefault(p, []).append(a)
    group_options = []
    for p, g in sorted(groups.items()):
        opts = []
        for e in itertools.product([-1, 0, 1], repeat=len(g)):
            Sp = sum(Fraction(x, a // p) for x, a in zip(e, g))
            if Sp == 0 or Sp.numerator % p == 0:
                contrib = sum(Fraction(x, a) for x, a in zip(e, g))
                opts.append((e, contrib))
        group_options.append((p, g, opts))
    L = 1
    for a in core:
        L = L // gcd(L, a) * a
    h = len(core) // 2
    halves = [core[:h], core[h:]]
    signed = []
    for c in halves:
        d = {}
        for e in itertools.product([-1, 0, 1], repeat=len(c)):
            s = sum(x * (L // a) for x, a in zip(e, c))
            if s not in d:
                d[s] = e
        signed.append(d)
    for choice in itertools.product(*[o for _, _, o in group_options]) if group_options else [()]:
        target = -sum(o[1] for o in choice)  # core signed sum must equal this
        scaled = target * L
        if scaled.denominator != 1:
            continue
        need = int(scaled)
        for s, e1 in signed[0].items():
            e2 = signed[1].get(need - s)
            if e2 is None:
                continue
            rel = [(a, x) for a, x in zip(halves[0], e1) if x]
            rel += [(a, x) for a, x in zip(halves[1], e2) if x]
            for (p, g, _), o in zip(group_options, choice):
                rel += [(a, x) for a, x in zip(g, o[0]) if x]
            if rel:
                assert sum(Fraction(x, a) for a, x in rel) == 0
                return sorted(rel)
    return None

def main():
    witnesses = json.load(open('witnesses.json'))
    # negative / positive controls
    assert find_relation([1, 2, 3, 4, 5]) is None
    rel = find_relation([1, 2, 3, 4, 5, 6])
    assert rel is not None and sum(Fraction(x, a) for a, x in rel) == 0, rel
    print('controls: [1..5] no relation; [1..6] relation', rel)
    results = {}
    for N in sorted(witnesses, key=int):
        A = witnesses[N]
        assert len(set(A)) == len(A) and all(1 <= a <= int(N) for a in A)
        rel = find_relation(A)
        assert rel is None, (N, rel)
        results[N] = len(A)
        print(f'N={N}: |A|={len(A)} distinct reciprocal subset sums verified')
    # negative control: adding 6 to the N=90 witness creates a relation
    A90 = witnesses['90']
    rel = find_relation(sorted(A90 + [6]))
    assert rel is not None
    print('negative control: witness(90) + {6} has relation', rel)
    json.dump(results, open('results.json', 'w'), indent=1)
    print('ALL PASS', results)

if __name__ == '__main__':
    main()
