# Array, Map, Set, Range and Iterator

**English** · [日本語](ja/07-collections.md) · [繁體中文](zh-TW/07-collections.md)

### Pick the data shape, not its printed appearance
|Type|Use|False inference|
|---|---|---|
|Array|Indexed access, modification, insertion/removal; append, slice, splice, push/pop, clone and join.|Out-of-range access gives RuntimeError XRE1020 here, not undefined or a type named IndexError (33).|
|Map|Keyed lookup; pairs/keys/values have different iteration units; clone copies the mapping.|Missing defaults to undefined but default_value can change. Probe 13 changes a cloned mapping, not proof of deep cloning children.|
|Set|Inherits Map with its own each and to_s. Use for membership, not ordered sequence.|Do not assume iteration/hash order or behavior when modifying during iteration.|
|Values|Language multiple-value tail; size and indexing.|Iterable does not mean a mutable Array.|
|Range|Endpoints and openness; separate integer, float and character bindings.|Having endpoints does not imply an identical discrete each for every range type.|
[src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

`a..b` is closed, `a..<b` closed/open, `a<..b` open/closed and `a<..<b` open. In probe 11, 1..3 enumerates 1,2,3; excluding the right yields 1,2, excluding both gives 2. Global `range(first,last,step:1)` constructs a Fiber using `i<last`; it is not the Range literal or Python’s negative-step range. Do not execute first<last with zero/negative step expecting automatic termination. [src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### Reading a pipeline
`[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` produces 6:12 (08). select filters, map/collect transforms, and join consumes into text. Many combinators construct Fibers; conceptual intermediate arrays need not be allocated. `iter[]` materializes an array; `iter[:]` builds a map from key/value pairs. with_index can yield more than one value per step; verify argument order in tests rather than assuming Python enumerate. [test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) · [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### Minimal custom-iterator contract
For `items{ |v| … }` the documented expansion calls block_first for a continuation state and value; if the state is true, run the body and call block_next on the state. The optional block_break handles exit. Arrays also accept the block directly. A cursor can be shared and consumed. To iterate again, request each afresh, recreate a Fiber or materialize; storing an iterable in a variable is not caching. Check break, return, exceptions and empty input separately; upstream try_iter and nested-loop tests exercise some paths. [doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) · [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

Int::times returns a Fiber. Consuming 4.times yields 0,1,2,3 and sum 6, not “call a callback four times and return 4.” To compare behavior with a time-dependent host, first establish the sequence, then who consumes it and when. [src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
