#!/usr/bin/env python3
"""Run Xtal r483 curriculum scripts with their exact output/diagnostic expectations."""
import argparse, json, pathlib, subprocess, sys
here = pathlib.Path(__file__).resolve().parent

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("interpreter", type=pathlib.Path, help="path to the locally built r483 xtal.exe")
    p.add_argument("names", nargs="*", help="optional case names, without .xtal")
    a = p.parse_args()
    directory = here / "course"
    records = json.loads((directory / "expected.json").read_text(encoding="utf-8"))
    assert set(records) == {f.stem for f in directory.glob("*.xtal")}, "fixture/expectation inventory differs"
    names = a.names or sorted(records)
    invalid = sorted(set(names) - records.keys())
    if invalid:
        p.error("unknown case: " + ", ".join(invalid))
    bad = 0
    for name in names:
        record = records[name]
        try:
            r = subprocess.run([str(a.interpreter.resolve()), name + ".xtal"], cwd=directory,
                               capture_output=True, timeout=10)
            out = r.stdout.decode("utf-8").replace("\r\n", "\n")
            err = r.stderr.decode("utf-8").replace("\r\n", "\n")
            markers = record.get("stderr_contains", [])
            error_ok = all(x in err for x in markers) if markers else not err
            ok = r.returncode == record.get("exit", 0) and out == record["stdout"] and error_ok
            if not ok:
                print(f"{name}: FAIL exit={r.returncode} stdout={out!r} stderr={err!r}")
        except (OSError, UnicodeError, subprocess.TimeoutExpired) as e:
            ok = False
            print(f"{name}: FAIL {e}")
        if ok:
            print(f"{name}: PASS")
        else:
            bad += 1
    print(f"{len(names)-bad}/{len(names)} passed")
    return bool(bad)

if __name__ == "__main__":
    sys.exit(main())
