# 逐例讀寫：輸入、預測、反例與輸出

[English](../19-probes.md) · [日本語](../ja/19-probes.md) · **繁體中文**

每例獨立程序和明確輸出；可用 verify.py 直接重跑。探針中的單行是為保留原始輸入，尤其空白具有語義。下列是期望值，實際跑次另見 [探針結果](../evidence/probe-results.txt)。

* ↵ 表示換行，非輸出字元。一般成功例也要求 exit 0。負案例保留作者 CLI 仍會 exit 0 的可觀察事實。

## 01-values：多餘返回值被包為 Values，不是丟棄

[probes/01-values.xtal](../probes/01-values.xtal)

```xtal
f: fun(){return 5,8,13,21;} a,b: f(); println(a); println(b is Values); println(b.size); println(b[0]); println(b[2]);
```

預期 stdout（依序）：`5 ↵ true ↵ 3 ↵ 8 ↵ 21`。stderr 必須空白。

## 02-short：短缺格是 undefined；對調沒有覆蓋另一個來源

[probes/02-short.xtal](../probes/02-short.xtal)

```xtal
a,b,c: 2,4; println(c===undefined); println(c===null); a,b=b,a; println(a); println(b);
```

預期 stdout（依序）：`true ↵ false ↵ 4 ↵ 2`。stderr 必須空白。

## 03-scope：同名遮蔽、閉包改到外部名稱

[probes/03-scope.xtal](../probes/03-scope.xtal)

```xtal
x: 7; { x: x; x += 2; println(x); } println(x); f: fun(){x+=1;return x;} println(f());println(x);
```

預期 stdout（依序）：`9 ↵ 7 ↵ 8 ↵ 8`。stderr 必須空白。

## 04-truth：真值規則含 0 與空字串

[probes/04-truth.xtal](../probes/04-truth.xtal)

```xtal
println(0 ? 1:2); println("" ? 1:2); println(null ? 1:2); println(undefined ? 1:2); println(false ? 1:2);
```

預期 stdout（依序）：`1 ↵ 1 ↵ 2 ↵ 2 ↵ 2`。stderr 必須空白。

## 05-kwargs：引數名重排與預設值

[probes/05-kwargs.xtal](../probes/05-kwargs.xtal)

```xtal
f: fun(x,y:4,z:3) x*100+y*10+z; println(f(1,z:8,y:2)); println(f(1));
```

預期 stdout（依序）：`128 ↵ 143`。stderr 必須空白。

## 06-types：型別繼承、陣列相等與身分

[probes/06-types.xtal](../probes/06-types.xtal)

```xtal
println(4 is Float);println(4 is Int);println([1,2]==[1,2]);println([1,2]===[1,2]);
```

預期 stdout（依序）：`true ↵ true ↵ true ↵ false`。stderr 必須空白。

## 07-members：存取器與零參數方法

[probes/07-members.xtal](../probes/07-members.xtal)

```xtal
class Meter{ + _n; twice{ return _n*2; } } m: Meter(); m.n = 6; println(m.twice); println(m.n);
```

預期 stdout（依序）：`12 ↵ 6`。stderr 必須空白。

## 08-iterator：惰性 select/map 與 times 消費

[probes/08-iterator.xtal](../probes/08-iterator.xtal)

```xtal
println([2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")); s:0;4.times{ s+=it; }println(s);
```

預期 stdout（依序）：`6:12 ↵ 6`。stderr 必須空白。

## 09-fiber：Fiber 雙向 yield 與 alive

[probes/09-fiber.xtal](../probes/09-fiber.xtal)

```xtal
f: fiber(x){ y: yield x+1; yield y*2; } println(f(4)); println(f(7)); println(f.is_alive); f(); println(f.is_alive);
```

預期 stdout（依序）：`5 ↵ 14 ↵ true ↵ false`。stderr 必須空白。

## 10-finally：內 finally 在外 catch 前

[probes/10-finally.xtal](../probes/10-finally.xtal)

```xtal
s:""; try{try{throw "x";} finally{s~="F";}}catch(e){s~="C";}println(s);
```

預期 stdout（依序）：`FC`。stderr 必須空白。

## 11-ranges：三種端點組合

[probes/11-ranges.xtal](../probes/11-ranges.xtal)

```xtal
println((1..3)[].join(",")); println((1..<3)[].join(","));println((1<..<3)[].join(","));
```

預期 stdout（依序）：`1,2,3 ↵ 1,2 ↵ 2`。stderr 必須空白。

