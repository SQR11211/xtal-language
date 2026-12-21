# Language laboratory: precise r483 syntax and behavior

**English** · [日本語](ja/27-language-laboratory.md) · [繁體中文](zh-TW/27-language-laboratory.md)

Start after the [course](23-start-course.md), or use these experiments as a reference. A short program can disprove a rule that seems plausible. **Run** means the linked file ran on the pinned r483 build. **Source** identifies the implementation behind the observation. Cases marked **Unverified** are not promised on other versions or build configurations.

## Names you did not define: filelocal, this and callee

A name from the **top level** belongs to the file outside nested blocks or functions. In the following script, `filelocal` points to the top-level scope object and `this===filelocal` is true at that point. It also finds the inherited `println`. In the inner block, `x` means the new value 7, while explicitly requesting `filelocal::x` finds 12. This observation is about the top level, not a rule that `this` always means the file. Inside a method it can be a receiver; a function can retain its defining `this`.

[Source script](course/lab-filelocal.xtal)

```xtal
x: 12;
println(this === filelocal);
println(filelocal::println === println);
{
    x: 7;
    println(x);
    println(filelocal::x);
}
```

Expected output:

```text
true
true
7
12
```

The callable name `callee` refers to the callable currently executing, not to the one that called it. The example uses it to multiply `5 × 4 × 3 × 2 × 1` by **recursion**, which means calling the same function with a smaller input until it reaches its stopping case. `fun answer{…}` omits empty parentheses in the definition, not in the call `answer()`. Lambdas also accept a block with an explicit return. `dofun{…}` defines a function and invokes it immediately. The tokenizer has reserved spellings, including `do` and `xtal`, but a reserved word is not proof that a working statement is implemented.

[Source script](course/lab-callable.xtal)

```xtal
fun answer{ return 42; }
println(answer());
f: |a,b|{ return a+b; }
println(f(10,20));
recur: fun(n){ return n<=1 ? 1 : n*callee(n-1); };
println(recur(5));
value: dofun{ return 5; };
println(value);
```

Expected output:

```text
42
30
120
5
```

