#!/bin/sh
# Write what every phase produces for a test program, one folder per program under logs/.
#   tools/make_logs.sh                  every program in test/  (also rewrites logs/summary.txt)
#   tools/make_logs.sh prog.c ...       only these programs
# For test/features/09_structs/correct.c the folder logs/features/09_structs/correct/ holds:
#   1_tokens.txt  2_symbols.txt  3_ast.txt          phases 1-2
#   4_semantic.txt                                   phase 3: scopes, types, frame layout
#   5_tac.txt                                        phase 3: three-address code
#   6_tac_optimized.txt  7_optimizer_stats.txt       phase 4: optimiser at -O2
#   8_assembly.s                                     phase 4: MIPS assembly
#   9_output.txt                                     the program run on SPIM (.in / .args used if present)
#   errors.txt                                       only for a rejected program: the compiler's messages
cd "$(dirname "$0")/.." || exit 1
make -s >/dev/null || exit 1
C=bin/compiler
if [ $# -gt 0 ]; then FILES="$*"; else FILES=$(find test -name '*.c' | sort); rm -rf logs; fi
mkdir -p logs
for f in $FILES; do
  rel=${f#test/}; [ "$rel" = "$f" ] && rel=custom/$(basename "$f")
  d=logs/${rel%.c}; rm -rf "$d"; mkdir -p "$d"
  stage() { # name, output file, compiler arguments
    if $C "$f" "$@" >"$d/.tmp" 2>&1; then mv "$d/.tmp" "$d/$1"; shift; else mv "$d/.tmp" "$d/errors.txt"; return 1; fi
  }
  status=compiled
  stage 1_tokens.txt --tokens && stage 2_symbols.txt --symbols && stage 3_ast.txt --ast &&
  stage 4_semantic.txt --semantic && stage 5_tac.txt --tac &&
  stage 6_tac_optimized.txt --opt-tac -O2 && stage 7_optimizer_stats.txt --stats -O2 &&
  $C "$f" -O2 -o "$d/8_assembly.s" >/dev/null 2>"$d/errors.txt" || status="rejected ($(grep -c 'rror' "$d/errors.txt") error lines, see errors.txt)"
  [ "$status" = compiled ] && rm -f "$d/errors.txt"
  [ -f "$d/errors.txt" ] && sed -i '/^Syntax analysis successful\.$/d' "$d/errors.txt"
  if [ "$status" = compiled ] && command -v spim >/dev/null; then
    src=${f%.c}; in=/dev/null; [ -f "$src.in" ] && in=$src.in
    timeout 60 spim -quiet -file "$d/8_assembly.s" $(cat "$src.args" 2>/dev/null) <"$in" 2>&1 | sed '1,5d' >"$d/9_output.txt"
  fi
  printf '%-58s %s\n' "$f" "$status" | tee -a logs/summary.txt
done
