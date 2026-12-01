#!/usr/bin/env python3
"""
Automated test harness for the compiler.

Convention:
    test/lexer/valid/*.c    -> must lex with ZERO lexical errors
    test/lexer/invalid/*.c  -> must produce >=1 lexical error
    test/parser/valid/*.c     -> must lex AND parse with ZERO errors
    test/parser/invalid/*.c   -> must produce >=1 lexical/syntax error

Unlike the old run.sh (which just dumped raw output to a text file for a
human to eyeball), this script gives a pass/fail verdict for every file and
a non-zero exit code if anything regresses, so it can be wired into CI or
run before every commit: `python test/run_tests.py`.
"""
import pathlib
import re
import sys

TESTS_DIR = pathlib.Path(__file__).resolve().parent
SRC_DIR = TESTS_DIR.parent / "src"
sys.path.insert(0, str(SRC_DIR))

from phase1_lexical_analysis.lexer import build_lexer             # noqa: E402
from phase2_syntax_analysis.parser import parse_source    # noqa: E402
from common.errors import clear_errors, lex_errors, syntax_errors, semantic_errors  # noqa: E402
from phase3_intermediate_code.semantic_analyzer import analyze  # noqa: E402
from phase3_intermediate_code.ir_generator import generate, GenError  # noqa: E402
from phase3_intermediate_code.tac import format_module  # noqa: E402
from phase3_intermediate_code.tac_interpreter import run_ir, IRError, RunError  # noqa: E402


def run_lexer_only(code: str):
    clear_errors()
    lexer = build_lexer()
    lexer.lineno = 1
    lexer.input(code)
    while lexer.token():
        pass
    return list(lex_errors)


def run_full_pipeline(code: str):
    clear_errors()
    ast = parse_source(code)
    return list(lex_errors), list(syntax_errors), ast


def check_phase1(path: pathlib.Path, expect_valid: bool) -> tuple[bool, str]:
    code = path.read_text()
    errors = run_lexer_only(code)
    ok = (not errors) if expect_valid else bool(errors)
    detail = "" if ok else f"expected {'no errors' if expect_valid else 'an error'}, got {errors}"
    return ok, detail


def check_phase2(path: pathlib.Path, expect_valid: bool) -> tuple[bool, str]:
    code = path.read_text()
    lex_errs, syn_errs, ast = run_full_pipeline(code)
    has_errors = bool(lex_errs or syn_errs) or ast is None
    ok = (not has_errors) if expect_valid else has_errors
    detail = "" if ok else f"expected {'success' if expect_valid else 'a failure'}, got lex={lex_errs} syntax={syn_errs}"
    return ok, detail


def expected_errors(path: pathlib.Path) -> list[str]:
    """Messages a rejected program must produce: every `// expect: TEXT` comment in the file
    (one per error), or the text of NAME.err next to it."""
    found = re.findall(r"//\s*expect:\s*(.+?)\s*$", path.read_text(), re.M)
    err_file = path.with_suffix(".err")
    if not found and err_file.exists():
        found = [err_file.read_text().strip()]
    return found


def check_semantic(path: pathlib.Path, expect_valid: bool) -> tuple[bool, str]:
    """Phase 3a: parse then analyze.
    correct and edge programs -> no lexical, syntax or semantic errors
    incorrect programs        -> parse cleanly, then exactly one semantic error per `// expect:` comment
                                 (or one error matching NAME.err), each containing its expected text;
                                 a file the grammar rejects is matched against its syntax errors instead"""
    code = path.read_text()
    lex_errs, syn_errs, ast = run_full_pipeline(code)
    if lex_errs or syn_errs or ast is None:
        wants = [] if expect_valid else expected_errors(path)
        text = "\n".join(lex_errs + syn_errs)
        if wants and all(w in text for w in wants):       # a program the grammar rejects, as the file says
            return True, ""
        return False, f"does not parse: lex={lex_errs} syntax={syn_errs}"
    result = analyze(ast)
    errs = list(semantic_errors)
    if expect_valid:
        return (not errs), ("" if not errs else f"unexpected errors: {errs}")
    if not errs:
        # the semantic pass accepts it; the generator may still reject it
        try:
            generate(ast, result)
        except GenError as exc:
            errs = [f"semantic error at line {exc.line}: {exc.message}"]
    wants = expected_errors(path)
    if len(errs) != max(1, len(wants)):
        return False, f"expected {max(1, len(wants))} semantic error(s), got {len(errs)}: {errs}"
    left = list(errs)
    for want in wants:
        hit = next((e for e in left if want in e), None)
        if hit is None:
            return False, f"expected an error containing {want!r}, got {errs}"
        left.remove(hit)
    return True, ""


