"""MIPS code generator. Every phase 3 valid program must give the .expected output under SPIM at -O0."""
import pathlib
import shutil
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "src"))


def test_all_valid_programs_under_spim_at_every_level():
    if shutil.which("spim") is None:                      # skip, not fail, without a simulator
        print("    (spim not installed: skipped)")
        return
    import run_spim
    bad = [f"{c.name} -O{lv}: {msg}" for lv in (0, 1, 2) for c in sorted(run_spim.VALID.glob("*.c"))
           for ok, msg in [run_spim.run_case(c, lv)] if not ok]
    assert not bad, "; ".join(bad)


def test_asm_layout():
    try:
        import ply  # noqa: F401
    except ImportError:
        print("    (ply missing: skipped)")
        return
    import subprocess
    (ROOT / "out").mkdir(exist_ok=True)
    src = ROOT / "test" / "regression" / "functions_recursion.c"
    out = subprocess.run([sys.executable, "-B", str(ROOT / "src" / "main.py"), str(src), "-O0", "-o", str(ROOT / "out" / "_m12.s")],
                         capture_output=True, text=True)
    assert out.returncode == 0, out.stdout + out.stderr
    asm = pathlib.Path(str(ROOT / "out" / "_m12.s")).read_text()
    for needle in (".globl main", "\nmain:", "\nf_main:", "\n__print_float:", "jr $ra"):
        assert needle in asm, needle
