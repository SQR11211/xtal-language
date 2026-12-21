# 完整示範：多重回傳不是 Array

[English](../05-values.md) · [日本語](../ja/05-values.md) · **繁體中文**

**核心規則：** 不要把「函式產生幾個值」與「呼叫端要求幾格」視為固定相同的數目。r483 的 `VMachine::adjust_values3` 根據兩者調整結果，必要時展開或組成尾端的 `Values`。傳回更多值不表示多的全丟，少給也不是 null。[src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

這是 probe 01 的逐行等價寫法。不是只從輸出 `(8,13,21)` 猜型別；直接查 `is Values` 和索引。`Values` 被綁定為 Iterator，公開 size、比較、取項及字串化等操作；它沒有因此變成可調整大小的 Array。[src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|來源與目的|r483 的動作|證據|
|---|---|---|
|數目相同|不調整；並行賦值可交換兩格，不需要 tmp|probe 02；作者 swap。|
|來源多、目的少且非 0|前幾格保留；尾格收其餘值。最後來源若已是 Values，VM 可接到這條尾鏈|probe 01、27；VM L435 起。|
|來源少、尾端非 Values|目的尾巴以 undefined 補上；不是 false 或 null|probe 02。|
|來源少、尾端是 Values|試著把尾鏈的頭依序拆進多出的目的格；餘下仍可保留 Values；鏈盡後再補 undefined|probe 27；VM L455 起。|
|目的 0|這個調整函式直接返回，不代表來源函式不執行|VM L419 起，原碼。|
|來源 0、目的非 0|VM 將目的槽填成 undefined；避免自行推導「所有無 return 的語法」必然走同一分支|VM L424 起，原碼。|

probe 27 故意用巢狀尾項：`return 3,(5,7,11)` 給 `a,b,c`。實得 3、5、尾值是 Values 且其兩個元素為 7 和 11。重要的是最後一項的展開規則，不是把所有巢狀容器深度攤平。Array、Arguments、Values 外觀都像「很多東西」，三者不可替代。對照 `[a,b]`、`(a,b)`、`f(...args)`，分別是集合、語言多值、參數轉傳。

### 歷史差異與測試空白
0.9.9.0 的作者測試把五值進兩格的尾端拿去和 **Array 字面值** 比較；r483 作者測試與括號多值比較。本次直接證明 r483 的實際型別。舊版比較測試本身不能證明物件精確型別；進一步核對 [0.9.9.0 的 adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) 和 [舊版類別宣告](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305)，作者建立的是繼承 Array 的 **MultiValue**，不是一般 Array。這一項已追到舊原碼，沒有重跑舊版。[0.9.9.0 原測項](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal)

若在別的語言重作：先保存「結果序列」和「呼叫端需求格數」，在調整的邊界執行本章的五個分支。拿 Python tuple、Lua 多回傳、JS array 當直覺可以，但不能把其中任一種的預設規則直接套進 Xtal。


[回到首頁](README.md)
