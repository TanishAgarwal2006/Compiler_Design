# Guide

## 1. Set up

```bash
pip install ply              # or: make setup  (creates venv/)
sudo apt install spim gcc    # spim = simulator, gcc = test oracle only
make                         # creates bin/compiler
```

## 2. Compile and run a program

```bash
bin/compiler hello.c -o hello.s            # -O0 | -O1 (default) | -O2
spim -quiet -file hello.s arg1 arg2 < input.txt
```

SPIM prints a 5-line banner first. `./run.sh` strips it; with plain `spim -quiet` you will see it.
The exit status of `spim` is the return value of `main`.

Useful inspection flags:

```bash
bin/compiler hello.c -o hello.ir --opt-tac -O2   # optimised TAC
bin/compiler hello.c --stats -O2                 # what the optimiser did, static instruction counts
bin/compiler hello.c --ast                       # phase 2 output
```

## 3. Verify everything (do this once on a machine with PLY + SPIM)

```bash
make test                      # 1. phase 1-4 tests  2. unit tests
ALL_LEVELS=1 ./run.sh          # every valid program on SPIM at -O0/-O1/-O2, every invalid one rejected
python3 tools/run_spim.py -O2  # same check from Python, one level
```

Expected: `N passed, 0 failed`. If a program fails on SPIM:

1. `OPT=-O0 ./run.sh`: if it passes at -O0 but fails at -O1 the bug is in the optimiser or allocator.
2. `./run.sh --ir`: compares the TAC interpreter with gcc; a failure here is a front-end/IR bug, not a back-end one.
3. `NOPASS=inline bin/compiler x.c -O2 ...` turns inlining/tail calls off to isolate them.
4. `tools/mini_mips.py` (a library, used by `test/unit/test_regalloc.py`/`test_inline_tail.py`) emulates the `.s` in Python; its poisoning of caller-saved registers after each call finds allocator bugs.

Last full run (PLY 3.11 + SPIM 8.0): `make test` 310/310 cases and 117/117 unit tests; `ALL_LEVELS=1 ./run.sh` 400 passed, 0 failed;
`test/runtime/run_runtime_tests.sh` 18/18. Read the TAC of any program with `bin/compiler x.c --opt-tac`.

C leaves the order of evaluating call arguments unspecified: this compiler goes left to right, gcc right to left.
A test whose output depends on it (`printf("%d %d", f(), g())` with side effects) will disagree with gcc: use separate statements.

## 4. How a test is laid out

Each feature has a folder `test/features/NN_name/` with programs of three kinds (details in [../test/FEATURE_TESTS.md](../test/FEATURE_TESTS.md)):

- `correct*.c` and `edge*.c` (several per feature are fine, named after what they cover) plus `NAME.expected` (stdout from gcc, from g++ for lambdas; if missing, gcc's output is used), optional `NAME.in` (stdin) and `NAME.args` (command line). Print a `[section]` line before every group of checks.
- `incorrect*.c`: wrong code, one file per kind of mistake; put `// expect: TEXT` at the end of every line that must give an error. The test passes when each marked line gives one error containing its TEXT and no other error appears. A file the grammar rejects is checked against its syntax errors; a file needs its own `main` unless the missing `main` is the point.

`test/regression/NAME.c` follows the same rules for `.expected`, `.in` and `.args`. Start every new program with a comment saying what it covers.

## 5. Adding a language feature

Every feature crosses the same four places, in this order:

1. `semantic_analyzer.py`: accept and type-check it (and drop the "unsupported feature" error).
2. `ir_generator.py`: lower it to TAC. If a new IR op is needed, update the docstring in `tac.py` and the loader in `tac_interpreter.py`.
3. `tac_interpreter.py`: the executable specification; it must agree with gcc.
4. `mips_function.py` / `mips_runtime.py`: MIPS lowering.

Add the feature's folder in `test/features/` (correct, edge and incorrect programs, `.expected` from gcc) and run `ALL_LEVELS=1 ./run.sh`.
The designs of the features are in [DESIGN_DECISIONS.md](DESIGN_DECISIONS.md) and [TRANSLATION.md](TRANSLATION.md); ideas that were not built are listed in [PROJECT_DESCRIPTION.md](PROJECT_DESCRIPTION.md) section 7.

Generator invariant to keep: no multi-instruction sequence writes its destination register before its last read of a source
(the allocator may give a result and a dying source the same register).

## 6. Troubleshooting

| Symptom | Cause |
| --- | --- |
| `No module named 'ply'` | `pip install ply` |
| `bin/compiler not found` | run `make` |
| `spim not found: falling back to --ir` | install SPIM; until then `run.sh` only checks the IR, not the assembly |
| stale parser behaviour | delete `parsetab.py` and `parser.out` (PLY regenerates them) |
