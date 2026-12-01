#!/bin/bash
# Regenerates the M11 runtime harnesses, runs each through SPIM and diffs.
# Usage: test/runtime/run_runtime_tests.sh      (needs python3 and spim)
cd "$(dirname "$0")" || exit 1
python3 -B ../../tools/make_runtime_test.py >/dev/null || exit 1
pass=0; fail=0
for s in *.s; do
    n=${s%.s}
    spim -quiet -file "$s" < "$n.in" 2>&1 \
        | sed -E '/^(SPIM Version|Copyright|All Rights Reserved|See the file README|Loaded:)/d' > "/tmp/rt_$n.out"
    if diff -q "/tmp/rt_$n.out" "$n.expected" >/dev/null; then pass=$((pass+1)); echo "PASS $n"
    else fail=$((fail+1)); echo "FAIL $n"; diff "/tmp/rt_$n.out" "$n.expected" | head -8; fi
done
echo "runtime: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
