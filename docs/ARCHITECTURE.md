# Architecture

![Compiler architecture](diagrams/compiler-architecture.svg)

```text
C source
  |  Phase 1  src/phase1_lexical_analysis   lexer.py token_defs.py           -> tokens, lexical errors
  v
  |  Phase 2  src/phase2_syntax_analysis    parser.py ast_nodes.py           -> AST, syntax errors
  v
  |  Phase 3  src/phase3_intermediate_code  semantic_analyzer.py symbol_table.py type_system.py
  |                                         ir_generator.py tac.py           -> checked AST, TAC (IR)
  |                                         tac_interpreter.py                  (runs the IR: the test oracle)
  v
  |  Phase 4  src/phase4_optimization_codegen
  |           optimizer.py inliner.py ir_utils.py                            -> optimised TAC
  |           register_allocator.py frame.py                                 -> registers, stack frame
  |           mips_function.py mips_generator.py mips_runtime.py             -> MIPS .s
  v
SPIM
```

`src/main.py` is the only driver; `src/common/` holds what several phases share (errors, literal helpers, logging, symbol report).
The IR is the contract between phase 3 and phase 4 (`src/phase3_intermediate_code/README.md`, "Contract with phase 4").

## Error flow

A lexical, syntax or semantic error means exit code 1 and no output file. Phase 2 recovers at `;` (panic mode) so one mistake is
reported once; because that can leave a partial tree, phase 3 never runs after a syntax error.

## Back-end data flow

`IRModule` -> `optimize` (per function: CFG clean-up, constant folding/propagation, algebra, DCE; at -O2 also CSE, LICM; the inliner and
tail-call pass run first at -O2, repeated to a fixpoint) -> per function `lower_calls`, liveness, `register_allocator.colour`,
`frame.allocate` -> `FunctionGen` (instruction selection) -> `generate_mips` (data section, `main:` stub, runtime library).

![Back-end pipeline](diagrams/backend-pipeline.svg)

How each construct is translated: [TRANSLATION.md](TRANSLATION.md).

## Commands

| Task | Command |
| --- | --- |
| Compile | `bin/compiler prog.c -o prog.s [-O0\|-O1\|-O2]` |
| Inspect phases | `bin/compiler prog.c --tokens \| --ast \| --symbols \| --semantic \| --opt-tac \| --stats` |
| Run the IR | `python3 src/phase3_intermediate_code/tac_interpreter.py prog.ir [args]` |
| All tests | `make test`, then `ALL_LEVELS=1 ./run.sh` |

More: `docs/GUIDE.md`. Scope: `README.md` and `docs/DESIGN_DECISIONS.md`.
