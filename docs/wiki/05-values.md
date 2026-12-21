# Worked example: multiple returns are not an Array

**English** · [日本語](ja/05-values.md) · [繁體中文](zh-TW/05-values.md)

A function can return more than one value. In the example below it returns four, but the caller has only two destinations, `a` and `b`. Xtal puts `5` in `a` and gathers the rest into a `Values` object for `b`. If it has too few results, it may expand a trailing `Values` or fill missing slots with `undefined`, not `null`. In r483 the VM handles these cases in `VMachine::adjust_values3`. [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) · [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

These are the lines of Probe 01. Rather than guessing from printed parentheses, the probe uses `is Values` to check the type and reads `size` and two indices. `Values` inherits `Iterator`, so it can be used while iterating, and has its own size, indexing, equality and string conversion. Those operations do not make it a resizable `Array`. [src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|Source and destinations|r483 action|Evidence|
|---|---|---|
|Counts agree|No adjustment. Parallel assignment swaps values without a temporary variable.|Probe 02; upstream swap.|
|More sources than nonzero slots|Keep the leading scalars, collect the rest into the last slot. A Values already at the end can be reused as the tail.|Probe 01, Probe 27; VM from L435.|
|Too few; last is not Values|Fill missing destinations with undefined, not null or false.|Probe 02.|
|Too few; last is Values|Consume heads from that tail to fill slots, preserve a remaining Values when appropriate, then pad undefined when exhausted.|Probe 27; VM from L455.|
|Zero destinations|The adjustment routine returns; this does not prevent evaluating the function.|VM from L419, source.|
|Zero sources, nonzero slots|Fill requested slots with undefined. Do not infer every syntax lacking a return necessarily takes this branch.|VM from L424, source.|

Probe 27 returns `3,(5,7,11)` to `a,b,c`. The variables receive `3`, `5`, and a `Values` holding `7` and `11`. Xtal looks at the *last* source and adjusts its tail; it does not flatten all nested containers. Compare three similar-looking forms: `[a,b]` makes a collection, `(a,b)` represents multiple values, and `f(...args)` forwards arguments.

### Historical difference and limits
The 0.9.9.0 test returns five values to two variables and compares the tail with an Array literal. The r483 test uses a parenthesized multiple-value expression instead, and Probe 01 checks for `Values` explicitly. Equality alone does not identify the old type. The older VM's `adjust_result` creates a `MultiValue`, whose C++ class inherits from `Array`. That makes it a subclass, not a plain Array. This describes the old source; we did not run 0.9.9.0 here. [0.9.9.0 adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) · [old class declaration](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305) · [0.9.9.0 test](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal)

If you are implementing this behavior, keep track of both sides: how many values the function returned and how many slots the caller asked for. Put your comparisons at the point where those counts meet. Familiar returns from Python, Lua or JavaScript are useful analogies, but their tuples, return values and arrays do not define Xtal's rules.


[Contents](README.md)
