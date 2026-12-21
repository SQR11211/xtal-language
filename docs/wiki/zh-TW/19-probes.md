# 逐例讀寫：輸入、預測、反例與輸出

[English](../19-probes.md) · [日本語](../ja/19-probes.md) · **繁體中文**

探針是一支可以獨立執行的短腳本。`verify.py` 會為每支腳本開新行程，再比對本章寫下的預期結果。例子常保留成原本的一行，避免排版時改掉有意義的空白。下方是執行前就能核對的預期值，實際跑過的結果另存於紀錄檔。 [探針結果](../evidence/probe-results.txt)

* `↵` 代表在那裡換行，不是程式真的印出這個符號。一般案例要求結束碼 0。作者的命令列工具遇到刻意觸發的錯誤也可能回傳 0，所以要檢查指定的錯誤訊息。

## 探針 01-values：多餘返回值被包為 Values，不是丟棄

[probes/01-values.xtal](../probes/01-values.xtal)

```xtal
f: fun(){return 5,8,13,21;} a,b: f(); println(a); println(b is Values); println(b.size); println(b[0]); println(b[2]);
```

標準輸出應依序印出：`5 ↵ true ↵ 3 ↵ 8 ↵ 21`。標準錯誤應為空。

## 探針 02-short：短缺格是 undefined；對調沒有覆蓋另一個來源

[probes/02-short.xtal](../probes/02-short.xtal)

```xtal
a,b,c: 2,4; println(c===undefined); println(c===null); a,b=b,a; println(a); println(b);
```

標準輸出應依序印出：`true ↵ false ↵ 4 ↵ 2`。標準錯誤應為空。

## 探針 03-scope：同名遮蔽、閉包改到外部名稱

[probes/03-scope.xtal](../probes/03-scope.xtal)

```xtal
x: 7; { x: x; x += 2; println(x); } println(x); f: fun(){x+=1;return x;} println(f());println(x);
```

標準輸出應依序印出：`9 ↵ 7 ↵ 8 ↵ 8`。標準錯誤應為空。

## 探針 04-truth：真值規則含 0 與空字串

[probes/04-truth.xtal](../probes/04-truth.xtal)

```xtal
println(0 ? 1:2); println("" ? 1:2); println(null ? 1:2); println(undefined ? 1:2); println(false ? 1:2);
```

標準輸出應依序印出：`1 ↵ 1 ↵ 2 ↵ 2 ↵ 2`。標準錯誤應為空。

## 探針 05-kwargs：引數名重排與預設值

[probes/05-kwargs.xtal](../probes/05-kwargs.xtal)

```xtal
f: fun(x,y:4,z:3) x*100+y*10+z; println(f(1,z:8,y:2)); println(f(1));
```

標準輸出應依序印出：`128 ↵ 143`。標準錯誤應為空。

## 探針 06-types：型別繼承、陣列相等與身分

[probes/06-types.xtal](../probes/06-types.xtal)

```xtal
println(4 is Float);println(4 is Int);println([1,2]==[1,2]);println([1,2]===[1,2]);
```

標準輸出應依序印出：`true ↵ true ↵ true ↵ false`。標準錯誤應為空。

## 探針 07-members：存取器與零參數方法

[probes/07-members.xtal](../probes/07-members.xtal)

```xtal
class Meter{ + _n; twice{ return _n*2; } } m: Meter(); m.n = 6; println(m.twice); println(m.n);
```

標準輸出應依序印出：`12 ↵ 6`。標準錯誤應為空。

## 探針 08-iterator：惰性 select/map 與 times 消費

[probes/08-iterator.xtal](../probes/08-iterator.xtal)

```xtal
println([2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")); s:0;4.times{ s+=it; }println(s);
```

標準輸出應依序印出：`6:12 ↵ 6`。標準錯誤應為空。

## 探針 09-fiber：Fiber 雙向 yield 與 alive

[probes/09-fiber.xtal](../probes/09-fiber.xtal)

```xtal
f: fiber(x){ y: yield x+1; yield y*2; } println(f(4)); println(f(7)); println(f.is_alive); f(); println(f.is_alive);
```

標準輸出應依序印出：`5 ↵ 14 ↵ true ↵ false`。標準錯誤應為空。

## 探針 10-finally：內 finally 在外 catch 前

[probes/10-finally.xtal](../probes/10-finally.xtal)

```xtal
s:""; try{try{throw "x";} finally{s~="F";}}catch(e){s~="C";}println(s);
```

標準輸出應依序印出：`FC`。標準錯誤應為空。

## 探針 11-ranges：三種端點組合

[probes/11-ranges.xtal](../probes/11-ranges.xtal)

