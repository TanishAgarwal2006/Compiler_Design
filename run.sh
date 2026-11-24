#!/bin/bash
# Usage: ./run.sh [EXECUTABLE] [--ir]      (default bin/compiler; build it with `make`)
# For every program in test/regression and every correct*.c and edge*.c in test/features: compile to MIPS, run it under SPIM, compare with
# NAME.expected (gcc output as fallback). Every invalid program must be rejected (exit 1,
# no output file, message contains NAME.err). Then runs the unit tests (test/run_tests.py).
#   OPT=-O1        optimisation level (default -O1);  ALL_LEVELS=1 runs -O0, -O1 and -O2
#   --ir           skip SPIM: run the IR through the TAC interpreter instead (also used when spim is missing)
# Simulator: SPIM 8.0 (`spim -quiet -file prog.s [args] < input`). Exit code is non-zero on any failure.
EXE=bin/compiler; MODE=spim
for a in "$@"; do case $a in --ir) MODE=ir;; *) EXE=$a;; esac; done
[ -x "$EXE" ] || { echo "$EXE not found; run 'make' first"; exit 2; }
if [ $MODE = spim ] && ! command -v spim > /dev/null; then echo "spim not found: falling back to --ir (TAC interpreter)"; MODE=ir; fi
PY=python3; [ -x venv/bin/python ] && PY=venv/bin/python
REG=test/regression; FEAT=test/features; OUT=out/asm
pass=0; fail=0
mkdir -p "$OUT"

ok()  { echo "  [PASS] $1"; pass=$((pass+1)); }
bad() { echo "  [FAIL] $1  -- $2"; fail=$((fail+1)); }
strip_banner() { sed -E '1,/^Loaded:/{/^(SPIM Version|Copyright|All Rights Reserved|See the file README|Loaded:)/d}' "$1"; }

# run_valid LEVEL: compile + execute every valid program, compare with the expected output
run_valid() {
    local lvl=$1 c name base out args in want
    echo "== correct and edge programs at $lvl ($MODE)"
    while IFS= read -r c; do
        name=${c#$REG/}; name=${name#$FEAT/}; base=${c%.c}
        args=""; [ -f "$base.args" ] && args=$(cat "$base.args")
        in=/dev/null; [ -f "$base.in" ] && in="$base.in"
        if [ $MODE = spim ]; then out="$OUT/${name%.c}.s"; else out="$OUT/${name%.c}.ir"; fi
        mkdir -p "$(dirname "$out")"
        if ! "$EXE" "$c" -o "$out" $lvl > "$OUT/compile.log" 2>&1; then
            bad "$name" "compile failed: $(head -1 "$OUT/compile.log")"; continue; fi
        if [ $MODE = spim ]; then
            spim -quiet -file "$out" $args < "$in" > "$OUT/raw.out" 2> "$OUT/run.err"; strip_banner "$OUT/raw.out" > "$OUT/actual.out"
        else
            $PY src/phase3_intermediate_code/tac_interpreter.py "$out" $args < "$in" > "$OUT/actual.out" 2> "$OUT/run.err"
        fi
        if [ -f "$base.expected" ]; then want="$base.expected"
        elif command -v gcc > /dev/null && gcc -w -include stdio.h -include stdlib.h -x c "$c" -o "$OUT/oracle.bin" 2>/dev/null; then
            "$OUT/oracle.bin" $args < "$in" > "$OUT/oracle.out" 2>/dev/null; want="$OUT/oracle.out"
        else echo "  [SKIP] $name  -- no oracle (no .expected, no gcc)"; continue; fi
        if diff -q "$want" "$OUT/actual.out" > /dev/null; then ok "$name"
        else bad "$name" "output differs from $(basename "$want")"; fi
    done < <({ find "$REG" -name '*.c'; find "$FEAT" \( -name 'correct*.c' -o -name 'edge*.c' \); } 2>/dev/null | sort)
}

if [ -n "$ALL_LEVELS" ]; then for l in -O0 -O1 -O2; do run_valid $l; done; else run_valid "${OPT:--O1}"; fi

echo "== incorrect programs (must be rejected with exit code 1 and the expected messages)"
while IFS= read -r c; do
    name=${c#$FEAT/}; base=${c%.c}; out="$OUT/${name%.c}.s"
    mkdir -p "$(dirname "$out")"; rm -f "$out"
    "$EXE" "$c" -o "$out" > "$OUT/compile.log" 2>&1; code=$?
    if [ $code -ne 1 ]; then bad "$name" "exit code $code, expected 1"
    elif [ -e "$out" ]; then bad "$name" "output file written despite the error"
    else
        want=""; msg=""
        # every `// expect: TEXT` comment (or the text of NAME.err) must appear in the compiler output
        if grep -q '// *expect:' "$c"; then want=$(sed -n 's|.*// *expect: *\(.*[^ ]\) *$|\1|p' "$c"); elif [ -f "$base.err" ]; then want=$(cat "$base.err"); fi
        while IFS= read -r w; do [ -n "$w" ] && ! grep -qF -- "$w" "$OUT/compile.log" && msg="$w"; done <<< "$want"
        if [ -n "$msg" ]; then bad "$name" "message not found: $msg"; else ok "$name"; fi
    fi
done < <(find "$FEAT" -name 'incorrect*.c' 2>/dev/null | sort)
rm -f "$OUT"/compile.log "$OUT"/raw.out "$OUT"/actual.out "$OUT"/run.err "$OUT"/oracle.*

echo "== phase 1-2 checks and unit tests"
$PY test/run_tests.py | tail -6; [ "${PIPESTATUS[0]}" -eq 0 ] || fail=$((fail+1))

echo
echo "via $EXE ($MODE): $pass passed, $fail failed"
[ $fail -eq 0 ]
