# プローブ別の入力・予測・反例・出力

[English](../19-probes.md) · **日本語** · [繁體中文](../zh-TW/19-probes.md)

各プローブは別プロセスで出力を明示し、verify.py で再現できる。単一行は特に重要な空白を含む実入力を保持する。以下は期待値で実記録は別の結果ファイルにある。 [probe-results.txt](../evidence/probe-results.txt)

* ↵ は改行記号で、出力される文字ではない。正常例は0終了を要求し、負例も作者 CLI がエラー時0終了する事実を残す。

## 01-values: 余分な戻り値は Values にまとまる

[probes/01-values.xtal](../probes/01-values.xtal)

```xtal
f: fun(){return 5,8,13,21;} a,b: f(); println(a); println(b is Values); println(b.size); println(b[0]); println(b[2]);
```

期待 stdout（順）：`5 ↵ true ↵ 3 ↵ 8 ↵ 21`. stderr は空でなければならない。

## 02-short: 不足は undefined、同時交換は別の元値を潰さない

[probes/02-short.xtal](../probes/02-short.xtal)

```xtal
a,b,c: 2,4; println(c===undefined); println(c===null); a,b=b,a; println(a); println(b);
```

期待 stdout（順）：`true ↵ false ↵ 4 ↵ 2`. stderr は空でなければならない。

## 03-scope: 同名遮蔽とクロージャでの外側更新

[probes/03-scope.xtal](../probes/03-scope.xtal)

```xtal
x: 7; { x: x; x += 2; println(x); } println(x); f: fun(){x+=1;return x;} println(f());println(x);
```

期待 stdout（順）：`9 ↵ 7 ↵ 8 ↵ 8`. stderr は空でなければならない。

## 04-truth: 0 と空文字列の真偽

[probes/04-truth.xtal](../probes/04-truth.xtal)

```xtal
println(0 ? 1:2); println("" ? 1:2); println(null ? 1:2); println(undefined ? 1:2); println(false ? 1:2);
```

期待 stdout（順）：`1 ↵ 1 ↵ 2 ↵ 2 ↵ 2`. stderr は空でなければならない。

## 05-kwargs: 名前付き引数の並べ替えと既定値

[probes/05-kwargs.xtal](../probes/05-kwargs.xtal)

```xtal
f: fun(x,y:4,z:3) x*100+y*10+z; println(f(1,z:8,y:2)); println(f(1));
```

期待 stdout（順）：`128 ↵ 143`. stderr は空でなければならない。

## 06-types: 型継承、配列の等価と同一性

[probes/06-types.xtal](../probes/06-types.xtal)

```xtal
println(4 is Float);println(4 is Int);println([1,2]==[1,2]);println([1,2]===[1,2]);
```

期待 stdout（順）：`true ↵ true ↵ true ↵ false`. stderr は空でなければならない。

## 07-members: アクセサと引数なしメソッド

[probes/07-members.xtal](../probes/07-members.xtal)

```xtal
class Meter{ + _n; twice{ return _n*2; } } m: Meter(); m.n = 6; println(m.twice); println(m.n);
```

期待 stdout（順）：`12 ↵ 6`. stderr は空でなければならない。

## 08-iterator: 遅延 select/map と times の消費

[probes/08-iterator.xtal](../probes/08-iterator.xtal)

```xtal
println([2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")); s:0;4.times{ s+=it; }println(s);
```

期待 stdout（順）：`6:12 ↵ 6`. stderr は空でなければならない。

## 09-fiber: Fiber の双方向 yield と alive

[probes/09-fiber.xtal](../probes/09-fiber.xtal)

```xtal
f: fiber(x){ y: yield x+1; yield y*2; } println(f(4)); println(f(7)); println(f.is_alive); f(); println(f.is_alive);
```

期待 stdout（順）：`5 ↵ 14 ↵ true ↵ false`. stderr は空でなければならない。

## 10-finally: 内 finally から外 catch へ

[probes/10-finally.xtal](../probes/10-finally.xtal)

```xtal
s:""; try{try{throw "x";} finally{s~="F";}}catch(e){s~="C";}println(s);
```

期待 stdout（順）：`FC`. stderr は空でなければならない。

## 11-ranges: 三つの端点の組合せ

[probes/11-ranges.xtal](../probes/11-ranges.xtal)

```xtal
println((1..3)[].join(",")); println((1..<3)[].join(","));println((1<..<3)[].join(","));
```

期待 stdout（順）：`1,2,3 ↵ 1,2 ↵ 2`. stderr は空でなければならない。

