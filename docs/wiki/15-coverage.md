# Coverage matrix: observed behavior versus implementation evidence

**English** · [日本語](ja/15-coverage.md) · [繁體中文](zh-TW/15-coverage.md)

Use this table when you want to know what an example actually establishes. It distinguishes how Xtal reads syntax, what its methods do, how the runtime behaves, and which services the host supplies. A *probe* number points to a small executable example in this edition. The original test index points to the author’s scripts. A successful example for one member of a family is not proof about every member. [original test index](18-upstream.md)

|Area|Questions covered|Run or Source|Unverified|
|---|---|---|---|
|Lexing, precedence, literals|Names, comments, numbers, formats, whitespace conflicts, truth.|Probe 04, Probe 14, Probe 16, Probe 19, Probe 35; parser/ID table.|All encodings and Unicode boundaries.|
|Names, scope, functions|Colon definition, assignment, shadowing, closure, named/expanded args.|Probe 03, Probe 05, Probe 21, Probe 22, Probe 32, Probe 34, Probe 36; test_fun/test_var_scope.|All eval writes to locals; a failing case exists.|
|Multiple returns|Excess, missing and tail expansion; not Array.|Probe 01, Probe 02, Probe 27, Probe 32; VM adjust_values3.|0.9.x and r483 use identical types.|
|Classes and dispatch|Accessors, send versus fetch, visibility, inheritance, secondary keys.|Probe 07, Probe 17, Probe 25, Probe 26, Probe 37; test_class/test_reload.|All multiple-base conflicts and reload paths.|
|Control and iteration|Branches, labeled loops, else/nobreak and block protocol.|Probe 08, Probe 11, Probe 12, Probe 18; test_for/test_iter/test_nested_loops.|All mutations while iterating.|
|Containers and identity|Array/Map/Set/Values, equality, missing keys and boundaries.|Probe 01, Probe 06, Probe 13, Probe 15, Probe 33; test_array/test_map.|All clones are deep or every order stable.|
|Fiber/exceptions|Bidirectional yield, alive boundary, catch/finally, diagnostics.|Probe 09, Probe 10, Probe 16, Probe 17, Probe 28, Probe 33; test_fiber/test_except.|Host framerate or thread scheduling equals Fiber.|
|Namespaces/loading|Direct registration, search paths, load and cache.|Probe 20, Probe 29 plus wikimodule.xtal and AutoLoader source.|Every hook, cross-process cache or suffix order.|
|String, Text, XPEG, math|Formats, concatenation, pattern construction/matching and registrations.|Probe 14, Probe 23; test_string/test_xpeg; math index.|All capture combinations and numeric edge cases.|
|I/O and serialization|Memory streams, byte order, one shared/cyclic graph.|Probe 24, Probe 30, Probe 31; test_serialize.|All host FileStreams or bytecode compatibility across versions.|
|C++ host and ABI|One native class called across the boundary; teardown and error handling.|Compiled wiki_meter.cpp + interop.xtal; usedoc.|Arbitrary objects auto-register or identical ABI everywhere.|
|VM, GC and bytecode|Module map, instruction definitions, scopes, return/yield, object management.|Instruction/source index; selected observable probes.|Differential verification of every opcode or arbitrary GC stress.|
|Configurations and tools|Default CLI, conditional Thread, debugger and ix roles.|CLI/upstream runner, Probe 28; Qt/ix source.|Thread-enabled, Qt4 GUI, VC9 or Android runs.|
|Older snapshots/app-defined names|Old MultiValue versus r483 Values established from pinned code.|Version-pinned source, not filename inference.|Any commercial host exactly equals author r483.|

**What would close these gaps?** Reduce a failing `eval.set_local_var` invocation to its necessary context, run separately on untested platforms and with threads enabled, and write tests for the library methods your own program needs. These are remaining questions, not unrecorded passes. You can still rely on the checks whose inputs and results are documented.


**Repeatability note.** The original 142/3 is one recorded run, not a fixed result. Ten further runs of the same executable each loaded all 27 files and exited 0: six reported 143/2, four 142/3. The two missing-Thread cases failed consistently in that sample; eval.set_local_var was intermittent. The cause of this variability is unknown. [Runs and output hashes](evidence/repeat-upstream.tsv).

The focused advanced suite adds seven independent probes, A01–A07, all matching recorded output. Run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` (chapter 22).

Chapter 16 gives you 788 source entries organized into 78 groups. Use them to locate a declaration or alias, not as 788 complete API contracts. If you need an example of what a contract looks like, chapter 22 describes selected methods with arguments, effects on the receiver, and boundary conditions. It is not proof for all registered methods.

For hands-on examples, see the [language laboratory](27-language-laboratory.md), [object laboratory](28-object-laboratory.md), [native value boundary](29-native-value-boundary.md) and [binding/bytecode laboratory](30-native-bindings-and-code.md). The [Doxygen teaching coverage guide](31-teaching-coverage.md) separates taught and verified examples from source-only or unverified material.

[Contents](README.md)
