# Xtal language and runtime Wiki

**English** · [日本語](ja/README.md) · [繁體中文](zh-TW/README.md)

This is a reference to Tatsunori Ishibashi’s original Xtal, an embeddable, dynamically typed scripting language implemented in C++. English is the primary edition; Japanese and Traditional Chinese cover the same material. This is not a manual for any game, fork or specific host application.

## Which version?

The latest original trunk snapshot we could substantiate is **Google Code SVN r483** (2013-11-14 UTC). The rebuilt CLI reports **xtal 1.1.0.0**. This does not say that a game used this version, or rule out private or unarchived later work. The mirror commit is `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`. Of its 200 tracked files, 192 match the archived trunk byte-for-byte at the same path. The provenance record explains the other paths.

## Choose a starting point
- **Learning the language:** read chapters 01–08 in order; try the short examples in 20. Start with a function returning three values to two variables: the second variable can hold a Values tail, not just the second element (05).
- **Embedding or implementing:** trace result adjustment (05), dispatch (06 and 22), suspension (08), loading (09), native calls (11) and bytecode (12 and 17). Reproduce a case with 14 before changing an implementation.
- **Checking a claim or starting with an empty context:** consult the coverage matrix (15), contract or type (21/22), and a counterexample (19); follow its pinned sources and repeat the probe. Search 16 for exact registration spellings. A registration or a successful parse does not prove equivalent behavior.

## What actually ran

A stock-source Linux x86-64 build using GCC 14.2.0 passed **37/37** main probes (including four expected diagnostics) and **7/7** precision probes. A separately compiled C++ embedding example printed **42** and **9**. The classic author harness read 27 files: the retained first run reported **142 pass / 3 fail** and process exit 0. A second series of ten reported 143/2 six times and 142/3 four times. Two Thread cases failed consistently in this configuration; eval.set_local_var was intermittent, cause unknown. Do not read exit 0 as proof of success.

The status of each behavior matters: a recorded input/output is **observed in this build**; a pinned registration or code path is **source-supported**; behavior without either is **not established**. The Qt GUI, Windows toolchain, enabled threads, older releases and arbitrary hosts were not validated here. An API row is a path into the source, not a proof of every argument and edge case.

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
