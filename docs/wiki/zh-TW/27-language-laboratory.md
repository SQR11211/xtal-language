# 語言實驗：r483 語法與行為的精確規則

[English](../27-language-laboratory.md) · [日本語](../ja/27-language-laboratory.md) · **繁體中文**

可以先完成[自學課程](23-start-course.md)，或有需要時從這裡查範例。看似合理的規則，有時一支短程式就能推翻。**已實跑**指案例如連結所示，在固定的 r483 建置上跑過；**原始碼佐證**則指出相關實作。**未驗證**的項目沒有對其他版本或配置做保證。

## 自己沒定義的名稱：filelocal、this、callee

不在巢狀區塊或函式內的地方，就是檔案的**最上層**。下例在最上層時，`filelocal` 指向該作用域的物件，`this===filelocal` 為真，也能找到繼承來的 `println`。進到內層區塊時，單寫 `x` 找到新定義的 7，明確寫 `filelocal::x` 則讀到 12。這只是在測最上層；`this` 並非永遠指檔案。在方法中它可能是接收者，函式也可能保留定義當下的 `this`。

[可執行腳本](../course/lab-filelocal.xtal)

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

預期輸出：

```text
true
true
7
12
```

`callee` 指正在執行的可呼叫物件，不是發出呼叫的函式。範例利用**遞迴**算 `5 × 4 × 3 × 2 × 1`，也就是自己呼叫自己，每次把輸入縮小，直到符合停止條件。`fun answer{…}` 省略的是定義的空括號，呼叫仍寫 `answer()`。Lambda 也能用帶明確回傳的區塊。`dofun{…}` 建立函式後立即呼叫。掃描器還保留 `do` 和 `xtal` 等字；詞彙被保留，不代表已經有可以執行的對應陳述式。

[可執行腳本](../course/lab-callable.xtal)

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

預期輸出：

```text
42
30
120
5
```

