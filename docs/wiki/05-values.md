# Worked example: multiple returns are not an Array

**English** · [日本語](ja/05-values.md) · [繁體中文](zh-TW/05-values.md)

**Rule:** distinguish the number of values produced from the caller’s requested destinations. In r483 `VMachine::adjust_values3` reconciles them, expanding or packing a trailing Values when needed. Excess values need not disappear; missing values are not null. [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) · [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

This is probe 01 laid out line by line. We did not infer the type from printed parentheses: the test asks `is Values` and checks indices and size. Values inherits Iterator with size, indexing, equality and string conversion, not the mutable resize contract of Array. [src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|Source and destinations|r483 action|Evidence|
|---|---|---|
|Counts agree|No adjustment. Parallel assignment swaps values without a temporary variable.|02; upstream swap.|
|More sources than nonzero slots|Keep the leading scalars, collect the rest into the last slot. A Values already at the end can be reused as the tail.|01, 27; VM from L435.|
|Too few; last is not Values|Fill missing destinations with undefined, not null or false.|02.|
|Too few; last is Values|Consume heads from that tail to fill slots, preserve a remaining Values when appropriate, then pad undefined when exhausted.|27; VM from L455.|
|Zero destinations|The adjustment routine returns; this does not prevent evaluating the function.|VM from L419, source.|
|Zero sources, nonzero slots|Fill requested slots with undefined. Do not infer every syntax lacking a return necessarily takes this branch.|VM from L424, source.|

Probe 27 returns `3,(5,7,11)` into a,b,c. They receive 3, 5 and a Values containing 7 and 11. It is the **last** source’s tail that expands; generic deep flattening of nested containers is wrong. `[a,b]` constructs a collection, `(a,b)` denotes multiple values and `f(...args)` forwards arguments.

### Historical difference and limits
The 0.9.9.0 test compares the tail of five returns into two slots with an Array literal. r483’s test compares it with a parenthesized multiple value; the new runtime probe directly identifies Values. Equality alone cannot identify the old type. In the old VM, adjust_result constructs **MultiValue**, and its C++ declaration derives from Array; it is not a plain Array. This old-version conclusion is source-backed, not an execution of 0.9.9.0. [0.9.9.0 adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) · [old class declaration](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305) · [0.9.9.0 test](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal)

For a reimplementation, carry both the produced sequence and the caller’s expected arity; test the cases at their reconciliation boundary. Python tuples, Lua returns and JavaScript arrays may suggest analogies, but none defines Xtal’s rule.


[Contents](README.md)
