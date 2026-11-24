#!/usr/bin/env python3
"""Compile C programs to MIPS, run them under SPIM, compare with NAME.expected.

    python3 tools/run_spim.py [-O0|-O1|-O2] [file.c ...]     (default: every phase 3 valid program)

Honours NAME.in (stdin) and NAME.args (command line). Needs `spim` on the PATH.
Exit status is 1 when any program fails.
"""
import pathlib
import re
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
VALID = ROOT / "test" / "regression"
BANNER = re.compile(r"^(SPIM Version|Copyright|All Rights Reserved|See the file README|Loaded:)")


def strip_banner(text: str) -> str:
    """Drop the leading SPIM banner lines (program output is kept untouched)."""
    lines = text.split("\n")
    while lines and BANNER.match(lines[0]):
        lines.pop(0)
    return "\n".join(lines)


def run_case(c_file: pathlib.Path, level: int = 0, keep=None):
    """Return (ok, message). `keep` = directory to leave the .s file in."""
    base = c_file.with_suffix("")
    want = base.with_suffix(".expected")
    if not want.exists():
        return True, "skipped (no .expected)"
    work = pathlib.Path(keep) if keep else pathlib.Path(tempfile.mkdtemp())
    work.mkdir(parents=True, exist_ok=True)
    asm = work / (c_file.stem + ".s")
    comp = subprocess.run([sys.executable, "-B", str(ROOT / "src" / "main.py"), str(c_file),
                           "-S", str(asm), f"-O{level}"], capture_output=True, text=True)
    if comp.returncode != 0:
        return False, "compile failed: " + (comp.stdout + comp.stderr).strip().splitlines()[-1]
    args = base.with_suffix(".args").read_text().split() if base.with_suffix(".args").exists() else []
    stdin = base.with_suffix(".in")
    with open(stdin, "rb") if stdin.exists() else open("/dev/null", "rb") as fin:
        try:
            run = subprocess.run(["spim", "-quiet", "-file", str(asm), *args], stdin=fin,
                                 capture_output=True, text=True, timeout=120)
        except subprocess.TimeoutExpired:
            return False, "timeout"
    got = strip_banner(run.stdout)
    if got != want.read_text():
        return False, "output differs" + (f" ({run.stderr.strip().splitlines()[0]})" if run.stderr.strip() else "")
    return True, "ok"


def main(argv) -> int:
    level = 0
    files = []
    for a in argv:
        if a in ("-O0", "-O1", "-O2"):
            level = int(a[2])
        else:
            files.append(pathlib.Path(a))
    files = files or sorted(VALID.glob("*.c"))
    failed = 0
    for f in files:
        ok, msg = run_case(f, level)
        failed += not ok
        print(f"  [{'PASS' if ok else 'FAIL'}] {f.name}  -- {msg}" if not ok else f"  [PASS] {f.name}")
    print(f"\nSPIM at -O{level}: {len(files) - failed} passed, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
