# Probe by probe: inputs, predictions, counterexamples and output

**English** · [日本語](ja/19-probes.md) · [繁體中文](zh-TW/19-probes.md)

A probe is a small script you can run by itself. The checker `verify.py` starts a separate process for each one, then compares the result with the expectation listed here. We show the original script text, often on one line, so that meaningful spaces are not changed by formatting. The results file records the actual run; the examples below tell you what to look for. [probe-results.txt](evidence/probe-results.txt)

* Read `↵` as a line break, not a character the program prints. A normal case must exit with code 0. An intentional error case can also exit 0 in the author’s CLI, so the checker looks for its specific error message.

## Probe 01-values: Surplus returns pack into Values

[probes/01-values.xtal](probes/01-values.xtal)

```xtal
f: fun(){return 5,8,13,21;} a,b: f(); println(a); println(b is Values); println(b.size); println(b[0]); println(b[2]);
```

The script should print, in order: `5 ↵ true ↵ 3 ↵ 8 ↵ 21`. Standard error should be empty.

## Probe 02-short: Missing slots are undefined; simultaneous swap

[probes/02-short.xtal](probes/02-short.xtal)

```xtal
a,b,c: 2,4; println(c===undefined); println(c===null); a,b=b,a; println(a); println(b);
```

The script should print, in order: `true ↵ false ↵ 4 ↵ 2`. Standard error should be empty.

## Probe 03-scope: Shadowing and captured outer variable

[probes/03-scope.xtal](probes/03-scope.xtal)

```xtal
x: 7; { x: x; x += 2; println(x); } println(x); f: fun(){x+=1;return x;} println(f());println(x);
```

The script should print, in order: `9 ↵ 7 ↵ 8 ↵ 8`. Standard error should be empty.

## Probe 04-truth: Truth of zero and empty string

[probes/04-truth.xtal](probes/04-truth.xtal)

```xtal
println(0 ? 1:2); println("" ? 1:2); println(null ? 1:2); println(undefined ? 1:2); println(false ? 1:2);
```

The script should print, in order: `1 ↵ 1 ↵ 2 ↵ 2 ↵ 2`. Standard error should be empty.

## Probe 05-kwargs: Reordered names and defaults

[probes/05-kwargs.xtal](probes/05-kwargs.xtal)

```xtal
f: fun(x,y:4,z:3) x*100+y*10+z; println(f(1,z:8,y:2)); println(f(1));
```

The script should print, in order: `128 ↵ 143`. Standard error should be empty.

## Probe 06-types: Type inheritance, equality and identity

[probes/06-types.xtal](probes/06-types.xtal)

```xtal
println(4 is Float);println(4 is Int);println([1,2]==[1,2]);println([1,2]===[1,2]);
```

The script should print, in order: `true ↵ true ↵ true ↵ false`. Standard error should be empty.

## Probe 07-members: Accessors and zero-argument sends

[probes/07-members.xtal](probes/07-members.xtal)

```xtal
class Meter{ + _n; twice{ return _n*2; } } m: Meter(); m.n = 6; println(m.twice); println(m.n);
```

The script should print, in order: `12 ↵ 6`. Standard error should be empty.

## Probe 08-iterator: Consuming select/map and times

[probes/08-iterator.xtal](probes/08-iterator.xtal)

```xtal
println([2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")); s:0;4.times{ s+=it; }println(s);
```

The script should print, in order: `6:12 ↵ 6`. Standard error should be empty.

## Probe 09-fiber: Two-way yield and alive state

[probes/09-fiber.xtal](probes/09-fiber.xtal)

```xtal
f: fiber(x){ y: yield x+1; yield y*2; } println(f(4)); println(f(7)); println(f.is_alive); f(); println(f.is_alive);
```

The script should print, in order: `5 ↵ 14 ↵ true ↵ false`. Standard error should be empty.

## Probe 10-finally: Inner finally before outer catch

[probes/10-finally.xtal](probes/10-finally.xtal)

```xtal
s:""; try{try{throw "x";} finally{s~="F";}}catch(e){s~="C";}println(s);
```

The script should print, in order: `FC`. Standard error should be empty.

## Probe 11-ranges: Three endpoint combinations

[probes/11-ranges.xtal](probes/11-ranges.xtal)

```xtal
println((1..3)[].join(",")); println((1..<3)[].join(","));println((1<..<3)[].join(","));
```

