# Reproduction, results, version differences and limits

**English** · [日本語](ja/14-verification.md) · [繁體中文](zh-TW/14-verification.md)

### Rebuild and rerun
Run the commands below in a terminal on Linux. You need Git, GNU make, g++, ar, ranlib, strip and pthread; Python 3 runs the checkers. We used Linux x86-64 and g++ 14.2.0 (Debian 14.2.0-19). Begin in a new checkout so old object files and precompiled headers do not carry over. Do not run a historical binary of unknown origin.
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach 7507f5c57a9eda6b51cacb955bf9a57ff9600b4f
git rev-parse HEAD
git diff --exit-code e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3 HEAD -- src gcc test vc9
W="$PWD/docs/wiki"
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
Why are there two commits? `7507f5c…` is a pinned checkout that includes both the Wiki's checkers and the source. `e26c24b…` is the original-source mirror revision cited throughout the book; the `git diff` command should print nothing because the listed source, build and test directories match. `W` now points to the shared `docs/wiki` directory. The author’s runner starts inside `gcc/` because it reads `../test`, and the commands save its output to `upstream.log`. The build writes objects under `gcc/` as well as `lib/libxtal.a`, executables under `bin/`, and a precompiled header. Warnings in our run included old Japanese text encoding; we did not edit the original source or suppress warnings to change the result. [gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) · [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### Observed results
- The newly built interpreter prints `xtal 1.1.0.0` under `-v`. We did not patch its semantics; the provenance record compares this snapshot with Google Code.
- In the retained original run, the author’s runner entered `run_file` for **27 of 27 files** and reported **142 passed, 3 failed**, with exit code 0. File counts are not case counts: some files have no runnable `#Test`. `test_thread.test` and `.mee` failed because `Thread` was unavailable. `test_eval.set_local_var` reported `XRE1021` near `eval("a = 1;")`. The cause is unknown; the observation does not establish a compiler-version defect. The full transcript and file index are available alongside this chapter. [test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) · [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- The author’s runner catches failures at two levels. Its file-level handler can print an error without incrementing `_fail`; the named-case handler increments it. The CLI can also print errors but exit with code 0. Probes 16, 17, 28 and 33 intentionally provoke errors. They pass if the expected error appears, not if the run is silent. [test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) · [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- The Wiki checker starts a fresh process for each probe and checks standard output, the expected standard error or diagnostic, and the exit code. The JSON expectations include any partial output from intentional failures. The native C++ example in chapter 11 is a separate check, not included in the author’s 142 passes.
- Different claims have different evidence. Windows/VC9, the Qt GUI, thread-enabled builds and 0.9.x execution were not tested; neither arbitrary host bindings nor these configurations are marked passed.

### File names are not versions
The examples in this book use 1.1.0.0. The pinned 0.9.9.0 snapshot contains a different multiple-return test, and 0.9.4.4 is an archive label. Neither older release was rebuilt here. A ZIP name cannot establish constants, syntax or hardware behavior. When comparing results, write down the branch, commit, actual build and precise input so readers know which version the example represents. [pinned 0.9.9.0 source](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8) · [0.9.4.4 snapshot](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)

**What this confirms:** the book gives you source and reproduction paths for the language, library registrations, the C++ boundary, the VM, and debugger. It keeps untested and failing cases visible. It cannot prove behavior for every input or host setup. One contrary result on the pinned build is enough to revisit a claim; a result from a different version must be labeled as such.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

The focused advanced suite adds seven independent probes, A01–A07, all matching recorded output. Run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` (chapter 22).

[Contents](README.md)
