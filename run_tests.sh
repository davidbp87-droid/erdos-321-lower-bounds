#!/bin/sh
set -e
cd "$(dirname "$0")"
cc -O2 -o relation_finder relation_finder.c
# controls
echo "1 2 3 4 5" | ./relation_finder 2>/dev/null | grep -qx NONE
echo "1 2 3 4 5 6" | ./relation_finder 2>/dev/null | head -1 | grep -q '^REL'
python3 - << 'PY'
import json, subprocess
w = json.load(open('witnesses.json'))
for N in sorted(w, key=int):
    A = w[N]
    out = subprocess.run(['./relation_finder'], input=' '.join(map(str, A)),
                         capture_output=True, text=True)
    assert out.stdout.startswith('NONE'), (N, out.stdout, out.stderr)
    print(f'C finder: N={N} |A|={len(A)} NONE')
# negative control
out = subprocess.run(['./relation_finder'],
                     input=' '.join(map(str, sorted(w['90'] + [6]))),
                     capture_output=True, text=True)
assert out.stdout.startswith('REL'), out.stdout
print('C finder negative control: witness(90)+{6} ->', out.stdout.splitlines()[0])
PY
python3 verify.py
echo "RUN_TESTS PASS"
