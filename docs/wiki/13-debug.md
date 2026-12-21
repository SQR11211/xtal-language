# Debugging, interactive tools and common misdiagnoses

**English** · [日本語](ja/13-debug.md) · [繁體中文](zh-TW/13-debug.md)

### Three names, three tools
|Entry|Purpose|Evidence here|
|---|---|---|
|xtal.exe from gcc/xtal.cpp|Batch scripts, -v and encoding selection.|Built from unmodified source and executed.|
|gcc/ix.cpp; ixmake target|Interactive: numbered prompt, reads a unit, eval_compile and VM eval.|Source entry inspected; not substituted for reproducible batch probes.|
|debugger/ Qt project|Projects, source views, breakpoints, call stack and expression panel; a separate host sends debug data.|Source/manual only. No Qt4 build, listener or cross-platform GUI run.|
[gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

debugger/readme.txt uses Japanese CP932/Shift-JIS. Decode before diagnosing corruption. Its example host constructs and attaches a Debugger and calls update regularly; running the normal CLI does not automatically provide stepping. The archive notes a missing resource; do not mark modern Qt supported without testing. Script-level debug hooks (breakpoint, call, return, throw, assert) and HookInfo fields (fun, lineno, file_name, exception) are distinct from GUI features. [src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### Locate the failing layer with one experiment
|Symptom|First check|Example|
|---|---|---|
|No output, “successful” process|Check stderr for CompileError, script path, and debug enablement.|Probe 16 exits zero despite syntax failure; assert alone is insufficient.|
|Looks like an array|Test is Values, size, indices and different destination counts.|01, 27.|
|Fiber “lives” one extra step|Log each resume and is_alive before assuming an extra frame.|09.|
|A C++ type is missing in script|Inspect Xregister, flags, alias and scope.|Method/Thread are missing names in this configuration; that says nothing about absence of native concepts.|
|Every process returns success|Compare stdout/stderr and occurrence count of each case.|A file-level harness failure need not increase its summary counter. See chapter 14.|
|A variable write is intermittent or fails in another scope|Record build flags, debug compilation and filelocal/local/closure context. Reduce eval.|set_local_var failed in the recorded run; this does not make all eval unusable.|

### Minimal issue report
Record pinned commit and flags, minimal input, expectation with original test/manual source, actual stdout/stderr/status, and reproducibility in a pure CLI. “Not reproduced” does not make the host correct. Chapter references lead to original evidence, not an AI’s explanation masquerading as a specification.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

[Contents](README.md)
