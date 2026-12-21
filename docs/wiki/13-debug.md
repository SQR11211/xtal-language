# Debugging, interactive tools and common misdiagnoses

**English** · [日本語](ja/13-debug.md) · [繁體中文](zh-TW/13-debug.md)

### Choose the tool that matches the failure
|Entry|Purpose|Evidence here|
|---|---|---|
|`xtal.exe` from `gcc/xtal.cpp`|Runs a script from a file, reports its version with `-v`, and accepts encoding options.|**Run.** We built and ran it from unmodified source.|
|`gcc/ix.cpp`; `ixmake` target|An interactive tool reads an input unit at a numbered prompt and sends it through `eval_compile` and VM evaluation.|**Source.** Interactive evaluation is not a replacement for running the same probe file repeatedly.|
|Qt project under `debugger/`|Shows projects, source, breakpoints, the call stack and expressions. A separate host sends debug information.|**Source.** The Qt4 GUI, debug listener and cross-platform operation are Unverified.|
Source: [gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) · [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) · [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) · [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

Open `debugger/readme.txt` as Japanese CP932 / Shift-JIS if the text looks garbled. In the readme’s example the host creates a `Debugger`, attaches it and calls `update` regularly. Running a file through the usual CLI alone will not provide step-by-step debugging. The archive notes a missing resource, and it does not establish that the GUI works with modern Qt. Script hooks let code respond to events such as a breakpoint, call, return, throw or assertion. The `HookInfo` fields `fun`, `lineno`, `file_name`, and `exception` describe such an event; they are separate from GUI features. [src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### Locate the failing layer with one experiment
|Symptom|First check|Example|
|---|---|---|
|No output, “successful” process|Check stderr for CompileError, script path, and debug enablement.|Probe 16 exits zero despite syntax failure; assert alone is insufficient.|
|Looks like an array|Test is Values, size, indices and different destination counts.|Probe 01, Probe 27.|
|Fiber “lives” one extra step|Log each resume and is_alive before assuming an extra frame.|Probe 09.|
|A C++ type is missing in script|Inspect Xregister, flags, alias and scope.|Method/Thread are missing names in this configuration; that says nothing about absence of native concepts.|
|Every process returns success|Compare stdout/stderr and occurrence count of each case.|A file-level harness failure need not increase its summary counter. See chapter 14.|
|A variable write is intermittent or fails in another scope|Record build flags, debug compilation and filelocal/local/closure context. Reduce eval.|set_local_var failed in the recorded run; this does not make all eval unusable.|

### Minimal issue report
A useful bug report is one another reader can run. Record the pinned commit, build flags, smallest input, what you expected and why, and actual standard output, standard error and exit code. Include whether the problem also happens in a plain CLI without the host. Failure to reproduce there does not clear the host. Link the original test or manual cited by the chapter rather than quoting an explanation as though it were a specification.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

[Contents](README.md)