def check_run(path: pathlib.Path) -> tuple[str, str]:
    """Phase 3b: compile to IR, run it in the interpreter, compare stdout with
    NAME.expected. Optional NAME.args (command line) and NAME.in (stdin).
    Returns PASS, FAIL or SKIP (SKIP = no .expected file)."""
    code = path.read_text()
    lex_errs, syn_errs, ast = run_full_pipeline(code)
    if lex_errs or syn_errs or ast is None:
        return "FAIL", f"does not parse: lex={lex_errs} syntax={syn_errs}"
    result = analyze(ast)
    if semantic_errors:
        return "FAIL", f"semantic errors: {list(semantic_errors)}"
    try:
        ir_text = format_module(generate(ast, result))
    except GenError as exc:
        return "FAIL", f"line {exc.line}: {exc.message}"
    expected_file = path.with_suffix(".expected")
    if not expected_file.exists():
        return "SKIP", "no .expected file"
    args_file = path.with_suffix(".args")
    args = args_file.read_text().split() if args_file.exists() else []
    in_file = path.with_suffix(".in")
    stdin = in_file.read_bytes() if in_file.exists() else b""
    try:
        out, _ = run_ir(ir_text, args, stdin)
    except (IRError, RunError) as exc:
        return "FAIL", f"interpreter: {exc}"
    if out != expected_file.read_bytes():
        return "FAIL", f"output differs: got {out[:60]!r}"
    return "PASS", ""


def c_files(directory: pathlib.Path, patterns=("*.c",)) -> list[pathlib.Path]:
    return sorted(p for pat in patterns for p in directory.glob(pat))


def run_run_suite(label: str, files: list[pathlib.Path]) -> tuple[int, int, int]:
    passed = failed = skipped = 0
    for path in files:
        status, detail = check_run(path)
        print(f"  [{status}] {label}/{path.parent.name}/{path.name}" if path.parent.parent.name == "features"
              else f"  [{status}] {label}/{path.name}", end="")
        print(f"  -- {detail}" if detail else "")
        if status == "PASS":
            passed += 1
        elif status == "FAIL":
            failed += 1
        else:
            skipped += 1
    return passed, failed, skipped


def run_suite(label: str, files: list[pathlib.Path], expect_valid: bool, checker) -> tuple[int, int]:
    passed = 0
    total = 0
    for path in files:
        total += 1
        ok, detail = checker(path, expect_valid)
        status = "PASS" if ok else "FAIL"
        where = f"{path.parent.name}/{path.name}" if path.parent.parent.name == "features" else path.name
        print(f"  [{status}] {label}/{where}" + (f"  -- {detail}" if detail else ""))
        if ok:
            passed += 1
    return passed, total


def run_unit_tests() -> tuple[int, int]:
    """Run every test_* function in test/unit/*.py (plain asserts, no framework)."""
    import importlib.util

    unit_dir = TESTS_DIR / "unit"
    passed = 0
    total = 0
    if not unit_dir.exists():
        return passed, total
    for path in sorted(unit_dir.glob("test_*.py")):
        spec = importlib.util.spec_from_file_location(path.stem, path)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        for name in sorted(dir(module)):
            if not name.startswith("test_"):
                continue
            total += 1
            try:
                getattr(module, name)()
                passed += 1
                print(f"  [PASS] unit/{path.stem}::{name}")
            except Exception as exc:  # noqa: BLE001 - report any failure, keep going
                print(f"  [FAIL] unit/{path.stem}::{name}  -- {exc!r}")
    return passed, total


def main() -> int:
    strict = "--no-skips" in sys.argv[1:]
    feat = TESTS_DIR / "features"
    valid_progs = c_files(TESTS_DIR / "regression") + c_files(feat, ("*/correct*.c", "*/edge*.c"))
    suites = [
        ("lexer/valid", c_files(TESTS_DIR / "lexer" / "valid"), True, check_phase1),
        ("lexer/invalid", c_files(TESTS_DIR / "lexer" / "invalid"), False, check_phase1),
        ("parser/valid", c_files(TESTS_DIR / "parser" / "valid"), True, check_phase2),
        ("parser/invalid", c_files(TESTS_DIR / "parser" / "invalid"), False, check_phase2),
        ("regression + features: correct/edge (semantic)", valid_progs, True, check_semantic),
        ("features: incorrect (semantic)", c_files(feat, ("*/incorrect*.c",)), False, check_semantic),
    ]

    grand_passed = 0
    grand_total = 0
    print("=" * 60)
    print(" Compiler Test Suite")
    print("=" * 60)
    for label, files, expect_valid, checker in suites:
        print(f"\n{label}  (expect {'valid' if expect_valid else 'invalid'} programs)")
        passed, total = run_suite(label, files, expect_valid, checker)
        grand_passed += passed
        grand_total += total

    skipped = 0
    if valid_progs:
        print("\ncorrect and edge programs (compile + run)  (SKIP = no .expected file)")
        rp, rf, skipped = run_run_suite("run", valid_progs)
        grand_passed += rp
        grand_total += rp + rf
        if strict:
            grand_total += skipped

    print("\nunit tests")
    unit_passed, unit_total = run_unit_tests()

    print("\n" + "=" * 60)
    print(f" Result: {grand_passed}/{grand_total} test cases passed")
    if skipped:
        print(f" Skipped: {skipped} program(s) without an .expected file"
              + (" (counted as failures: --no-skips)" if strict else ""))
    if unit_total:
        print(f" Unit tests: {unit_passed}/{unit_total} passed")
    print("=" * 60)
    ok = grand_passed == grand_total and unit_passed == unit_total
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
