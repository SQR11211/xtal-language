# Xtal language and runtime Wiki

**English** · [日本語](ja/README.md) · [繁體中文](zh-TW/README.md)

This book teaches the original Xtal, a scripting language created by Tatsunori Ishibashi. You can start without knowing Xtal, C++, or how interpreters work. Xtal is implemented in C++ and is designed to run inside another application, called a *host*. A script uses values such as numbers, strings and arrays; their types do not have to be written on every variable declaration. English is the main edition; Japanese and Traditional Chinese teach the same material. This is not a guide to a game's scripts or a particular fork.

## Your first run and where to go next

- **New to programming?** Start with the [seven-lesson course](23-start-course.md). It explains how to save and run the first script, then takes you through decisions, repetition, functions, containers, objects, Fibers and a finished project. Each lesson has a checked exercise and answer. Lesson 1 includes the Linux setup from an empty folder. Use the [full build and test guide](14-verification.md) for reproducing the reference, not as a prerequisite.
- **When you want to embed Xtal or implement a runner**, begin by observing an example, then follow how values are adjusted (05), how a method is chosen (06 and 22), what can suspend (08), how files load (09), how calls cross into C++ (11), and how compiled instructions run (12 and 17). Reproduce the example with chapter 14 before changing an implementation.
- **To check a claim,** find its coverage in chapter 15, look up the type or contract in 21 or 22, and try a relevant counterexample from 19. A *probe* is a small runnable check with a stated result. Use its pinned sources to see why the result matters. Chapter 16 tells you how names are registered. Registration, or a script parsing without error, is not evidence that two implementations behave the same.

## Which version?

This guide uses **Google Code SVN r483** (2013-11-14 UTC), the latest original trunk snapshot we could verify. Its rebuilt command-line tool reports **xtal 1.1.0.0**. The source pin is `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`; 192 of the mirror’s 200 tracked files match the archived trunk byte for byte at the same paths. The provenance record explains the other paths. A source snapshot does not identify a game's Xtal version or rule out later work that was never archived.

## What actually ran

We built the unmodified source on Linux x86-64 with GCC 14.2.0. That build matched the expected results for **37/37** main probes, including four intentional errors, and **7/7** precision probes. The separate C++ embedding example printed **42** and **9**. The author's test runner read 27 files and initially reported **142 passed and 3 failed**, even though it returned exit code 0. Of ten further runs, six reported 143/2 and four 142/3. Two Thread cases always failed in that sample. The result of `eval.set_local_var` varied, and its cause is unknown. For this runner, read the report rather than relying on the exit code alone.

Use each kind of evidence for what it can establish. **Run** means we recorded an input and its output on this build. **Source** means a registration or execution path can be located in the pinned code. **Unverified** means neither establishes the claimed result. The Qt GUI, Windows toolchain, enabled threads, older releases and arbitrary hosts were not validated here. A row in an API index points to implementation code; it is not a guarantee for every argument or corner case.

## Chapters

- 01. [Version, evidence, and a first program](01-orientation.md)
- 02. [From characters to expressions: names, literals and operators](02-lexical.md)
- 03. [Types, name resolution and control flow](03-state-control.md)
- 04. [Functions, methods, lambdas and argument contracts](04-call.md)
- 05. [Worked example: multiple returns are not an Array](05-values.md)
- 06. [Classes, objects, properties and two-key dispatch](06-object.md)
- 07. [Array, Map, Set, Range and Iterator](07-collections.md)
- 08. [Fibers, exceptions and resumable control flow](08-fiber-exception.md)
- 09. [Modules, I/O, formatting and serialization](09-io-module.md)
- 10. [Standard-library guide: strings, math, XPEG, debugging and utilities](10-stdlib.md)
- 11. [Embedding in C++: from initialization to a callable native class](11-native.md)
- 12. [From parser to VM: following execution through the source](12-vm.md)
- 13. [Debugging, interactive tools and common misdiagnoses](13-debug.md)
- 14. [Reproduction, results, version differences and limits](14-verification.md)
- 15. [Coverage matrix: observed behavior versus implementation evidence](15-coverage.md)
- 16. [Binding index: native declarations, aliases and embedded Xtal](16-bindings.md)
- 17. [Instruction declaration index](17-opcodes.md)
- 18. [Upstream tests and Japanese documentation index](18-upstream.md)
- 19. [Probe by probe: inputs, predictions, counterexamples and output](19-probes.md)
- 20. [Nine practical recipes for reading troublesome code](20-cookbook.md)
- 21. [Builtin type guide: find the right family of methods](21-type-guide.md)
- 22. [Precision reference: precedence, dispatch and library contracts](22-precision.md)
- 23. [Learn Xtal from zero: run your first program](23-start-course.md)
- 24. [Lessons 2–3: names, decisions and repetition](24-course-values-and-loops.md)
- 25. [Lessons 4–5: give work a name, then model a little state](25-course-functions-and-objects.md)
- 26. [Lessons 6–7: pause, handle errors and finish a small project](26-course-fibers-and-project.md)
- 27. [Language laboratory: precise r483 syntax and behavior](27-language-laboratory.md)
- 28. [Object laboratory: fields, inheritance, dynamic names and mutation](28-object-laboratory.md)
- 29. [C++ track I: values, ownership and calls across the boundary](29-native-value-boundary.md)
- 30. [C++ track II: register a class, return to the host and read your own bytecode](30-native-bindings-and-code.md)
- 31. [Coverage guide: from the original documents to practice](31-teaching-coverage.md)

## Shared sources, evidence and reproduction

- [Google Code source archive](https://storage.googleapis.com/google-code-archive-source/v2/code.google.com/xtal-language/source-archive.zip)
- [Pinned source tree](https://github.com/SQR11211/xtal-language/tree/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3)
- [Provenance and archive hashes](evidence/provenance.json)
- [Build facts](evidence/build-facts.txt)
- [Original test transcript](evidence/upstream.log)
- [Ten repeated runs](evidence/repeat-upstream.tsv)
- [Main probe contracts](probes/expected.json)
- [Main probe results](evidence/probe-results.txt)
- [Precision probe contracts](advanced/expected.json)
- [Precision probe results](evidence/advanced-results.txt)
- [C++ embedding source](native/wiki_meter.cpp)
- [C++ embedding results](evidence/native-results.txt)
- [Run the probes](verify.py)
- [Check edition structure and links](verify_structure.py)
- [Upstream MIT notice](notices/upstream-MIT.txt)
- [Other upstream notices](notices/upstream-notices.txt)

- [Curriculum scripts and checker](verify_curriculum.py)
- [Native curriculum checker](verify_native_curriculum.py)
- [Doxygen teaching coverage](31-teaching-coverage.md)