The script should print, in order: `1,2,3 ↵ 1,2 ↵ 2`. Standard error should be empty.

## Probe 12-nobreak: Empty-loop else/nobreak; break suppresses nobreak

[probes/12-nobreak.xtal](probes/12-nobreak.xtal)

```xtal
for(i:0; i<0; ++i){}else{println("empty");} for(j:0; j<0; ++j){}nobreak{println("normal");} for(k:0; k<2; ++k){break;}nobreak{println("bad");}
```

The script should print, in order: `empty ↵ normal`. Standard error should be empty.

## Probe 13-map: Map clone and missing keys

[probes/13-map.xtal](probes/13-map.xtal)

```xtal
m: ["x":8]; n:m.clone; n["x"]=13;println(m["x"]);println(n["x"]);println(m["missing"]===undefined);
```

The script should print, in order: `8 ↵ 13 ↵ true`. Standard error should be empty.

## Probe 14-text: Numeric literals, named formatting, concatenation

[probes/14-text.xtal](probes/14-text.xtal)

```xtal
println(0b1010 + 0x10); println(%f[%(n)d:%(s)s](s:"abc",n:2)); println("ab" ~ "c");
```

The script should print, in order: `26 ↵ 2:abc ↵ abc`. Standard error should be empty.

## Probe 15-once: once preserves a mutable object

[probes/15-once.xtal](probes/15-once.xtal)

```xtal
f: fun(){return once [1];} x:f();y:f();println(x===y); y[0]=9;println(x[0]);
```

The script should print, in order: `true ↵ 9`. Standard error should be empty.

## Probe 16-space: Negative: whitespace disagrees with precedence

[probes/16-space.xtal](probes/16-space.xtal)

```xtal
println(10+5 * 6);
```

The script should not write to standard output. Standard error should contain `XCE1028`; this is an intentional diagnostic.

## Probe 17-route: Negative: Method has no publicly resolvable name here

[probes/17-route.xtal](probes/17-route.xtal)

```xtal
class A{ v{ return 1; } } class B(A){v{return 2;} } println(B().v);println(B() is A); println(B::v is Method);
```

The script should print, in order: `2 ↵ true`. Standard error should contain `XRE1021`; this is an intentional diagnostic.

## Probe 18-switch: Switch multiple case values and default

[probes/18-switch.xtal](probes/18-switch.xtal)

```xtal
f:fun(x){switch(x){case(2,4){return "hit";} default{return "miss";}}}println(f(2));println(f(3));
```

The script should print, in order: `hit ↵ miss`. Standard error should be empty.

## Probe 19-shift: Shifts, XOR and zero truth

[probes/19-shift.xtal](probes/19-shift.xtal)

```xtal
println(16>>2);println(2<<3);println(3^1);println(!0);
```

The script should print, in order: `4 ↵ 16 ↵ 2 ↵ false`. Standard error should be empty.

## Probe 20-module: Register a lib member explicitly

[probes/20-module.xtal](probes/20-module.xtal)

```xtal
lib::WikiCounter: 31;println(lib::WikiCounter);
```

The script should print, in order: `31`. Standard error should be empty.

## Probe 21-arguments: Index remaining positional arguments

[probes/21-arguments.xtal](probes/21-arguments.xtal)

```xtal
f:fun(x,...rest){return rest[0],rest[1];}a,b:f(1,8,9);println(a);println(b);
```

The script should print, in order: `8 ↵ 9`. Standard error should be empty.

## Probe 22-defaults: Default parameter and explicit override

[probes/22-defaults.xtal](probes/22-defaults.xtal)

```xtal
f:fun(a,b:4){return b;}println(f(9));println(f(9,7));
```

The script should print, in order: `4 ↵ 7`. Standard error should be empty.

## Probe 23-xpeg: Positive/negative whole-input XPEG match

[probes/23-xpeg.xtal](probes/23-xpeg.xtal)

```xtal
p: xpeg::bos >> "abc" >> xpeg::eos; println("abc".match(p) ? 1:0);println("abcd".match(p) ? 1:0);
```

The script should print, in order: `1 ↵ 0`. Standard error should be empty.

## Probe 24-stream: Memory stream position and I/O

[probes/24-stream.xtal](probes/24-stream.xtal)

```xtal
s:MemoryStream();s.put_u8(23);s.seek(0);println(s.get_u8());
```

The script should print, in order: `23`. Standard error should be empty.

