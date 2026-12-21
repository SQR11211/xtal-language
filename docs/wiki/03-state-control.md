# Types, name resolution and control flow

**English** · [日本語](ja/03-state-control.md) · [繁體中文](zh-TW/03-state-control.md)

### A name is not the value itself
`x: 7` defines a name in this scope; `x = 9` updates an existing binding. Types belong to values, not declarations. A definition initialized with null is not a missing name. In probe 03 inner `x: x` initializes a new local from outer 7, prints 9 after adding two, and leaves outer 7 alone. A closure subsequently increments the captured outer x, giving 8 both inside and outside. The author also tests recursive `x: fun x`: do not generalize the numeric initializer into a textual substitution rule. [test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` denotes absence of an object, `undefined` a missing result or absent optional member, `false` the Boolean. All are false in a condition; compare identity with `===`. Zero and the empty string are true (04). Int is registered as inheriting Float, so both `4 is Float` and `4 is Int` are true in 06, not proof that integer storage became floating point. Two fresh equal-content arrays compare equal but are not identical. [src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) · [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

Failure to resolve a name is not a successful return of undefined: `Thread();` in the default build produces XRE1021. Distinguish lexical locals, this file’s `filelocal`, its inherited builtins, and explicit `lib::name`. `callee` denotes the current callable; `this` is a receiver or captured context.

### Branches and multiway selection
Use `if(cond){…}else{…}` for a statement, `cond ? a:b` for an expression. Each `case(2,4){…}` in switch has its own body and may list several values; it is not a C fall-through label. The manual specifies `===` comparison. Probe 18 selects hit for 2 and miss for 3; this is not an exhaustive test of case types. A break in switch is not C’s exit-case operation and may exit an enclosing loop. [doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) · [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### Normal and early loop exits
|Form|Behavior|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|Counted or conditional iteration; false condition or break stops it.|
|`items{…}` / `items.each{ \|x\| … }`|The iteration protocol supplies `it` unless explicitly named. A postfix block need not be an anonymous function argument.|
|Loop `else`|Runs only when the condition was never true, not whenever there was no break.|
|`nobreak`|Runs without break, including zero iterations. Use either loop else or nobreak, not both.|
|`outer: for(…){…}`|`break outer` / `continue outer` target the named enclosing loop.|
In probe 12 two empty loops print empty and normal respectively; one that immediately breaks does not print bad. The manual describes `first_step` as true on the first iteration only; use a focused test before relying on it for formatting. [doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) · [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) · [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**Diagnostic:** `if(index)` does not filter out 0. `if(map[k])` does not distinguish absence from stored false. Compare with undefined if the map’s missing-key default is in fact undefined; it can be changed.


[Contents](README.md)
