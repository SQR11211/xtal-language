# Coverage matrix: observed behavior versus implementation evidence

**English** · [日本語](ja/15-coverage.md) · [繁體中文](zh-TW/15-coverage.md)

A language is more than grammar. This matrix separates syntax, named APIs, runtime and host services. Probe numbers refer to this edition; the upstream test index links the originals. **Evidence for a family is not a behavioral test of every member.** [original test index](18-upstream.md)

|Area|Covered questions|Reproducible evidence|Not established|
|---|---|---|---|
|Lexing, precedence, literals|Names, comments, numbers, formats, whitespace conflicts, truth.|04,14,16,19,35; parser/ID table.|All encodings and Unicode boundaries.|
|Names, scope, functions|Colon definition, assignment, shadowing, closure, named/expanded args.|03,05,21,22,32,34,36; test_fun/test_var_scope.|All eval writes to locals; a failing case exists.|
|Multiple returns|Excess, missing and tail expansion; not Array.|01,02,27,32; VM adjust_values3.|0.9.x and r483 use identical types.|
|Classes and dispatch|Accessors, send versus fetch, visibility, inheritance, secondary keys.|07,17,25,26,37; test_class/test_reload.|All multiple-base conflicts and reload paths.|
|Control and iteration|Branches, labeled loops, else/nobreak and block protocol.|08,11,12,18; test_for/test_iter/test_nested_loops.|All mutations while iterating.|
|Containers and identity|Array/Map/Set/Values, equality, missing keys and boundaries.|01,06,13,15,33; test_array/test_map.|All clones are deep or every order stable.|
|Fiber/exceptions|Bidirectional yield, alive boundary, catch/finally, diagnostics.|09,10,16,17,28,33; test_fiber/test_except.|Host framerate or thread scheduling equals Fiber.|
|Namespaces/loading|Direct registration, search paths, load and cache.|20,29 plus wikimodule.xtal and AutoLoader source.|Every hook, cross-process cache or suffix order.|
|String, Text, XPEG, math|Formats, concatenation, pattern construction/matching and registrations.|14,23; test_string/test_xpeg; math index.|All capture combinations and numeric edge cases.|
|I/O and serialization|Memory streams, byte order, one shared/cyclic graph.|24,30,31; test_serialize.|All host FileStreams or bytecode compatibility across versions.|
|C++ host and ABI|One native class called across the boundary; teardown and error handling.|Compiled wiki_meter.cpp + interop.xtal; usedoc.|Arbitrary objects auto-register or identical ABI everywhere.|
|VM, GC and bytecode|Module map, instruction definitions, scopes, return/yield, object management.|Instruction/source index; selected observable probes.|Differential verification of every opcode or arbitrary GC stress.|
|Configurations and tools|Default CLI, conditional Thread, debugger and ix roles.|CLI/upstream runner, 28; Qt/ix source.|Thread-enabled, Qt4 GUI, VC9 or Android runs.|
|Older snapshots/app-defined names|Old MultiValue versus r483 Values established from pinned code.|Version-pinned source, not filename inference.|Any commercial host exactly equals author r483.|

**Best remaining experiments:** isolate the intermittent eval.set_local_var case, test separate platforms/thread-enabled settings, and specify/test individual library contracts needed for a workload. These are explicit unknowns, not silently passing assumptions or reasons to delay using the rest of the reference.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

The focused advanced suite adds seven independent probes, A01–A07, all matching recorded output. Run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` (chapter 22).

Chapter 16 indexes 788 registration/definition lines in 78 groups, not 788 complete normative API contracts. Chapter 22 documents selected methods with signatures, side effects and boundary conditions. No per-method proof for all registrations is claimed.

[Contents](README.md)
