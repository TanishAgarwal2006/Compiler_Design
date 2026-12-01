"""MIPS runtime library, run through SPIM by test/runtime/run_runtime_tests.sh."""
import pathlib
import shutil
import subprocess

RUNNER = pathlib.Path(__file__).resolve().parents[1] / "runtime" / "run_runtime_tests.sh"


def test_runtime_harnesses_under_spim():
    if shutil.which("spim") is None:                      # skip, not fail, without a simulator
        print("    (spim not installed: skipped)")
        return
    result = subprocess.run([str(RUNNER)], capture_output=True, text=True)
    assert result.returncode == 0, result.stdout[-1500:]
    assert "0 failed" in result.stdout


def test_runtime_module_shape():
    import sys
    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2] / "src"))
    from phase4_optimization_codegen.mips_runtime import RUNTIME_ASM, RUNTIME_DATA
    for name in ("__peekc", "__skipws", "__read_int", "__read_char", "__read_float", "__read_str",
                 "__atoi", "__print_pad", "__print_float"):
        assert f"\n{name}:" in RUNTIME_ASM, name
    assert "@ADV" not in RUNTIME_ASM and "__rbuf:" in RUNTIME_DATA
    forbidden = ("$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
                 "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7", "$fp")
    code = "\n".join(l.split("#")[0] for l in RUNTIME_ASM.splitlines())
    assert not [r for r in forbidden if r + "," in code or r + ")" in code or r + " " in code]