Source: [src/xtal/xtal_parser.cpp:983–1009](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L983-L1009) · [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [doc/doc.cpp:364–398](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L364-L398)

## Literals: escape sequences, percent delimiters, and translation

A backslash introduces an **escape sequence**. The r483 string reader handles `\n` (line feed), `\r` (carriage return), `\t` (horizontal tab), `\f` (form feed), `\b` (backspace), `\\` (backslash), and `\"` (quotation mark). Its default branch preserves the slash and the following character. The `\v` test therefore prints character codes for `a`, a backslash, `v` and `b`, not a vertical tab. The old manual does not match this case. For Japanese identifiers, the UTF-8 smoke case uses `あいう` and prints 100; this is not a guarantee for all encodings or Unicode cases. For a decimal exponent write `5.0e-2`, which prints 0.05.

[Source script](course/lab-escape-v.xtal)

```xtal
s:"a\vb";
s{ println(it.ascii); }
```

Expected output:

```text
97
92
118
98
```

[Source script](course/lab-literal-utf8.xtal)

```xtal
あいう:100;
println(あいう);
println(5.0e-2);
```

Expected output:

```text
100
0.05
```

After `%`, `%f` or `%t`, paired delimiters `()`, `<>`, `{}` and `[]` may nest. The reader also accepts symmetric delimiters from this whitelist: ``! ? " & # ' | : ^ + - * / @ $ . = ~ ` ;``. It does not accept every punctuation character; `%_abc_` gives `XCE1017`. A plain `%[…]` produces a string. So does `%f[…]`: it is not a separate public Format type, and an ordinary format String such as `"%d"` can be called too. `%d%%` shows a numeric insertion followed by a literal percent sign.

`%t[hello]` creates a `Text` holding a translation key, not the already translated String. The example installs a map that maps the key `hello` to `Hi %(who)s`; calling the Text with `who:"Ada"` produces `Hi Ada`. Replacing the map with an empty one makes that same Text return the key `hello`. Keep the key object if you need future calls to reflect map changes. Array and Map literals also allow a trailing comma and mixed values; a Map key need not be a string, as the key `5` in the second test shows.

[Source script](course/lab-format.xtal)

```xtal
fmt: %f[%d%%];
println(fmt is String);
println(fmt(7));
println("%d"(7));
println(%[a[b]c]);
t: %t[hello];
println(t is Text);
assign_text_map(["hello":"Hi %(who)s"]);
println(t(who:"Ada"));
assign_text_map([:]);
println(t());
```

Expected output:

```text
true
7%
7
a[b]c
true
Hi Ada
hello
```

[Source script](course/lab-initializers.xtal)

```xtal
a:["x",2,3.5,];
m:["one":1,5:"five",];
println(a[0]);
println(a[1]);
println(m[5]);
```

Expected output:

```text
x
2
five
```

Source: [src/xtal/xtal_parser.cpp:667–723](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L667-L723) · [src/xtal/xtal_parser.cpp:933–970](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L933-L970) · [src/xtal/xtal_codebuilder2.cpp:496–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L496-L505) · [src/xtal/xtal_text.cpp:275–289](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_text.cpp#L275-L289)

## What is allowed inside a condition or an argument?

`if(v: expr)` defines and tests `v` within that conditional. In the Run example, 0 is true, and `v` is available in the `else` for null; these definitions do not add a lasting name to the surrounding scope. r483 rejects `while(v: expr)` even though the old tutorial shows it. Define the variable first, test it in the `while`, and update it at the appropriate point in the body. `if(x=1)` is also rejected: an assignment is a statement, not a comparison. The conditional expression `condition ? a:b` only evaluates the chosen branch. The test using a printing function confirms the other branch is not called.

[Source script](course/lab-if-scope.xtal)

```xtal
if(v:0){ println(v); }
if(v:null){ println(false); }else{ println(v===null); }
```

Expected output:

```text
0
true
```

[Source script](course/lab-if-ternary.xtal)

```xtal
fn:fun(){ println("not chosen"); return 1; };
println(true ? 7 : fn());
println(false ? fn() : 8);
```

Expected output:

```text
7
8
```

In `switch`, case matching uses identity rather than equality by content. The first case in the next program makes a new array with the same items as `a`; it does not match. The next case is the exact object, so it does. The float `4.0` does not match the integer `4`. A case does not fall through to the next case, and a `break` inside a case can break an enclosing loop. Expressions like `f() catch(e) "fallback"`, by contrast, do return an alternative value when a function throws. `throw` itself is a statement, not something to put in parentheses as an expression.

[Source script](course/lab-switch-identity.xtal)

```xtal
a:[1];
switch(a){ case([1]){ println("equal copy"); } case(a){ println("same object"); }}
switch(4){ case(4.0){ println("float"); } case(4){ println("int"); }}
for(i:0; i<2; ++i){ switch(i){ case(0){ break; }} println("loop body end"); }
println("after loop");
```

Expected output:

```text
same object
int
after loop
```

[Source script](course/lab-catch-expression.xtal)

```xtal
f:fun(){ throw "not ready"; };
x:f() catch(e) "fallback";
println(x);
```

Expected output:

```text
fallback
```

Default arguments have a boundary too. In `fun(x:4)`, an explicit `undefined` activates the default, while `null` remains a value. Do not assume that every positional parameter can instead be supplied by name: for `fun(x,y:4)`, the tested call `f(x:11)` reports `XRE1006`. Compare with the successful call that supplies the first positional argument. [Chapter 04](04-call.md) covers `Arguments` and spreading.

[Source script](course/lab-named-default.xtal)

```xtal
f:fun(x:4) x;
println(f(undefined));
println(f(null)===null);
```

Expected output:

```text
4
true
```

Source: [src/xtal/xtal_parser.cpp:1277–1389](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1277-L1389) · [doc/doc.cpp:1292–1297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1292-L1297) · [doc/doc.cpp:1352–1357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1352-L1357) · [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492)

## Loops: when first_step is reliable

You can use `first_step` to print a separator only after the first item. In the tested conditioned `for`, `while` and Array block, it is true on the first pass and false afterward. An omitted `for` condition is different. The compiler only emits the boolean updates for the condition path. We observed `null` when the unconditional loop ran after the earlier loops in the first example and `undefined` when the unconditional loop ran by itself. Do not depend on either value in that form. If needed, define and update your own flag in the loop.

[Source script](course/lab-first-step.xtal)

```xtal
for(i:0; i<3; ++i){ println(first_step); }
i:0;
while(i<2){ println(first_step); ++i; }
[3,4]{ println(first_step); }
for(j:0;;++j){ println(first_step); if(j>=1){ break; } }
```

Expected output:

```text
true
false
false
true
false
true
false
null
null
```

[Source script](course/lab-first-step-alone.xtal)

```xtal
for(i:0;;++i){
    println(first_step);
    println(first_step===undefined);
    println(first_step===null);
    if(i>=1){ break; }
}
```

Expected output:

```text
undefined
true
false
undefined
true
false
```

`yield` with no outgoing value is also useful. Two Fibers can hand control back without exchanging a value. This script calls them in alternating order, so the call order explains every print. There is no unit of time and no OS thread. An upstream scheduling demonstration is a host design, not a guarantee about fairness or a built-in scheduler.

[Source script](course/lab-fiber-cooperation.xtal)

```xtal
a:fiber{ println("a1"); yield; println("a2"); };
b:fiber{ println("b1"); yield; println("b2"); };
a(); b(); a(); b();
println(a.is_alive);
println(b.is_alive);
```

Expected output:

```text
a1
b1
a2
b2
false
false
```

Source: [src/xtal/xtal_codebuilder2.cpp:1142–1168](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L1142-L1168) · [doc/doc.cpp:742–842](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L742-L842) · [test/test_fiber.xtal:1–76](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal#L1-L76)

## Update statements and an omitted operator spelling

Prefix `++i` and postfix `i++` update the variable in the statement position shown here. They do not produce the C-style expression result for `println(++i)`. The test of the compound spellings runs `+= -= *= /= %= &= |= ^= <<= >>>=` and the concatenation assignment `~=`. Notice that `>>=` is not on that list: the r483 tokenizer accepts `>>` and `>>>=`, but does not combine two greater-than signs and an equals sign into one token. The tested `>>=` form raises `XCE1001`. Use `i = i >> count` for a plain variable. When updating a property or index, first check how often the receiver and getter will be evaluated before replacing it with a longer expression.

[Source script](course/lab-assignment.xtal)

```xtal
i:1;
++i;
println(i);
j:1;
j++;
println(j);
```

Expected output:

```text
2
2
```

[Source script](course/lab-compound.xtal)

```xtal
i:12; i+=2; println(i);
i-=1; println(i);
i*=2; println(i);
i/=2; println(i);
i%=5; println(i);
i&=1; println(i);
i|=4; println(i);
i^=2; println(i);
i<<=1; println(i);
i>>>=1; println(i);
i = i >> 1; println(i);
s:"x"; s~="y"; println(s);
```

Expected output:

```text
14
13
26
13
3
1
5
7
14
7
3
xy
```

- **Try the negative cases:** [assignment in if](course/lab-if-not-assign.xtal) reports `XCE1002`, [definition in while](course/lab-while-no-definition.xtal) reports `XCE1002`, [increment as expression](course/lab-assignment-no-expression.xtal) reports `XCE1002`, [signed shift assignment](course/lab-shift-assignment.xtal) reports `XCE1001`, [invalid percent delimiter](course/lab-format-bad-delimiter.xtal) reports `XCE1017`, and [missing positional parameter](course/lab-named-required.xtal) reports `XRE1006`. Each has no stdout and the ordinary CLI exits 0 in this build.

Source: [src/xtal/xtal_parser.cpp:487–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L487-L505) · [src/xtal/xtal_parser.cpp:1435–1561](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1435-L1561) · [doc/doc.cpp:1077–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1077-L1275)

[Wiki contents](README.md)
