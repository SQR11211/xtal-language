# Version, evidence, and a first program

**English** · [日本語](ja/01-orientation.md) · [繁體中文](zh-TW/01-orientation.md)

This is Tatsunori Ishibashi’s Xtal, a dynamic scripting language implemented in C++ and designed for embedding. It is not Crystal. No Japanese is required; neither a game’s host API nor any port defines the language. To write scripts, read the first chapters through classes and iteration. To compare interpreters, start with the multiple-return experiment in chapter 5, then investigate fibers, the VM and verification.

### What does “latest” mean?
The last available Google Code trunk snapshot is r483 (2013-11-14). The curated mirror’s main commit is `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`. The four constants are 1,1,0,0 and the CLI newly built from that commit prints `xtal 1.1.0.0`. SVN identifies the source; the constants and executable independently check the version. The Git import date is not an upstream release date. Older 0.9.x behavior is labeled explicitly. [README.md:1–16](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/README.md#L1-L16) · [src/xtal/xtal_utility.h:15–21](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_utility.h#L15-L21) · [Google Code project](https://code.google.com/archive/p/xtal-language/)

### Reading the evidence
- **Run:** the indicated original test or numbered probe actually executed on this build with this input. It does not prove all versions.
- **Source:** a pinned branch of code, registration or test expectation. Existence of a method is not proof that its example passes on every platform.
- **Author documentation:** the original Doxygen material. It can predate the implementation. Conflicts are described rather than relabeled as runtime evidence.
- **Unverified:** the configuration or proof is missing. Covering a language does not prove all programs correct; counterexamples are part of the book.

### Shortest edit-run cycle
Put `println("Hello, Xtal");` in `hello.xtal`. From the snapshot root, run `bin/xtal.exe hello.xtal`. Linux also uses this filename; Wine is unnecessary. `println` is a builtin function, while `"text".p` sends a method and returns its receiver. When testing, save stdout, stderr and exit status: “did not crash” is not success. Build from source as in chapter 14; no historical binary is shipped.

```xtal
notes: [2, 5, 8];
total: 0;
notes{ |n| total += n; }
println(total); // 15: see the definition, block and call in one example
```

Here the colon defines a local, the Array stores the elements, the block consumes them, and only then is the total printed. No game tick, timing unit or renderer is needed. A .xtal file is text; Code objects, serialization, the GUI debugger and host methods are separate layers. [doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) · [gcc/xtal.cpp:41–106](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L41-L106)


[Contents](README.md)