## 12-nobreak：空迴圈 else / nobreak；break 抑制 nobreak

[probes/12-nobreak.xtal](../probes/12-nobreak.xtal)

```xtal
for(i:0; i<0; ++i){}else{println("empty");} for(j:0; j<0; ++j){}nobreak{println("normal");} for(k:0; k<2; ++k){break;}nobreak{println("bad");}
```

預期 stdout（依序）：`empty ↵ normal`。stderr 必須空白。

## 13-map：Map clone 與缺鍵值

[probes/13-map.xtal](../probes/13-map.xtal)

```xtal
m: ["x":8]; n:m.clone; n["x"]=13;println(m["x"]);println(n["x"]);println(m["missing"]===undefined);
```

預期 stdout（依序）：`8 ↵ 13 ↵ true`。stderr 必須空白。

## 14-text：數字字面值、命名格式及串接

[probes/14-text.xtal](../probes/14-text.xtal)

```xtal
println(0b1010 + 0x10); println(%f[%(n)d:%(s)s](s:"abc",n:2)); println("ab" ~ "c");
```

預期 stdout（依序）：`26 ↵ 2:abc ↵ abc`。stderr 必須空白。

## 15-once：once 保存同一個可變物件

[probes/15-once.xtal](../probes/15-once.xtal)

```xtal
f: fun(){return once [1];} x:f();y:f();println(x===y); y[0]=9;println(x[0]);
```

預期 stdout（依序）：`true ↵ 9`。stderr 必須空白。

## 16-space：反例：空格與優先序矛盾

[probes/16-space.xtal](../probes/16-space.xtal)

```xtal
println(10+5 * 6);
```

預期 stdout（依序）：空。stderr 必須包含 `XCE1028`，這是一個預期診斷案例。

## 17-route：反例：C++ 類別概念不保證有腳本名字 Method

[probes/17-route.xtal](../probes/17-route.xtal)

```xtal
class A{ v{ return 1; } } class B(A){v{return 2;} } println(B().v);println(B() is A); println(B::v is Method);
```

預期 stdout（依序）：`2 ↵ true`。stderr 必須包含 `XRE1021`，這是一個預期診斷案例。

## 18-switch：switch 多選一與 default

[probes/18-switch.xtal](../probes/18-switch.xtal)

```xtal
f:fun(x){switch(x){case(2,4){return "hit";} default{return "miss";}}}println(f(2));println(f(3));
```

預期 stdout（依序）：`hit ↵ miss`。stderr 必須空白。

## 19-shift：位移、位元 XOR 與 0 的真值

[probes/19-shift.xtal](../probes/19-shift.xtal)

```xtal
println(16>>2);println(2<<3);println(3^1);println(!0);
```

預期 stdout（依序）：`4 ↵ 16 ↵ 2 ↵ false`。stderr 必須空白。

## 20-module：顯式註冊 lib 成員

[probes/20-module.xtal](../probes/20-module.xtal)

```xtal
lib::WikiCounter: 31;println(lib::WikiCounter);
```

預期 stdout（依序）：`31`。stderr 必須空白。

## 21-arguments：位置餘參按索引取值

[probes/21-arguments.xtal](../probes/21-arguments.xtal)

```xtal
f:fun(x,...rest){return rest[0],rest[1];}a,b:f(1,8,9);println(a);println(b);
```

預期 stdout（依序）：`8 ↵ 9`。stderr 必須空白。

## 22-defaults：預設形參及明確覆蓋

[probes/22-defaults.xtal](../probes/22-defaults.xtal)

```xtal
f:fun(a,b:4){return b;}println(f(9));println(f(9,7));
```

預期 stdout（依序）：`4 ↵ 7`。stderr 必須空白。

## 23-xpeg：XPEG 完整匹配的正反輸入

[probes/23-xpeg.xtal](../probes/23-xpeg.xtal)

```xtal
p: xpeg::bos >> "abc" >> xpeg::eos; println("abc".match(p) ? 1:0);println("abcd".match(p) ? 1:0);
```

預期 stdout（依序）：`1 ↵ 0`。stderr 必須空白。

## 24-stream：記憶體流位置與讀寫

[probes/24-stream.xtal](../probes/24-stream.xtal)

```xtal
s:MemoryStream();s.put_u8(23);s.seek(0);println(s.get_u8());
```

預期 stdout（依序）：`23`。stderr 必須空白。

## 25-optional：可選方法缺席返回 undefined