## 12-nobreak: 空ループ else/nobreak、break の抑止

[probes/12-nobreak.xtal](../probes/12-nobreak.xtal)

```xtal
for(i:0; i<0; ++i){}else{println("empty");} for(j:0; j<0; ++j){}nobreak{println("normal");} for(k:0; k<2; ++k){break;}nobreak{println("bad");}
```

期待 stdout（順）：`empty ↵ normal`. stderr は空でなければならない。

## 13-map: Map の clone と欠けたキー

[probes/13-map.xtal](../probes/13-map.xtal)

```xtal
m: ["x":8]; n:m.clone; n["x"]=13;println(m["x"]);println(n["x"]);println(m["missing"]===undefined);
```

期待 stdout（順）：`8 ↵ 13 ↵ true`. stderr は空でなければならない。

## 14-text: 数値リテラル、名前付き書式、連結

[probes/14-text.xtal](../probes/14-text.xtal)

```xtal
println(0b1010 + 0x10); println(%f[%(n)d:%(s)s](s:"abc",n:2)); println("ab" ~ "c");
```

期待 stdout（順）：`26 ↵ 2:abc ↵ abc`. stderr は空でなければならない。

## 15-once: once が同一の可変オブジェクトを保持

[probes/15-once.xtal](../probes/15-once.xtal)

```xtal
f: fun(){return once [1];} x:f();y:f();println(x===y); y[0]=9;println(x[0]);
```

期待 stdout（順）：`true ↵ 9`. stderr は空でなければならない。

## 16-space: 負例：空白と優先順位の矛盾

[probes/16-space.xtal](../probes/16-space.xtal)

```xtal
println(10+5 * 6);
```

期待 stdout（順）：空. stderr に `XCE1028` が必要。意図した診断例。

## 17-route: 負例：C++ の概念があっても Method 名はない

[probes/17-route.xtal](../probes/17-route.xtal)

```xtal
class A{ v{ return 1; } } class B(A){v{return 2;} } println(B().v);println(B() is A); println(B::v is Method);
```

期待 stdout（順）：`2 ↵ true`. stderr に `XRE1021` が必要。意図した診断例。

## 18-switch: switch の複数候補と default

[probes/18-switch.xtal](../probes/18-switch.xtal)

```xtal
f:fun(x){switch(x){case(2,4){return "hit";} default{return "miss";}}}println(f(2));println(f(3));
```

期待 stdout（順）：`hit ↵ miss`. stderr は空でなければならない。

## 19-shift: シフト、XOR、0 の真偽

[probes/19-shift.xtal](../probes/19-shift.xtal)

```xtal
println(16>>2);println(2<<3);println(3^1);println(!0);
```

期待 stdout（順）：`4 ↵ 16 ↵ 2 ↵ false`. stderr は空でなければならない。

## 20-module: lib 成員の明示登録

[probes/20-module.xtal](../probes/20-module.xtal)

```xtal
lib::WikiCounter: 31;println(lib::WikiCounter);
```

期待 stdout（順）：`31`. stderr は空でなければならない。

## 21-arguments: 残りの位置引数を添字取得

[probes/21-arguments.xtal](../probes/21-arguments.xtal)

```xtal
f:fun(x,...rest){return rest[0],rest[1];}a,b:f(1,8,9);println(a);println(b);
```

期待 stdout（順）：`8 ↵ 9`. stderr は空でなければならない。

## 22-defaults: 既定引数と明示的上書き

[probes/22-defaults.xtal](../probes/22-defaults.xtal)

```xtal
f:fun(a,b:4){return b;}println(f(9));println(f(9,7));
```

期待 stdout（順）：`4 ↵ 7`. stderr は空でなければならない。

## 23-xpeg: XPEG 全体一致の正例と負例

[probes/23-xpeg.xtal](../probes/23-xpeg.xtal)

```xtal
p: xpeg::bos >> "abc" >> xpeg::eos; println("abc".match(p) ? 1:0);println("abcd".match(p) ? 1:0);
```

期待 stdout（順）：`1 ↵ 0`. stderr は空でなければならない。

## 24-stream: メモリ流の位置と読み書き

[probes/24-stream.xtal](../probes/24-stream.xtal)

```xtal
s:MemoryStream();s.put_u8(23);s.seek(0);println(s.get_u8());
```

期待 stdout（順）：`23`. stderr は空でなければならない。

## 25-optional: 任意メソッド欠落時の undefined

