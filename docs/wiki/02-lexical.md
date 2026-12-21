# From characters to expressions: names, literals and operators

**English** · [日本語](ja/02-lexical.md) · [繁體中文](zh-TW/02-lexical.md)

### Names, comments and reserved words
Xtal reads `//` and `#!` as comments to the end of the line; `/* … */` encloses a block comment. A lone `#` is different: it can introduce a secondary key or protected visibility, which chapter 06 explains. Names can include letters, digits and underscores, but cannot start with a digit. An initial underscore also has a special use for instance fields. The author documents Japanese identifiers under a suitable encoding. A word reserved by the language may be usable as a member name after `.` or `::`: `obj.class` does not make `class: 3;` a legal definition. [doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

A *keyword* is a word the scanner gives a special meaning before the parser interprets the program. In r483, the keyword table contains `if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private`. An older manual calls `current_context` reserved, but r483 registers it as a built-in function. `debug` is also outside the keyword range. The scanner starts at the first string ID in that range and stops before the end ID. [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) · [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### Literals: write the value directly
|Notation|Meaning|Pitfall|
|---|---|---|
|`12`, `0x10`, `0b1010`|These are integers. The manual also documents digit separators, as in `1_000`.|The prefix sets the numeral base; it does not make a string. Probe 14 adds the hexadecimal and binary examples to get `26`.|
|`3.5`, `2.0e-3`, `255f`|Float, exponent notation, f/F suffix.|Distinguish a trailing dot from member access; do not assume identical widths on every platform.|
|`"a\nb"`, `%[a[b]c]`|Both are immutable strings. The percent form supports nesting paired delimiters.|A single character is also a string. `s ~= t` does not change the bytes of the old string in place.|
|`%f[%(n)d:%(s)s]`|Callable format object with named or positional values.|Construct the formatter, then call it. Probe 14 prints `2:abc`. `%t` uses Text, not concatenation.|
|`[]`, `[:]`|Empty Array, empty Map.|`(a,b)` denotes multiple values. Do not confuse literals with postfix conversions such as `iter[]`.|
Source: [doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) · [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)



Try the three literal forms together. These are the three statements in Probe 14:

```xtal
println(0b1010 + 0x10);
println(%f[%(n)d:%(s)s](s:"abc",n:2));
println("ab" ~ "c");
```

The lines print 26, 2:abc, and abc: the number bases, formatting arguments, and string join each have a visible result.

### Three operator questions
1. **Which operation happens first?** Calls, member access, indexing and ranges bind more tightly than multiplication and division. Those, in turn, bind more tightly than addition and subtraction. Shifts, comparisons, bitwise operations and logical operations have their own levels. The author’s table shows precedence and associativity (how equal-precedence operations group), but it does not capture every parser rule. [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **Can spaces make code invalid?** Yes. Both `10 + 5*6` and `10+5*6` fit the normal grouping, while `10+5 * 6` makes the addition look like a group of its own. Probe 16 reports `XCE1028` for that form even with exit code 0. Parentheses make the intent clear; a formatter written for another language may accidentally change whether Xtal accepts the expression.
3. **When does an operator call a method?** Many operators choose an `op_*` implementation by looking up a member and a secondary key. But identity and short-circuit operators are separate from ordinary method calls. `==` compares values, `===` checks identity, `is` tests class relationships and `in` asks about membership. Between values `~` joins them; before one value it has a different, operand-dependent role. Likewise, `>>` and `>>>` are different operations. [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&` and `||` may return an input rather than a Boolean. In Probe 35, `0 || f()` returns `0` because `0` counts as true; `false && f()` never calls `f`. `once` remembers the result at one point in the code, not all invocations of a function. Probe 15 returns the same mutable array twice. If you change it through one reference, the other reference sees that change. Spaces also distinguish `once(a)+b` from `once (a)+b`. [doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
