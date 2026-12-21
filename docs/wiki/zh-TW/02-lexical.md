# 從字元到表示式：名稱、字面值與運算子

[English](../02-lexical.md) · [日本語](../ja/02-lexical.md) · **繁體中文**

### 名稱、註解、關鍵字
註解有三種寫法：`//` 到行尾、`/* … */` 區塊註解，以及 `#!` 開頭的單行註解。單獨的 `#` 不是註解符號；它也會用在第 06 章介紹的次鍵或 protected 存取標記。名稱可以包含字母、數字和底線，但不能以數字開頭；開頭底線對執行個體欄位另有用途。原作者文件說明，編碼相符時可用日文名稱。某些保留字可出現在 `.` 或 `::` 後當成員名稱，所以 `obj.class` 可用不代表 `class: 3;` 能用來定義變數。 [doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

「保留字」是在分析句型之前，掃描器就會賦予特殊意義的字。r483 的保留字表依序列出 `if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private`。舊手冊把 `current_context` 列為保留字，但 r483 其實把它註冊為內建函式；`debug` 也不在保留字的範圍。掃描器從第一個字串 ID 開始檢查，到結束 ID 之前停止，不含結束 ID 本身。 [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) · [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### 字面值：把值直接寫出來
|寫法|表示|易錯點|
|---|---|---|
|`12`、`0x10`、`0b1010`|這些都是整數。作者也記載了 `1_000` 這樣的數字分隔寫法。|前綴指定進位制，不會把數字變成字串。探針 14 把十六進位和二進位的例子相加，得到 `26`。|
|`3.5`、`2.0e-3`、`255f`|浮點數、科學記號、f/F 後綴|不要把末端的點和成員存取混在一起；避免假設任何平台都有相同位元寬。|
|`"a\nb"`、`%[a[b]c]`|兩種寫法產生的字串都不能原地更改。百分號形式可以巢狀使用成對的分隔符號。|單一字元也是字串。`s ~= t` 不會在原字串的位元組上直接修改。|
|`%f[%(n)d:%(s)s]`|可呼叫格式物件，接受位置或命名值|先建格式，再傳值；探針 14 印出 `2:abc`。`%t` 是 Text 途徑，與字串拼接不同。|
|`[]`、`[:]`|空 Array、空 Map|`(a,b)` 是多值，不是陣列。字面值與後綴轉換如 `iter[]` 也不同。|
來源：[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) · [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)



把三種字面值寫法放在一起試試。下面是探針 14 的三條陳述式。

```xtal
println(0b1010 + 0x10);
println(%f[%(n)d:%(s)s](s:"abc",n:2));
println("ab" ~ "c");
```

依序印出 26、2:abc、abc。進位制、格式化引數及字串串接都有看得見的結果。

### 運算子的三個問題
1. **哪個運算先做？** 呼叫、成員存取、索引和範圍運算會比乘除先結合，乘除又比加減先。位移、比較、位元運算和邏輯運算各有層級。原作者表格解釋優先順序與結合規則，也就是同級運算怎麼分組，但未涵蓋剖析器的所有特殊情況。 [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **空白可能害程式無效嗎？** 會。`10 + 5*6` 和 `10+5*6` 都符合原本的優先順序，但 `10+5 * 6` 看起來像是先做加法。探針 16 遇到這個寫法會報 `XCE1028`，即使結束碼是 0。加上括號能講清楚你想怎麼分組；用其他語言的格式化工具改空白，可能會讓 Xtal 不再接受原本可用的式子。
3. **運算子什麼時候會呼叫方法？** 許多運算子會根據成員與次鍵，找到適用的 `op_*` 方法。不過，同一性與短路運算不走一般的方法呼叫。`==` 比較值、`===` 判斷同一性、`is` 查類別關係，而 `in` 判斷成員是否屬於某個集合或範圍。`~` 放在兩個值之間表示串接，放在單一值前面則有不同用途，取決於該值。`>>` 和 `>>>` 也不是同一種位移。 [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&` 和 `||` 有時會傳回原本的值，不一定是布林值。探針 35 中，因為 `0` 在條件裡算真，`0 || f()` 會傳回 `0`，而 `false && f()` 根本不會呼叫 `f`。`once` 記住的是程式中某個位置的運算結果，不是整個函式的所有呼叫。探針 15 兩次傳回同一個可修改的陣列；透過其中一個參照修改內容時，另一個參照也會跟著看到變更。`once(a)+b` 與 `once (a)+b` 也會因空白而有不同意思。 [doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
