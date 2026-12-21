# Precision reference: precedence, dispatch and library contracts

**English** · [日本語](ja/22-precision.md) · [繁體中文](zh-TW/22-precision.md)

Use this chapter after you have tried the basic syntax, or when you can parse a script but cannot explain its result. The examples A01–A07 are small programs you can run independently on the same, unmodified CLI. They distinguish real behavior from rules that only look similar in another interpreter.

## 1. Precedence and associativity, highest first

Precedence tells you which operators form a group first. Associativity tells you how to group equal-precedence operators, such as the subtractions in `a-b-c`. The levels below come from the author’s table, not from instruction or syntax-tree numbers. The parser also separates member and namespace access and has lower tiers for the conditional and catch expressions, which the old numbered table does not fully show. Parentheses make the intended grouping explicit without borrowing rules from another language.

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

In Probe A04 the function `f()` changes a counter on every call. `once(10)+f()` gives `11`, then `12`, because only `10` is remembered. `once (10)+f()` gives `13` twice because it remembers the sum. Probe 16 is a different failure: spaces can imply a grouping that conflicts with the normal precedence, and then compilation reports `XCE1028`.

Source: [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](advanced/A04-once-spacing.xtal)

## 2. Operator dispatch: receiver, direction, result

The *receiver* is the value whose method is chosen. In an ordinary-looking comparison, it is not always the value written on the left. The table shows the semantic method and fallback, not that the VM always calls a script method for primitive values. The compiler encodes operand order and the true or false branch; the VM can take a faster route for primitives.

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

Probe A07 registers `op_lt` and `op_in` for tagged objects, with the class itself as their secondary key. Each method prints its receiver and returns true. `a>b` prints `b` then `true`; `a<=b` prints `b` then `false`; `a in b` prints `a` then `true`. Logging the receiver catches bugs that a Boolean by itself can hide. Probe A05 makes a different check: `(1..3)` is an `IntRange`, and two half-open ranges have the expected kind constants.

Source: [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](advanced/A05-range-kind.xtal) · [A07-compare-receivers](advanced/A07-compare-receivers.xtal)

## 3. Visibility, static references, virtual sends and secondary keys

A visibility marker controls who may use a member. The author describes `+` / `public` as available from outside, `#` / `protected` as available from methods of the class and its subclasses, and `-` / `private` as available from within the declaring class. An instance field starting with `_` has a separate restriction: its raw name belongs to the class body that defines it. `+_x` gives you a getter `x` and a setter `set_x`, not permission for subclasses to access `_x` directly. Write separate accessors if reading and writing need different permissions.

|Question|Correct form and counterexample|
|---|---|
|Will I call the method written in this class, or an override?|Inside `A`, `value()` gets the name from its defining scope. `this.value()` sends the message to the actual instance. Probe A01 has `A` return `11` and `B` override with `22`; `B().fixed` still gives `11`, while `B().virtual_value` gives `22`.|
|What happens if the member is absent?|`C::name` fetches the member, while `o.name` sends a message. Their optional forms `C::?name` and `o.?name()` give `undefined` if it is missing. Probe A03 checks both missing cases and then catches an exception raised inside an existing optional method. The optional syntax does not swallow that exception.|
|How do I compute the name or use a class as a secondary key?|Use parentheses in `.(expr)` or `::(expr)` to compute the main name. A class supplied as a secondary key can match one of its ancestors. Probe A02 defines `route#A` and finds it via `route#B`, where `B(A)`; the result is `13`. This checks the key’s ancestors, not the receiver’s base classes.|

Source: [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](advanced/A03-optional-errors.xtal)

## 4. Selected standard-library contracts and error behavior

|Call|Return / side effect / boundary|
|---|---|
|`a.slice(start,n:1)`|Copies `n` items into a new Array and leaves `a` alone. With `n=0` it returns an empty Array before testing `start`. A negative count or a nonempty segment outside the array raises an index error.|
|`a.splice(start,n:1)` / `a[-1]`|`splice` returns the copied segment and removes it from `a`. A valid negative index counts from the end. Probe A06 uses `slice` to read `2`, keeping `123`, then uses `splice` to take `2` and leave `13`. `[-1]` returns `3`. An invalid index reports `RuntimeError XRE1020` in Probe 33.|
|`m[key]` / `m.default_value=v`|Return the entry or current missing-key default. Setting the default does not insert keys. In A06 a new map returns 9 for “absent” and size remains 0. The initial default is undefined.|
|`it.take(times)` / `it.inject(init,fn)`|`take` returns `null` if the count is zero or negative. Otherwise it returns a Fiber that stops at the count or end of input. `inject` calls `fn(accumulator,item)` on the items in turn, carrying the result forward; on empty input it returns `init`.|
|`it.select(pred)` / `it.collect(conv)`|Both return lazy Fibers in the embedded definitions. select yields original items with truthy pred; collect yields conv(item). filter/map are aliases, respectively. Results may be consumed once; do not infer mutation of the input.|

This chapter documents the behavior of particular methods, not every registered function. The 788 indexed rows in chapter 16 include registrations, constructors, aliases and annotations. Use the index to find the source for another method, then check the exact argument form, input and build you plan to rely on.

Source: [src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](advanced/A06-container-effects.xtal)

To repeat these seven checks, use the setup from chapter 14 and run `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`. The recorded run matched all seven outputs. That result applies to these inputs and this build, not to all combinations in the tables.

[Contents](README.md)
