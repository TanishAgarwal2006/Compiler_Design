# Diagrams

Plain SVG, so they render on GitHub and in any browser. Re-draw by editing the SVG text directly.

| Diagram | Shows | Used in |
| --- | --- | --- |
| [compiler-architecture](compiler-architecture.svg) | source to SPIM: every phase, the symbol table, the TAC interpreter oracle | `README.md`, `docs/TRANSLATION.md`, `docs/ARCHITECTURE.md` |
| [backend-pipeline](backend-pipeline.svg) | phase 4: optimiser passes by level, call lowering, liveness, colouring, frame, selection | `src/phase4_optimization_codegen/README.md`, `docs/ARCHITECTURE.md` |
| [feature-map](feature-map.svg) | share of the 28 listed features working in each phase | `docs/FEATURES.md` |
| [test-suite](test-suite.svg) | per feature: correct and edge programs, rejected errors checked | `README.md`, `test/FEATURE_TESTS.md` |

Flowcharts for individual constructs are Mermaid blocks inside [`docs/TRANSLATION.md`](../TRANSLATION.md).
