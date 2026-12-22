"""Hydrogen test runner.

Checks build tools, configures CMake, builds Hydrogen and the test
application, runs the C++ test suite, and reports results.
"""

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
TEST_EXE = BUILD / "hydrogen_tests.exe"


def run(cmd, **kwargs):
    print(f"$ {' '.join(map(str, cmd))}")
    return subprocess.run(cmd, **kwargs)


def check_tools():
    required = ["cmake", "g++", "python"]
    missing = []
    for tool in required:
        try:
            subprocess.run([tool, "--version"], capture_output=True, check=True)
        except Exception:
            missing.append(tool)
    if missing:
        print(f"FAIL: missing required tools: {', '.join(missing)}")
        return False
    print("OK: required build tools present")
    return True


def configure():
    return run(["cmake", "-S", str(ROOT), "-B", str(BUILD)]).returncode == 0


def build():
    return run(["cmake", "--build", str(BUILD), "--config", "Release"]).returncode == 0


def run_tests():
    if not TEST_EXE.exists():
        print(f"FAIL: test executable not found: {TEST_EXE}")
        return False
    result = run([str(TEST_EXE)])
    return result.returncode == 0


def main():
    print("=" * 60)
    print("Hydrogen test runner")
    print("=" * 60)

    ok = True
    ok = check_tools() and ok

    if ok:
        print("\n[1/3] Configuring CMake ...")
        ok = configure() and ok

    if ok:
        print("\n[2/3] Building Hydrogen and test suite ...")
        ok = build() and ok

    if ok:
        print("\n[3/3] Running C++ test suite ...")
        ok = run_tests() and ok

    print("\nResult ...")
    if ok:
        print("PASS: Hydrogen built and all tests passed.")
        print(f"Test executable: {TEST_EXE}")
    else:
        print("FAIL: See output above.")

    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
