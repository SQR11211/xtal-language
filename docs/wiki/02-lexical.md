# From characters to expressions: names, literals and operators

**English** · [日本語](ja/02-lexical.md) · [繁體中文](zh-TW/02-lexical.md)

### Names, comments and reserved words
Use `//` to end of line, `/* … */`, or a `#!` line comment. A bare `#` is not a generic comment: it also introduces secondary keys or protected visibility. An identifier may contain letters, digits and underscores but must not start with a digit. Leading underscores have special instance-field meaning. The original manual permits Japanese names with suitable encoding. Keywords after `.` or `::` may be member names; `obj.class` does not legalize `class: 3;`. [doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

r483’s keyword table contains `if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private`. An older manual lists `current_context` as reserved; here it is registered as a builtin function. `debug` is not in this keyword range either. The scanner traverses a half-open interval of string IDs. [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) · [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### Literals
|Notation|Meaning|Pitfall|
|---|---|---|
|`12`, `0x10`, `0b1010`|Integers; digit separators such as `1_000` are documented.|Prefixes select the base, not a string. Probe 14 adds hexadecimal and binary to obtain 26.|
|`3.5`, `2.0e-3`, `255f`|Float, exponent notation, f/F suffix.|Distinguish a trailing dot from member access; do not assume identical widths on every platform.|
|`"a\nb"`, `%[a[b]c]`|Immutable string and nested paired delimiters.|A character is also a string. `s ~= t` does not mutate the bytes of an existing string in place.|
|`%f[%(n)d:%(s)s]`|Callable format object with named or positional values.|Construct the formatter, then call it. Probe 14 prints `2:abc`. `%t` uses Text, not concatenation.|
|`[]`, `[:]`|Empty Array, empty Map.|`(a,b)` denotes multiple values. Do not confuse literals with postfix conversions such as `iter[]`.|
[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)

### Three operator questions
1. **What binds first?** Calls, members, indexing and ranges bind more tightly than multiplication and division, which outrank addition and subtraction. Shifts, comparisons, bitwise and logical operations occupy different tiers. The author’s precedence/associativity table is useful, not a complete formal grammar of parser special cases. [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **Can spacing make it invalid?** Yes. `10 + 5*6` and `10+5*6` agree with precedence; `10+5 * 6` visually groups addition first. Probe 16 reports `XCE1028` even with status zero. Use parentheses in mixed expressions; a formatter for another language can change validity.
3. **Can it dispatch?** `==` compares, `===` tests identity, `is` tests class relationships and `in` membership. Infix `~` concatenates; prefix `~` has a different role depending on the operand. Distinguish `>>` from `>>>`. Many operators dispatch via `op_*` and secondary keys; identity and short-circuiting are not ordinary methods. [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&` and `||` may return an operand rather than a Boolean. In probe 35, `0 || f()` returns 0 because zero is true, and `false && f()` does not call f. `once` caches a particular expression site, not all calls of a function: probe 15 returns the same mutable array twice, and a write through one reference is visible through the other. Whitespace can also distinguish `once(a)+b` from `once (a)+b`. [doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