[probes/25-optional.xtal](../probes/25-optional.xtal)

```xtal
class C{} c:C(); println(c.?missing()===undefined);
```

預期 stdout（依序）：`true`。stderr 必須空白。

## 26-member-missing：覆寫方法與身分

[probes/26-member-missing.xtal](../probes/26-member-missing.xtal)

```xtal
class A{ v{return 1;} } class B(A){v{return 2;}} println(B().v);println(B() is A);println(B::v===A::v);
```

預期 stdout（依序）：`2 ↵ true ↵ false`。stderr 必須空白。

## 27-nested-tail：末項已是 Values 時拆出部分尾項

[probes/27-nested-tail.xtal](../probes/27-nested-tail.xtal)

```xtal
f: fun(){return 3, (5,7,11);} a,b,c: f();println(a);println(b);println(c is Values);println(c[0]);println(c[1]);
```

預期 stdout（依序）：`3 ↵ 5 ↵ true ↵ 7 ↵ 11`。stderr 必須空白。

## 28-absent-thread：反例：預設無 Thread 註冊

[probes/28-absent-thread.xtal](../probes/28-absent-thread.xtal)

```xtal
Thread();
```

預期 stdout（依序）：空。stderr 必須包含 `XRE1021`，這是一個預期診斷案例。

## 29-read-module：實際 auto-load 本地模組及快取

[probes/29-read-module.xtal](../probes/29-read-module.xtal)

```xtal
lib.append_load_path("."); a:lib::wikimodule; b:lib::wikimodule; println(a===b);println(a[0]);
```

預期 stdout（依序）：`true ↵ 34`。stderr 必須空白。

## 30-endian：大端 16-bit 值的 byte 順序

[probes/30-endian.xtal](../probes/30-endian.xtal)

```xtal
m:MemoryStream();m.put_u16be(0x1234);m.seek(0);println(m.get_u8());println(m.get_u8());
```

預期 stdout（依序）：`18 ↵ 52`。stderr 必須空白。

## 31-serializer：序列化保留自指結構

[probes/31-serializer.xtal](../probes/31-serializer.xtal)

```xtal
m:MemoryStream();a:[4,8];a.push_back(a);m.serialize(a);m.seek(0);b:m.deserialize;println(b[2]===b);println(b[1]);
```

預期 stdout（依序）：`true ↵ 8`。stderr 必須空白。

## 32-lambda：Lambda 展開與合包引數

[probes/32-lambda.xtal](../probes/32-lambda.xtal)

```xtal
l:|a,b| a+b;println(l((5,6)));v:|a| a;println(v(3,9) is Values);
```

預期 stdout（依序）：`11 ↵ true`。stderr 必須空白。

## 33-indexerror：反例：越界 Array 的實際診斷類型和編號

[probes/33-indexerror.xtal](../probes/33-indexerror.xtal)

```xtal
a:[3];a[5];
```

預期 stdout（依序）：空。stderr 必須包含 `XRE1020`，這是一個預期診斷案例。

## 34-fun-this：fun 持有原來的 this

[probes/34-fun-this.xtal](../probes/34-fun-this.xtal)

```xtal
class Counter{ + _n:11; cb{ return fun{ return this.n; } } } c:Counter(); f:c.cb;println(f());
```

預期 stdout（依序）：`11`。stderr 必須空白。

## 35-shortcircuit：短路不呼叫有副作用的右側

[probes/35-shortcircuit.xtal](../probes/35-shortcircuit.xtal)

```xtal
i:0;f:fun(){i++;return "seen";} println(0 || f()); println(false && f()); println(i);
```

預期 stdout（依序）：`0 ↵ false ↵ 0`。stderr 必須空白。

## 36-varargs：餘參包命名與位置，跨函式轉傳

[probes/36-varargs.xtal](../probes/36-varargs.xtal)

```xtal
f:fun(...xs){return xs[0],xs["named"]; } g:fun(...ys){return f(...ys);}a,b:g(9,named:4);println(a);println(b);
```

預期 stdout（依序）：`9 ↵ 4`。stderr 必須空白。

## 37-case-key：相同主名依次鍵選不同方法

[probes/37-case-key.xtal](../probes/37-case-key.xtal)

```xtal
class Labels{ read#"a"{return 8;} read#"b"{return 13;} } k:"b";o:Labels();println(o.read#"a");println(o.read#k);
```

預期 stdout（依序）：`8 ↵ 13`。stderr 必須空白。



[回到首頁](README.md)
