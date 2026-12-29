#!/usr/bin/env python3
"""Verify every Linux shell script is LF-only and passes `bash -n`.

Usage: python build-tools/check_shell_scripts.py [extra-root ...]
No script is executed; syntax check only. Fails on CRLF/CR bytes or syntax errors.
"""
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]

def find_bash():
    exe = shutil.which("bash")
    if exe:
        return exe
    if sys.platform == "win32":
        for candidate in (r"C:\Program Files\Git\bin\bash.exe", r"C:\Program Files\Git\usr\bin\bash.exe"):
            if Path(candidate).is_file():
                return candidate
    return None

def scripts_under(root: Path):
    if root.resolve() == ROOT.resolve():
        try:
            out = subprocess.check_output(["git", "-C", str(root), "ls-files", "*.sh"], text=True)
            return [root / line.strip() for line in out.splitlines() if line.strip()]
        except Exception:
            pass
    return sorted(root.rglob("*.sh"))

def main():
    roots = [ROOT] + [Path(arg) for arg in sys.argv[1:]]
    bash = find_bash()
    checked = 0
    failures = []
    for root in roots:
        if not root.exists():
            failures.append(f"missing root: {root}")
            continue
        for path in scripts_under(root):
            if not path.is_file() or ".git" in path.parts:
                continue
            data = path.read_bytes()
            checked += 1
            if b"\r" in data:
                failures.append(f"CRLF/CR detected: {path}")
            if bash:
                result = subprocess.run([bash, "-n", str(path)], capture_output=True, text=True)
                if result.returncode != 0:
                    failures.append(f"bash -n failed: {path}: {result.stderr.strip()}")
            elif sys.platform != "win32":
                failures.append(f"bash not found for syntax check: {path}")
    if failures:
        print("\n".join(failures))
        return 1
    print(f"PASS: {checked} shell scripts are LF-only and pass bash -n" if bash else
          f"PASS: {checked} shell scripts are LF-only (bash unavailable for syntax check)")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