來源：[src/xtal/xtal_parser.cpp:983–1009](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L983-L1009) · [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [doc/doc.cpp:364–398](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L364-L398)

## 字面值：跳脫、百分號分隔符與翻譯文字

反斜線會開啟**跳脫序列**。r483 的字串讀取器會辨認 `\n`（換行）、`\r`（回到行首）、`\t`（水平定位字元）、`\f`（換頁）、`\b`（退格）、`\\`（反斜線）與 `\"`（引號）。其他情況會保留反斜線和後一個字元。所以 `\v` 的例子印出 `a`、反斜線、`v`、`b` 的字元代碼，不是垂直定位字元。這裡與舊手冊不一致。UTF-8 範例用日文名稱 `あいう` 印出 100，不等於所有編碼與 Unicode 邊界都已測過。帶指數的小數可寫 `5.0e-2`，會印出 0.05。

[可執行腳本](../course/lab-escape-v.xtal)

```xtal
s:"a\vb";
s{ println(it.ascii); }
```

預期輸出：

```text
97
92
118
98
```

[可執行腳本](../course/lab-literal-utf8.xtal)

```xtal
あいう:100;
println(あいう);
println(5.0e-2);
```

預期輸出：

```text
100
0.05
```

`%`、`%f` 或 `%t` 後可以接成對分隔符 `()`、`<>`、`{}` 和 `[]`；裡面可以巢狀使用。同一個符號負責開頭和結尾時，允許的是 ``! ? " & # ' | : ^ + - * / @ $ . = ~ ` ;``，不是任何標點都可以，`%_abc_` 會報 `XCE1017`。普通的 `%[…]` 產生字串，`%f[…]` 也產生字串，不是另一種公開 Format 型別。連普通的 `"%d"` 都可以當格式字串呼叫。`%d%%` 先插入數值，再印出一個百分比符號。

`%t[hello]` 建立的是保存翻譯鍵的 `Text`，不是已翻好的一段字串。例子把 `hello` 對應到 `Hi %(who)s`，呼叫該 Text 並傳入 `who:"Ada"`，得到 `Hi Ada`。翻譯映射換成空表後，同一個 Text 會傳回鍵 `hello`。若希望下次呼叫跟著映射更新，就保留這個物件，不要太早轉成字串。Array 和 Map 字面值也可混用不同型別的值、留尾端逗號；Map 的鍵不一定是字串，第二個測試用數字 `5` 當鍵。

[可執行腳本](../course/lab-format.xtal)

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

預期輸出：

```text
true
7%
7
a[b]c
true
Hi Ada
hello
```

[可執行腳本](../course/lab-initializers.xtal)

```xtal
a:["x",2,3.5,];
m:["one":1,5:"five",];
println(a[0]);
println(a[1]);
println(m[5]);
```

預期輸出：

```text
x
2
five
```

來源：[src/xtal/xtal_parser.cpp:667–723](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L667-L723) · [src/xtal/xtal_parser.cpp:933–970](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L933-L970) · [src/xtal/xtal_codebuilder2.cpp:496–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L496-L505) · [src/xtal/xtal_text.cpp:275–289](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_text.cpp#L275-L289)

## 條件和引數裡可以寫什麼？

`if(v: expr)` 在這個條件的範圍內定義並檢查 `v`。實跑例子中，0 算真；若是 null，`else` 裡也讀得到 `v`。這不會永久在外層新增名稱。舊教材有 `while(v: expr)`，但 r483 不接受。可以先定義變數，在 `while` 檢查，再於本體中恰當的位置更新。`if(x=1)` 也會被拒絕，因為賦值是陳述式，不是比較。條件表示式 `condition ? a:b` 只算選中的一邊；測試故意在另一邊放會印文字的函式，確認它沒被呼叫。

[可執行腳本](../course/lab-if-scope.xtal)

```xtal
if(v:0){ println(v); }
if(v:null){ println(false); }else{ println(v===null); }
```

預期輸出：

```text
0
true
```

[可執行腳本](../course/lab-if-ternary.xtal)

```xtal
fn:fun(){ println("not chosen"); return 1; };
println(true ? 7 : fn());
println(false ? fn() : 8);
```

預期輸出：

```text
7
8
```

`switch` 的 case 檢查同一性，不是只看內容相等。下一個程式的第一個候選建立和 `a` 內容一樣但不同的陣列，不會符合；第二個候選就是同一個物件，所以符合。浮點的 `4.0` 也不會符合整數 `4`。跑完一個 case 不會接著跑下一個；case 裡的 `break` 有可能跳出外層迴圈。另一方面，`f() catch(e) "fallback"` 是表示式，當函式丟出例外時能給替代值。`throw` 本身是陳述式，不能包個括號就當表示式用。

[可執行腳本](../course/lab-switch-identity.xtal)

```xtal
a:[1];
switch(a){ case([1]){ println("equal copy"); } case(a){ println("same object"); }}
switch(4){ case(4.0){ println("float"); } case(4){ println("int"); }}
for(i:0; i<2; ++i){ switch(i){ case(0){ break; }} println("loop body end"); }
println("after loop");
```

預期輸出：

```text
same object
int
after loop
```

[可執行腳本](../course/lab-catch-expression.xtal)

```xtal
f:fun(){ throw "not ready"; };
x:f() catch(e) "fallback";
println(x);
```

預期輸出：

```text
fallback
```

預設引數也有界線。對 `fun(x:4)` 明確傳入 `undefined` 會採用預設值，傳入 `null` 則保留它。位置引數不能一概改成只傳名稱：對 `fun(x,y:4)` 呼叫 `f(x:11)`，這個建置會報 `XRE1006`。可以與第一個引數按位置傳入的成功範例比較。`Arguments` 與展開方式見[第 04 章](04-call.md)。

[可執行腳本](../course/lab-named-default.xtal)

```xtal
f:fun(x:4) x;
println(f(undefined));
println(f(null)===null);
```

預期輸出：

```text
4
true
```

來源：[src/xtal/xtal_parser.cpp:1277–1389](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1277-L1389) · [doc/doc.cpp:1292–1297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1292-L1297) · [doc/doc.cpp:1352–1357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1352-L1357) · [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492)

## 迴圈：什麼情況下能依靠 first_step

可以用 `first_step` 組合輸出，例如第二項開始才插入分隔符號。實測的有條件 `for`、`while` 和 Array 區塊，都是第一圈為真，之後為假。省略條件的 `for` 不同：編譯器只在有條件的路徑產生更新旗標的指令。第一個範例在先跑過其他迴圈後得到 `null`；單獨跑無條件迴圈則得到 `undefined`。這種寫法不能依賴任一值，需要時自行定義並更新旗標。

[可執行腳本](../course/lab-first-step.xtal)

```xtal
for(i:0; i<3; ++i){ println(first_step); }
i:0;
while(i<2){ println(first_step); ++i; }
[3,4]{ println(first_step); }
for(j:0;;++j){ println(first_step); if(j>=1){ break; } }
```

預期輸出：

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

[可執行腳本](../course/lab-first-step-alone.xtal)

```xtal
for(i:0;;++i){
    println(first_step);
    println(first_step===undefined);
    println(first_step===null);
    if(i>=1){ break; }
}
```

預期輸出：

```text
undefined
true
false
undefined
true
false
```

`yield` 也可以不送出任何值。兩個 Fiber 能只交回控制權，不交換資料。這個腳本交替呼叫兩個 Fiber，因此每一行的輸出都能從呼叫順序解釋。它沒有時間單位，也沒開作業系統執行緒。作者的排程範例是宿主設計，並不保證 Xtal 自帶排程器或公平性。

[可執行腳本](../course/lab-fiber-cooperation.xtal)

```xtal
a:fiber{ println("a1"); yield; println("a2"); };
b:fiber{ println("b1"); yield; println("b2"); };
a(); b(); a(); b();
println(a.is_alive);
println(b.is_alive);
```

預期輸出：

```text
a1
b1
a2
b2
false
false
```

來源：[src/xtal/xtal_codebuilder2.cpp:1142–1168](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L1142-L1168) · [doc/doc.cpp:742–842](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L742-L842) · [test/test_fiber.xtal:1–76](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal#L1-L76)

## 更新陳述式，及一個不能使用的運算拼法

前綴 `++i` 與後綴 `i++` 在下例的陳述式位置會更新變數，但不會像 C 一樣在 `println(++i)` 裡產生值。複合賦值測試執行 `+= -= *= /= %= &= |= ^= <<= >>>=`，也測了串接賦值 `~=`。清單刻意沒列 `>>=`：r483 的掃描器會把 `>>` 和 `>>>=` 各自當成一個詞元，卻不會把兩個大於符號和等號合成一個詞元。實測 `>>=` 報 `XCE1001`。一般變數可寫成 `i = i >> count`；遇到屬性或索引，改寫長式子前先檢查接收者與讀取方法會被算幾次。

[可執行腳本](../course/lab-assignment.xtal)

```xtal
i:1;
++i;
println(i);
j:1;
j++;
println(j);
```

預期輸出：

```text
2
2
```

[可執行腳本](../course/lab-compound.xtal)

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

預期輸出：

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

- **試跑負面案例：** [在 if 裡賦值](../course/lab-if-not-assign.xtal)、[在 while 條件內定義](../course/lab-while-no-definition.xtal)、[把遞增寫在表示式](../course/lab-assignment-no-expression.xtal) 報 `XCE1002`；[帶符號右移複合賦值](../course/lab-shift-assignment.xtal) 報 `XCE1001`；[錯誤百分號分隔符](../course/lab-format-bad-delimiter.xtal) 報 `XCE1017`；[缺必要位置引數](../course/lab-named-required.xtal) 報 `XRE1006`。這些案例都沒有標準輸出，這個建置的普通命令列工具結束碼都是 0。

來源：[src/xtal/xtal_parser.cpp:487–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L487-L505) · [src/xtal/xtal_parser.cpp:1435–1561](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1435-L1561) · [doc/doc.cpp:1077–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1077-L1275)

[Wiki 目錄](README.md)