```xtal
println((1..3)[].join(",")); println((1..<3)[].join(","));println((1<..<3)[].join(","));
```

標準輸出應依序印出：`1,2,3 ↵ 1,2 ↵ 2`。標準錯誤應為空。

## 探針 12-nobreak：空迴圈 else / nobreak；break 抑制 nobreak

[probes/12-nobreak.xtal](../probes/12-nobreak.xtal)

```xtal
for(i:0; i<0; ++i){}else{println("empty");} for(j:0; j<0; ++j){}nobreak{println("normal");} for(k:0; k<2; ++k){break;}nobreak{println("bad");}
```

標準輸出應依序印出：`empty ↵ normal`。標準錯誤應為空。

## 探針 13-map：Map clone 與缺鍵值

[probes/13-map.xtal](../probes/13-map.xtal)

```xtal
m: ["x":8]; n:m.clone; n["x"]=13;println(m["x"]);println(n["x"]);println(m["missing"]===undefined);
```

標準輸出應依序印出：`8 ↵ 13 ↵ true`。標準錯誤應為空。

## 探針 14-text：數字字面值、命名格式及串接

[probes/14-text.xtal](../probes/14-text.xtal)

```xtal
println(0b1010 + 0x10); println(%f[%(n)d:%(s)s](s:"abc",n:2)); println("ab" ~ "c");
```

標準輸出應依序印出：`26 ↵ 2:abc ↵ abc`。標準錯誤應為空。

## 探針 15-once：once 保存同一個可變物件

[probes/15-once.xtal](../probes/15-once.xtal)

```xtal
f: fun(){return once [1];} x:f();y:f();println(x===y); y[0]=9;println(x[0]);
```

標準輸出應依序印出：`true ↵ 9`。標準錯誤應為空。

## 探針 16-space：反例：空格與優先序矛盾

[probes/16-space.xtal](../probes/16-space.xtal)

```xtal
println(10+5 * 6);
```

預期沒有標準輸出。標準錯誤應包含 `XCE1028`，這是一個預期診斷案例。

## 探針 17-route：反例：C++ 類別概念不保證有腳本名字 Method

[probes/17-route.xtal](../probes/17-route.xtal)

```xtal
class A{ v{ return 1; } } class B(A){v{return 2;} } println(B().v);println(B() is A); println(B::v is Method);
```

標準輸出應依序印出：`2 ↵ true`。標準錯誤應包含 `XRE1021`，這是一個預期診斷案例。

## 探針 18-switch：switch 多選一與 default

[probes/18-switch.xtal](../probes/18-switch.xtal)

```xtal
f:fun(x){switch(x){case(2,4){return "hit";} default{return "miss";}}}println(f(2));println(f(3));
```

標準輸出應依序印出：`hit ↵ miss`。標準錯誤應為空。

## 探針 19-shift：位移、位元 XOR 與 0 的真值

[probes/19-shift.xtal](../probes/19-shift.xtal)

```xtal
println(16>>2);println(2<<3);println(3^1);println(!0);
```

標準輸出應依序印出：`4 ↵ 16 ↵ 2 ↵ false`。標準錯誤應為空。

## 探針 20-module：顯式註冊 lib 成員

[probes/20-module.xtal](../probes/20-module.xtal)

```xtal
lib::WikiCounter: 31;println(lib::WikiCounter);
```

標準輸出應依序印出：`31`。標準錯誤應為空。

## 探針 21-arguments：位置餘參按索引取值

[probes/21-arguments.xtal](../probes/21-arguments.xtal)

```xtal
f:fun(x,...rest){return rest[0],rest[1];}a,b:f(1,8,9);println(a);println(b);
```

標準輸出應依序印出：`8 ↵ 9`。標準錯誤應為空。

## 探針 22-defaults：預設形參及明確覆蓋

[probes/22-defaults.xtal](../probes/22-defaults.xtal)

```xtal
f:fun(a,b:4){return b;}println(f(9));println(f(9,7));
```

標準輸出應依序印出：`4 ↵ 7`。標準錯誤應為空。

## 探針 23-xpeg：XPEG 完整匹配的正反輸入

[probes/23-xpeg.xtal](../probes/23-xpeg.xtal)

```xtal
p: xpeg::bos >> "abc" >> xpeg::eos; println("abc".match(p) ? 1:0);println("abcd".match(p) ? 1:0);
```

標準輸出應依序印出：`1 ↵ 0`。標準錯誤應為空。

## 探針 24-stream：記憶體流位置與讀寫

[probes/24-stream.xtal](../probes/24-stream.xtal)

```xtal
s:MemoryStream();s.put_u8(23);s.seek(0);println(s.get_u8());
```

