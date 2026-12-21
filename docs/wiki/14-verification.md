# Reproduction, results, version differences and limits

**English** · [日本語](ja/14-verification.md) · [繁體中文](zh-TW/14-verification.md)

### Rebuild and rerun
Requirements: Git, GNU make, g++, ar, ranlib, strip, pthread and Python 3 (only the checker needs Python). Measured on Linux x86-64 with g++ 14.2.0 (Debian 14.2.0-19). Start with a separate checkout to exclude stale precompiled headers and test artifacts. Do not run unidentified historical binaries.
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
git rev-parse HEAD
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
W is the **absolute path to the shared docs/wiki root**. Run the upstream test program in gcc/ because it expects ../test. The Makefile writes gcc/ objects, lib/libxtal.a, bin/ executables and a precompiled header, hence the fresh checkout. Warnings including old Japanese encodings occurred; no source edits or suppressed warnings were used to give a cleaner result. [gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) · [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### Observed results
- Interpreter -v: `xtal 1.1.0.0`. Rebuilt, no semantic patches. See provenance for the comparison with Google Code.
- Upstream recorded run: **27/27 files entered run_file, 142 passed, 3 failed, process status 0**. Files do not equal cases: some have no executable #Test. test_thread.test and .mee failed (Thread absent); test_eval.set_local_var reported XRE1021 around `eval("a = 1;")`. Its cause is unresolved, not established as a compiler-version problem. Full recorded output and per-file source inventory are attached. [test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) · [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- The file-level catch prints a diagnostic without necessarily increasing _fail; the named-case catch increments it. The ordinary CLI may also report errors with exit 0. For negative 16/17/28/33, finding the intended diagnostic is success, not getting a clean run. [test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) · [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- Our checker is independent. It starts a fresh process per probe and checks exact stdout, stderr/expected diagnostic and exit status. JSON records partial stdout for negative cases. The separate C++ fixture in chapter 11 is not added to the author’s 142.
- Different claims have different evidence. Windows/VC9, the Qt GUI, thread-enabled builds and 0.9.x execution were not tested; neither arbitrary host bindings nor these configurations are marked passed.

### File names are not versions
This book targets 1.1.0.0. The pinned 0.9.9.0 snapshot has different multiple-return tests; 0.9.4.4 is an archive label. Never infer constants, syntax or hardware behavior from a ZIP name. Neither old version was rebuilt. Report branch, commit, actual build and exact tested input so an old example cannot silently become current semantics. [pinned 0.9.9.0 source](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8) · [0.9.4.4 snapshot](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)

**Definition of done:** the r483 language mechanisms, library registrations, native boundary, VM, debugger and reproduction evidence have navigable documentation. Unrun and failing areas are visible. This is not a formal proof over all inputs/backends; one counterexample or wrong version refutes a claim of perfect understanding.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

The focused advanced suite adds seven independent probes, A01–A07, all matching recorded output. Run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` (chapter 22).

[Contents](README.md)
