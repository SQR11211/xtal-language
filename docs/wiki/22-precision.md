# Precision reference: precedence, dispatch and library contracts

**English** · [日本語](ja/22-precision.md) · [繁體中文](zh-TW/22-precision.md)

These rules settle cases where a plausibly similar port still behaves differently. `A01–A07` are independently runnable programs, not expectations inferred from another implementation. The ordinary CLI is unmodified.

## 1. Precedence and associativity, highest first

The numbered levels below are the author manual’s table, not stable opcode or AST numbers. The implementation additionally separates member/namespace access and has lower groups for a conditional expression and expression-catch; not all forms appear in the old numbered table. For each family, a parenthesized group is safer than assuming another language’s grammar.

|Level|Associativity|Forms and interpretation|
|---|---|---|
|15|Left|Send `a.b`, index `a[b]`, call `a()`, ranges, array/map conversion `a[]`/`a[:]`.|
|14|Right|Prefix `+ - ~ !`.|
|13|Left|Multiply, divide, remainder: `* / %`.|
|12|Left|Addition/subtraction; r483 also places binary concatenation `~` at the ADD tier.|
|11|Left|Shifts `<< >> >>>`.|
|10|Left|`== != === !== < > <= >= is !is`; parser also puts `in !in` here. Do not assume Python-style mathematical chaining.|
|9 → 8 → 7|Left at each|Bitwise AND, XOR, OR respectively.|
|6 → 5|Left at each|Logical AND, then OR. These short-circuit and return operand values.|
|0 special case|Right|`once a`. Touching parentheses changes which expression is memoized.|

In A04 a counter changes every time the operand is called. `once(10)+f()` yields 11 then 12; `once (10)+f()` yields 13 twice. In the former only 10 is memoized; in the latter the sum is. Negative 16 is a separate case: whitespace contradicting normal precedence can reject a program with XCE1028.

[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](advanced/A04-once-spacing.xtal)

## 2. Operator dispatch: receiver, direction, result

The table describes semantic dispatch/fallback, not a claim that primitive optimized cases call a script method. The compiler emits comparison instructions with operand order and branch sense; the VM has fast paths.

|Operation|Mechanism|
|---|---|
|Unary `+a -a ~a`; conversion `a[] a[:]`|Receiver a: op_pos/op_neg/op_com; op_to_array/op_to_map.|
|`+ - ~ * / %`|Receiver a, argument b: op_add/sub/cat/mul/div/mod respectively.|
|Bitwise and shifts|Receiver a: op_and/op_or/op_xor/op_shl/op_shr/op_ushr.|
|`a==b` / `a!=b`|a.op_eq(b), or the negated comparison. Identity uses separate VM logic, not this overload.|
|`a<b` / `a>b`|a.op_lt(b) / **b.op_lt(a)**.|
|`a<=b` / `a>=b`|**!b.op_lt(a)** / !a.op_lt(b).|
|`a in b` / `a !in b`|**a.op_in(b)** (or negated). Do not send contains(a) to b.|
|Indexing and ranges|a[b] routes to op_at; writes use op_set_at. Range dispatch sends op_range(b,kind) to a; no Boolean negation. The exclamation prefixed in the old overload table conflicts with VM and A05.|
|Compound assignment|++/-- use increment/decrement routes; compound arithmetic, bitwise and shift assignments have op_*_assign routes. Do not rewrite property/index receiver evaluation casually: a getter can have observable effects.|

A07 registers a tagged class’s op_lt/op_in against the class as secondary key. The methods print the receiver and return true. For a>b it prints b,true; for a<=b it prints b,false; for a in b it prints a,true. Identical scalar results without that trace could hide reversed dispatch. A05 shows that (1..3) is an IntRange and checks the two half-open kind constants.

[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](advanced/A05-range-kind.xtal) · [A07-compare-receivers](advanced/A07-compare-receivers.xtal)

## 3. Visibility, static references, virtual sends and secondary keys

Markers +/public, #/protected and -/private apply to members. In the manual public is accessible externally, protected via own/derived class methods, private via the declaring class. Instance slots prefixed _ have the separate defining-class lexical restriction. Exposing +_x synthesizes getter x and setter set_x; it does not let subclasses use the raw _x. For asymmetric protection, implement separate accessors.

|Question|Correct form and counterexample|
|---|---|
|Call my class’s lexical method or override at runtime?|Inside A, `value()` resolves lexically, `this.value()` sends to the actual instance. A01 makes A return 11, B override with 22; B().fixed gives 11, B().virtual_value gives 22.|
|Fetch or call? What if absent?|`C::name` fetches, `o.name` sends. Optional `C::?name` / `o.?name()` yield undefined for a missing member. A03 verifies both and then catches a genuine throw from an **existing** optional method rather than swallowing it.|
|Dynamic primary or class-valued secondary?|Parenthesize computed names in .(expr) or ::(expr). A class used as a secondary key may match an ancestor: A02 defines route#A and calls route#B where B(A); result 13. This differs from resolving a receiver’s own base class.|

[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](advanced/A03-optional-errors.xtal)

## 4. Selected standard-library contracts and error behavior

|Call|Return / side effect / boundary|
|---|---|
|`a.slice(start,n:1)`|New Array of n elements; receiver unchanged. When n=0 implementation returns an empty Array before validating start. n<0 or nonempty span beyond end raises an index error.|
|`a.splice(start,n:1)` / `a[-1]`|splice returns the sliced elements and erases them from a; a valid negative offset counts from the end. In A06 slice gives 2 and leaves 123; splice gives 2 and leaves 13; [-1] gives 3. Invalid offset in probe 33 reports RuntimeError XRE1020.|
|`m[key]` / `m.default_value=v`|Return the entry or current missing-key default. Setting the default does not insert keys. In A06 a new map returns 9 for “absent” and size remains 0. The initial default is undefined.|
|`it.take(times)` / `it.inject(init,fn)`|take returns null for nonpositive counts, otherwise a Fiber; consumption stops after the requested count or end. inject runs through the input, calling fn(accumulator,item), and returns the final accumulator (init for empty).|
|`it.select(pred)` / `it.collect(conv)`|Both return lazy Fibers in the embedded definitions. select yields original items with truthy pred; collect yields conv(item). filter/map are aliases, respectively. Results may be consumed once; do not infer mutation of the input.|

This is a **selected behavioral reference**, not 788 complete method contracts. The 788 rows in chapter 16 include registrations, constructors, aliases and annotations. Use that index to locate missing contracts; test a particular signature, input and build before relying on it.

[src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](advanced/A06-container-effects.xtal)

The focused advanced suite adds seven independent probes, A01–A07, all matching recorded output. Run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` (chapter 22).

[Contents](README.md)
