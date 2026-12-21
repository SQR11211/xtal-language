# 完整示範：多重回傳不是 Array

[English](../05-values.md) · [日本語](../ja/05-values.md) · **繁體中文**

函式可以傳回不只一個值。下面的例子回傳四個，但呼叫端只有 `a` 和 `b` 兩個變數接收。Xtal 把 `5` 放進 `a`，剩下的值打包成一個 `Values` 物件，放進 `b`。反過來，回傳值不夠時，可以展開尾端的 `Values`，或用 `undefined` 補足，而不是 `null`。r483 由虛擬機器中的 `VMachine::adjust_values3` 處理這些調整。 [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) · [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

這是把探針 01 拆成幾行來看。它不靠印出的括號猜型別，而是用 `is Values` 直接檢查，再讀 `size` 與兩個索引。`Values` 繼承 `Iterator`，可以拿來迭代，也有自己的數量、索引、相等比較和字串轉換功能，但不能因此把它當成可調整大小的 `Array`。 [src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|來源與目的|r483 的動作|證據|
|---|---|---|
|數目相同|不調整；並行賦值可交換兩格，不需要 tmp|探針 02；作者 swap。|
|來源多、目的少且非 0|前幾格保留；尾格收其餘值。最後來源若已是 Values，VM 可接到這條尾鏈|探針 01、27；VM L435 起。|
|來源少、尾端非 Values|目的尾巴以 undefined 補上；不是 false 或 null|探針 02。|
|來源少、尾端是 Values|試著把尾鏈的頭依序拆進多出的目的格；餘下仍可保留 Values；鏈盡後再補 undefined|探針 27；VM L455 起。|
|目的 0|這個調整函式直接返回，不代表來源函式不執行|VM L419 起，原碼。|
|來源 0、目的非 0|VM 將目的槽填成 undefined；避免自行推導「所有無 return 的語法」必然走同一分支|VM L424 起，原碼。|

探針 27 用 `a,b,c` 接收 `3,(5,7,11)`，三個變數依序收到 `3`、`5`、以及裝有 `7` 和 `11` 的 `Values`。Xtal 只針對**最後一個**回傳值調整尾端，不會把所有巢狀容器展平。留意三種相近寫法：`[a,b]` 建立容器，`(a,b)` 表示多值，而 `f(...args)` 是展開並轉傳引數。

### 歷史差異與測試空白
0.9.9.0 的測試把五個值接到兩個變數，再把尾端和陣列字面值比較。r483 測試改用括號中的多值表示式；探針 01 則直接查是不是 `Values`。只看相等比較，不能判斷舊版實際用了什麼型別。舊 VM 的 `adjust_result` 會建立 `MultiValue`，它的 C++ 類別繼承 `Array`，是子類別，不是普通的 Array。這是從舊版原始碼確認的，並未執行 0.9.9.0。 [0.9.9.0 原測項](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal) · [0.9.9.0 的 adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) · [舊版類別宣告](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305)

若要重作這段行為，請同時保留函式產生的值序列與呼叫端需要幾格，在兩者對接的地方比對測試。Python 的元組、Lua 的回傳值與 JavaScript 的陣列有助於類比，但都不是 Xtal 的規則。


[回到首頁](README.md)