[probes/25-optional.xtal](../probes/25-optional.xtal)

```xtal
class C{} c:C(); println(c.?missing()===undefined);
```

期待 stdout（順）：`true`. stderr は空でなければならない。

## 26-member-missing: 上書きメソッドと同一性

[probes/26-member-missing.xtal](../probes/26-member-missing.xtal)

```xtal
class A{ v{return 1;} } class B(A){v{return 2;}} println(B().v);println(B() is A);println(B::v===A::v);
```

期待 stdout（順）：`2 ↵ true ↵ false`. stderr は空でなければならない。

## 27-nested-tail: 既存の Values 尾を部分展開

[probes/27-nested-tail.xtal](../probes/27-nested-tail.xtal)

```xtal
f: fun(){return 3, (5,7,11);} a,b,c: f();println(a);println(b);println(c is Values);println(c[0]);println(c[1]);
```

期待 stdout（順）：`3 ↵ 5 ↵ true ↵ 7 ↵ 11`. stderr は空でなければならない。

## 28-absent-thread: 負例：既定では Thread 未登録

[probes/28-absent-thread.xtal](../probes/28-absent-thread.xtal)

```xtal
Thread();
```

期待 stdout（順）：空. stderr に `XRE1021` が必要。意図した診断例。

## 29-read-module: 実ファイルの自動ロードとキャッシュ

[probes/29-read-module.xtal](../probes/29-read-module.xtal)

```xtal
lib.append_load_path("."); a:lib::wikimodule; b:lib::wikimodule; println(a===b);println(a[0]);
```

期待 stdout（順）：`true ↵ 34`. stderr は空でなければならない。

## 30-endian: 16ビット大端値のバイト順

[probes/30-endian.xtal](../probes/30-endian.xtal)

```xtal
m:MemoryStream();m.put_u16be(0x1234);m.seek(0);println(m.get_u8());println(m.get_u8());
```

期待 stdout（順）：`18 ↵ 52`. stderr は空でなければならない。

## 31-serializer: 自己参照グラフの直列化

[probes/31-serializer.xtal](../probes/31-serializer.xtal)

```xtal
m:MemoryStream();a:[4,8];a.push_back(a);m.serialize(a);m.seek(0);b:m.deserialize;println(b[2]===b);println(b[1]);
```

期待 stdout（順）：`true ↵ 8`. stderr は空でなければならない。

## 32-lambda: Lambda の引数展開と梱包

[probes/32-lambda.xtal](../probes/32-lambda.xtal)

```xtal
l:|a,b| a+b;println(l((5,6)));v:|a| a;println(v(3,9) is Values);
```

期待 stdout（順）：`11 ↵ true`. stderr は空でなければならない。

## 33-indexerror: 負例：配列範囲外の実診断とコード

[probes/33-indexerror.xtal](../probes/33-indexerror.xtal)

```xtal
a:[3];a[5];
```

期待 stdout（順）：空. stderr に `XRE1020` が必要。意図した診断例。

## 34-fun-this: fun が元の this を捕捉

[probes/34-fun-this.xtal](../probes/34-fun-this.xtal)

```xtal
class Counter{ + _n:11; cb{ return fun{ return this.n; } } } c:Counter(); f:c.cb;println(f());
```

期待 stdout（順）：`11`. stderr は空でなければならない。

## 35-shortcircuit: 短絡が右側の副作用を抑える

[probes/35-shortcircuit.xtal](../probes/35-shortcircuit.xtal)

```xtal
i:0;f:fun(){i++;return "seen";} println(0 || f()); println(false && f()); println(i);
```

期待 stdout（順）：`0 ↵ false ↵ 0`. stderr は空でなければならない。

## 36-varargs: 名前付き・位置の余剰引数を再転送

[probes/36-varargs.xtal](../probes/36-varargs.xtal)

```xtal
f:fun(...xs){return xs[0],xs["named"]; } g:fun(...ys){return f(...ys);}a,b:g(9,named:4);println(a);println(b);
```

期待 stdout（順）：`9 ↵ 4`. stderr は空でなければならない。

## 37-case-key: 同じ主名から次キーで異なるメソッドを選択

[probes/37-case-key.xtal](../probes/37-case-key.xtal)

```xtal
class Labels{ read#"a"{return 8;} read#"b"{return 13;} } k:"b";o:Labels();println(o.read#"a");println(o.read#k);
```

期待 stdout（順）：`8 ↵ 13`. stderr は空でなければならない。



[目次](README.md)
