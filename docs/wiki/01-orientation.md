# Version, evidence, and a first program

**English** · [日本語](ja/01-orientation.md) · [繁體中文](zh-TW/01-orientation.md)

**Never written a program?** Start with [Lesson 1 of the beginner course](23-start-course.md). It shows you how to get set up, save a plain-text file, run it and read its output. You do not need this reference chapter first.

Xtal is a scripting language by Tatsunori Ishibashi, not Crystal. Its C++ interpreter can run inside a host application, but you do not need a host or any Japanese to follow the examples here. If your interpreter is ready, try the short example below, then read through classes and iteration. If you are comparing interpreters rather than learning the syntax, start with the multiple-return experiment in chapter 5, then move on to Fibers, the virtual machine (VM) that runs compiled instructions, and verification. A game's host API or port is not a definition of Xtal.

### What does “latest” mean?
The latest available Google Code trunk snapshot is r483 (2013-11-14). We pin its mirrored source to `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`. The SVN revision tells you which files you have. The four version constants 1, 1, 0, 0 and the rebuilt CLI’s output, `xtal 1.1.0.0`, independently identify the version. The date the source landed in Git is not the day the author released it. We label behavior from older 0.9.x versions wherever we mention it. [README.md:1–16](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/README.md#L1-L16) · [src/xtal/xtal_utility.h:15–21](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_utility.h#L15-L21) · [Google Code project](https://code.google.com/archive/p/xtal-language/)

### Reading the evidence
- **Run:** someone executed the named author test or numbered probe with this build and recorded the result. It is a check of that input, not a promise about other versions.
- **Source:** the pinned code shows an implementation path, a registered name, or what a test expects. Reading a method's registration cannot tell you whether an example ran on every platform.
- **Author documentation:** Doxygen is the format of the original manuals. They may describe an earlier version, so where they disagree with the runtime we report the difference.
- **Unverified:** the necessary configuration was unavailable or the claim was not demonstrated. Try the counterexamples, too: one contrary result can overturn a rule that looked right.

### Shortest edit-run cycle
If you have not set up the interpreter, follow [Lesson 1](23-start-course.md) first. For the full build and test reproduction, use [chapter 14](14-verification.md). Save `println("Hello, Xtal");` as `hello.xtal` in the checkout. From that directory, run `bin/xtal.exe hello.xtal`; the expected output is `Hello, Xtal` on its own line. The Linux build also calls the file `xtal.exe`; it does not require Wine. `println` is a built-in function. The shorter form `"text".p` sends a method to the string and gives back the string itself. When troubleshooting, record standard output, standard error and the exit code separately. A script can fail without a crash, and this guide does not ship a historical executable.

```xtal
notes: [2, 5, 8];
total: 0;
notes{ |n| total += n; }
println(total); // 15: see the definition, block and call in one example
```

Here `notes:` and `total:` introduce names. The square brackets hold three numbers in an Array. The braces are a block: it receives each number as `n` and adds it to `total`. After the loop, `println(total)` prints `15`. Put these four lines in a text file ending in `.xtal` and run it just as you ran `hello.xtal`. There is no game clock or renderer involved. A text script, a compiled `Code` object, its serialized form, the GUI debugger, and host-provided methods are different things. [doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) · [gcc/xtal.cpp:41–106](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L41-L106)


[Contents](README.md)