標準輸出應依序印出：`23`。標準錯誤應為空。

## 探針 25-optional：可選方法缺席返回 undefined

[probes/25-optional.xtal](../probes/25-optional.xtal)

```xtal
class C{} c:C(); println(c.?missing()===undefined);
```

標準輸出應依序印出：`true`。標準錯誤應為空。

## 探針 26-member-missing：覆寫方法與身分

[probes/26-member-missing.xtal](../probes/26-member-missing.xtal)

```xtal
class A{ v{return 1;} } class B(A){v{return 2;}} println(B().v);println(B() is A);println(B::v===A::v);
```

標準輸出應依序印出：`2 ↵ true ↵ false`。標準錯誤應為空。

## 探針 27-nested-tail：末項已是 Values 時拆出部分尾項

[probes/27-nested-tail.xtal](../probes/27-nested-tail.xtal)

```xtal
f: fun(){return 3, (5,7,11);} a,b,c: f();println(a);println(b);println(c is Values);println(c[0]);println(c[1]);
```

標準輸出應依序印出：`3 ↵ 5 ↵ true ↵ 7 ↵ 11`。標準錯誤應為空。

## 探針 28-absent-thread：反例：預設無 Thread 註冊

[probes/28-absent-thread.xtal](../probes/28-absent-thread.xtal)

```xtal
Thread();
```

預期沒有標準輸出。標準錯誤應包含 `XRE1021`，這是一個預期診斷案例。

## 探針 29-read-module：實際 auto-load 本地模組及快取

[probes/29-read-module.xtal](../probes/29-read-module.xtal)

```xtal
lib.append_load_path("."); a:lib::wikimodule; b:lib::wikimodule; println(a===b);println(a[0]);
```

標準輸出應依序印出：`true ↵ 34`。標準錯誤應為空。

## 探針 30-endian：大端 16-bit 值的 byte 順序

[probes/30-endian.xtal](../probes/30-endian.xtal)

```xtal
m:MemoryStream();m.put_u16be(0x1234);m.seek(0);println(m.get_u8());println(m.get_u8());
```

標準輸出應依序印出：`18 ↵ 52`。標準錯誤應為空。

## 探針 31-serializer：序列化保留自指結構

[probes/31-serializer.xtal](../probes/31-serializer.xtal)

```xtal
m:MemoryStream();a:[4,8];a.push_back(a);m.serialize(a);m.seek(0);b:m.deserialize;println(b[2]===b);println(b[1]);
```

標準輸出應依序印出：`true ↵ 8`。標準錯誤應為空。

## 探針 32-lambda：Lambda 展開與合包引數

[probes/32-lambda.xtal](../probes/32-lambda.xtal)

```xtal
l:|a,b| a+b;println(l((5,6)));v:|a| a;println(v(3,9) is Values);
```

標準輸出應依序印出：`11 ↵ true`。標準錯誤應為空。

## 探針 33-indexerror：反例：越界 Array 的實際診斷類型和編號

[probes/33-indexerror.xtal](../probes/33-indexerror.xtal)

```xtal
a:[3];a[5];
```

預期沒有標準輸出。標準錯誤應包含 `XRE1020`，這是一個預期診斷案例。

## 探針 34-fun-this：fun 持有原來的 this

[probes/34-fun-this.xtal](../probes/34-fun-this.xtal)

```xtal
class Counter{ + _n:11; cb{ return fun{ return this.n; } } } c:Counter(); f:c.cb;println(f());
```

標準輸出應依序印出：`11`。標準錯誤應為空。

## 探針 35-shortcircuit：短路不呼叫有副作用的右側

[probes/35-shortcircuit.xtal](../probes/35-shortcircuit.xtal)

```xtal
i:0;f:fun(){i++;return "seen";} println(0 || f()); println(false && f()); println(i);
```

標準輸出應依序印出：`0 ↵ false ↵ 0`。標準錯誤應為空。

## 探針 36-varargs：餘參包命名與位置，跨函式轉傳

[probes/36-varargs.xtal](../probes/36-varargs.xtal)

```xtal
f:fun(...xs){return xs[0],xs["named"]; } g:fun(...ys){return f(...ys);}a,b:g(9,named:4);println(a);println(b);
```

標準輸出應依序印出：`9 ↵ 4`。標準錯誤應為空。

## 探針 37-case-key：相同主名依次鍵選不同方法

[probes/37-case-key.xtal](../probes/37-case-key.xtal)

```xtal
class Labels{ read#"a"{return 8;} read#"b"{return 13;} } k:"b";o:Labels();println(o.read#"a");println(o.read#k);
```

標準輸出應依序印出：`8 ↵ 13`。標準錯誤應為空。



[回到首頁](README.md)