## Probe 25-optional: Optional send to absent method

[probes/25-optional.xtal](probes/25-optional.xtal)

```xtal
class C{} c:C(); println(c.?missing()===undefined);
```

The script should print, in order: `true`. Standard error should be empty.

## Probe 26-member-missing: Overridden method and identity

[probes/26-member-missing.xtal](probes/26-member-missing.xtal)

```xtal
class A{ v{return 1;} } class B(A){v{return 2;}} println(B().v);println(B() is A);println(B::v===A::v);
```

The script should print, in order: `2 ↵ true ↵ false`. Standard error should be empty.

## Probe 27-nested-tail: Expand an existing Values tail partially

[probes/27-nested-tail.xtal](probes/27-nested-tail.xtal)

```xtal
f: fun(){return 3, (5,7,11);} a,b,c: f();println(a);println(b);println(c is Values);println(c[0]);println(c[1]);
```

The script should print, in order: `3 ↵ 5 ↵ true ↵ 7 ↵ 11`. Standard error should be empty.

## Probe 28-absent-thread: Negative: Thread is not registered by default

[probes/28-absent-thread.xtal](probes/28-absent-thread.xtal)

```xtal
Thread();
```

The script should not write to standard output. Standard error should contain `XRE1021`; this is an intentional diagnostic.

## Probe 29-read-module: Load a local module and observe caching

[probes/29-read-module.xtal](probes/29-read-module.xtal)

```xtal
lib.append_load_path("."); a:lib::wikimodule; b:lib::wikimodule; println(a===b);println(a[0]);
```

The script should print, in order: `true ↵ 34`. Standard error should be empty.

## Probe 30-endian: Byte order of big-endian 16-bit data

[probes/30-endian.xtal](probes/30-endian.xtal)

```xtal
m:MemoryStream();m.put_u16be(0x1234);m.seek(0);println(m.get_u8());println(m.get_u8());
```

The script should print, in order: `18 ↵ 52`. Standard error should be empty.

## Probe 31-serializer: Serialize a self-referential graph

[probes/31-serializer.xtal](probes/31-serializer.xtal)

```xtal
m:MemoryStream();a:[4,8];a.push_back(a);m.serialize(a);m.seek(0);b:m.deserialize;println(b[2]===b);println(b[1]);
```

The script should print, in order: `true ↵ 8`. Standard error should be empty.

## Probe 32-lambda: Lambda argument expansion and packing

[probes/32-lambda.xtal](probes/32-lambda.xtal)

```xtal
l:|a,b| a+b;println(l((5,6)));v:|a| a;println(v(3,9) is Values);
```

The script should print, in order: `11 ↵ true`. Standard error should be empty.

## Probe 33-indexerror: Negative: actual array-bounds error and code

[probes/33-indexerror.xtal](probes/33-indexerror.xtal)

```xtal
a:[3];a[5];
```

The script should not write to standard output. Standard error should contain `XRE1020`; this is an intentional diagnostic.

## Probe 34-fun-this: fun captures the original this

[probes/34-fun-this.xtal](probes/34-fun-this.xtal)

```xtal
class Counter{ + _n:11; cb{ return fun{ return this.n; } } } c:Counter(); f:c.cb;println(f());
```

The script should print, in order: `11`. Standard error should be empty.

## Probe 35-shortcircuit: Short-circuit suppresses right-hand effects

[probes/35-shortcircuit.xtal](probes/35-shortcircuit.xtal)

```xtal
i:0;f:fun(){i++;return "seen";} println(0 || f()); println(false && f()); println(i);
```

The script should print, in order: `0 ↵ false ↵ 0`. Standard error should be empty.

## Probe 36-varargs: Forward named/positional rest arguments

[probes/36-varargs.xtal](probes/36-varargs.xtal)

```xtal
f:fun(...xs){return xs[0],xs["named"]; } g:fun(...ys){return f(...ys);}a,b:g(9,named:4);println(a);println(b);
```

The script should print, in order: `9 ↵ 4`. Standard error should be empty.

## Probe 37-case-key: Select method by secondary key

[probes/37-case-key.xtal](probes/37-case-key.xtal)

```xtal
class Labels{ read#"a"{return 8;} read#"b"{return 13;} } k:"b";o:Labels();println(o.read#"a");println(o.read#k);
```

The script should print, in order: `8 ↵ 13`. Standard error should be empty.



[Contents](README.md)
