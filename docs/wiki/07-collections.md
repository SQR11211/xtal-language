# Array, Map, Set, Range and Iterator

**English** · [日本語](ja/07-collections.md) · [繁體中文](zh-TW/07-collections.md)

### Choose by what you need to look up
|Type|Use|False inference|
|---|---|---|
|Array|An Array holds items in order, so you can read or change them by index. Methods cover appending, inserting, removing, slicing, splicing, pushing, popping, cloning and joining.|An out-of-range index reports `RuntimeError XRE1020` in Probe 33, not `undefined` or an `IndexError` type.|
|Map|A Map looks up values by key. You can iterate over pairs, keys or values, and `clone` copies the mapping.|Missing keys normally return `undefined`, but `default_value` can change that. Probe 13 changes a cloned map; it does not show that every nested object is copied.|
|Set|Inherits Map with its own each and to_s. Use for membership, not ordered sequence.|Do not assume iteration/hash order or behavior when modifying during iteration.|
|Values|Language multiple-value tail; size and indexing.|Iterable does not mean a mutable Array.|
|Range|Endpoints and openness; separate integer, float and character bindings.|Having endpoints does not imply an identical discrete each for every range type.|
Source: [src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) · [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

A range describes a span. The punctuation tells you which endpoints belong: `a..b` includes both, `a..<b` excludes the right end, `a<..b` excludes the left end, and `a<..<b` excludes both. Probe 11 gets `1,2,3` from `1..3`, `1,2` without the right end, and `2` with neither end. The globally available `range(first,last,step:1)` is different: it creates a Fiber that advances while `i<last`. It is neither the range literal nor Python's range with a negative step. If `first<last`, a step of zero or a negative step is not a way to make it terminate automatically. [src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### Reading a pipeline
A pipeline asks for one small transformation after another. `[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` filters out odd numbers, multiplies the survivors by three, and joins the results as `6:12` (Probe 08). `map` is also called `collect`. Many of these methods return a Fiber that computes values when asked, so the intermediate steps need not create arrays. Use `iter[]` to collect an Array or `iter[:]` to collect key/value pairs into a Map. `with_index` can yield more than one value per step; check the order rather than assuming Python's `enumerate` convention. [test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) · [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### Minimal custom-iterator contract
An iterator is a cursor for getting values one at a time. For `items{ |v| … }`, the documented expansion calls `block_first` to get two results in order: the continuation state first, then the item. If that state is true, Xtal executes the body and calls `block_next` on the state, again expecting the new continuation state first and the next item second. A `block_break` method can handle early exit. Arrays also accept blocks directly. Iterating can consume a shared cursor, so saving it in a variable is not the same as saving its results. To start over, ask for `each` again, create a new Fiber, or collect the values first. Test `break`, `return`, exceptions and empty input independently; the original `try_iter` and nested-loop tests cover some of those paths. [doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) · [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

`Int::times` gives you a Fiber that supplies a sequence. Reading `4.times` gives `0,1,2,3`, whose sum is `6`; it does not simply call a callback four times and return `4`. If a host is sensitive to timing, first confirm which values are produced, then check where and when the host consumes them. [src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
