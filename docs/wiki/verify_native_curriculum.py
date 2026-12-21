#!/usr/bin/env python3
"""Compile and check a trusted C++ embedding fixture against a prebuilt r483 library."""
import argparse, pathlib, subprocess, tempfile
here = pathlib.Path(__file__).resolve().parent / "native"

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("source", type=pathlib.Path, help="checkout with src/xtal and a built lib/libxtal.a")
    a = p.parse_args()
    src = a.source.resolve()
    lib = src / "lib" / "libxtal.a"
    if not lib.is_file():
        p.error("build lib/libxtal.a in the pinned checkout first, as described in chapter 14")
    with tempfile.TemporaryDirectory(prefix="xtal-native-") as d:
        exe = pathlib.Path(d) / "host"
        blob = pathlib.Path(d) / "generated.xtalc"
        args = ["g++", "-O2", "-fno-rtti", "-fno-exceptions", "-DNDEBUG",
                "-DXTAL_USE_PTHREAD_TLS", "-I", str(src / "src" / "xtal"),
                str(here / "course_contracts.cpp"), str(lib), "-lpthread", "-o", str(exe)]
        subprocess.run(args, check=True, timeout=90)
        result = subprocess.run([str(exe), str(here / "course_return.xtal"), str(blob)],
                                cwd=d, capture_output=True, timeout=15)
        stdout = result.stdout.decode("utf-8").replace("\r\n", "\n")
        expected = (here / "course_native_expected.txt").read_text(encoding="utf-8")
        print(stdout, end="")
        if result.returncode != 0 or stdout != expected or result.stderr:
            print(f"FAIL: exit={result.returncode}, stderr={result.stderr!r}")
            return 1
        print("PASS: exact stdout, empty stderr, exit 0")
        return 0

if __name__ == "__main__":
    raise SystemExit(main())
