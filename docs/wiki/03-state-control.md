# Types, name resolution and control flow

**English** · [日本語](ja/03-state-control.md) · [繁體中文](zh-TW/03-state-control.md)

### A name is not the value itself
Think of names as labels you can attach to values. `x: 7` defines a label in the current *scope*, the part of the program where that name is available. `x = 9` updates a name that already exists. The value has a type; the definition does not fix a type for the name. A name whose value is `null` still exists. In Probe 03, inner `x: x` takes the outer value `7`, adds two and prints `9` without changing the outer name. A closure, a function that retains access to its surrounding variables, later increments that outer `x` and both places see `8`. The author also tests recursive `x: fun x`, so do not read the numeric initializer as simple text substitution. [test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` means there is no object, `undefined` can mean a result or optional member is missing, and `false` is the Boolean value. All three count as false in a condition, but `===` lets you distinguish their identities. Zero and an empty string count as true (Probe 04). `Int` is registered as a subclass of `Float`, so `4 is Float` and `4 is Int` are both true in Probe 06. This says nothing about changing integer storage to a floating-point representation. Two newly made arrays can also compare equal by content without being the same object. [src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) · [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

A name that cannot be resolved is different from a call that returns `undefined`. For example, `Thread();` reports `XRE1021` in the default build. Check whether the name is local to that scope, belongs to this file's `filelocal`, comes from inherited built-ins, or must be reached with `lib::name`. `callee` refers to the callable that is running; `this` is a receiver or retained context.

### Branches and multiway selection
Use `if(cond){…}else{…}` to choose a statement block, or `cond ? a:b` when you want the expression itself to yield a value. In `switch`, `case(2,4){…}` has its own body and can match either value. This is not a C label that falls into the next case. The manual specifies `===` matching. Probe 18 selects `hit` for 2 and `miss` for 3, not every possible case type. A `break` in a switch is not needed to end a case and may instead exit an enclosing loop. [doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) · [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### Normal and early loop exits
|Form|Behavior|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|Counted or conditional iteration; false condition or break stops it.|
|`items{…}` / `items.each{ \|x\| … }`|The iteration protocol supplies `it` unless explicitly named. A postfix block need not be an anonymous function argument.|
|Loop `else`|Runs only when the condition was never true, not whenever there was no break.|
|`nobreak`|Runs without break, including zero iterations. Use either loop else or nobreak, not both.|
|`outer: for(…){…}`|`break outer` / `continue outer` target the named enclosing loop.|
Probe 12 makes the distinction visible. The empty loop with `else` prints `empty`; the empty loop with `nobreak` prints `normal`. A third loop enters and breaks immediately, so it does not print `bad`. The manual describes `first_step` as true only on the first iteration. If you depend on it for punctuation or formatting, check that exact loop separately. [doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) · [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) · [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**A common surprise:** `if(index)` does not filter out `0`. Also, `if(map[k])` cannot distinguish a missing key from a stored `false`. If the missing-key default is `undefined`, compare against that value instead. Check the default first, because a Map lets you change it.


[Contents](README.md)
