# 從字元到表達式：名稱、字面值與運算子

[English](../02-lexical.md) · [日本語](../ja/02-lexical.md) · **繁體中文**

### 名稱、註解、關鍵字
`//` 到行尾、`/* … */`、`#!` 行註解。單獨 `#` **不是**萬用註解符號；它也用於次鍵或 protected 簡寫。名稱可用字母、數字、底線，但不能以數字開頭；底線開頭有類別實例欄位的特殊語義。作者說明支援所選文字編碼下的日文名稱。`.／::` 後可把關鍵字作為成員名；不要因為 `obj.class` 合法就寫 `class: 3;`。[doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

以 r483 詞法表為準：`if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private`。`current_context` 出現在舊說明的保留字名單，但 r483 實作把它註冊成 builtin 函式；`debug` 不在這段關鍵字範圍內。實作的掃描器用半開區間遍歷字串 ID。[src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### 字面值
|寫法|表示|易錯點|
|---|---|---|
|`12`、`0x10`、`0b1010`|整數；作者說明允許 `1_000` 分隔數字|前綴是底數，不是字串；探針 14 的十六加二進數結果為 26。|
|`3.5`、`2.0e-3`、`255f`|浮點數、科學記號、f/F 後綴|不要把末端的點和成員存取混在一起；避免假設任何平台都有相同位元寬。|
|`"a\nb"`、`%[a[b]c]`|不可變字串、可巢狀的配對分隔符|單字元也用字串。`s ~= t` 不是原地改掉字串位元組。|
|`%f[%(n)d:%(s)s]`|可呼叫格式物件，接受位置或命名值|先建格式，再傳值；probe 14 印出 `2:abc`。`%t` 是 Text 途徑，與字串拼接不同。|
|`[]`、`[:]`|空 Array、空 Map|`(a,b)` 是多值，不是陣列。字面量與後綴轉換如 `iter[]` 也不同。|
[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)

### 運算子的三個問題
1. **先綁哪一邊？** 呼叫、成員、索引、範圍等高於乘除；乘除高於加減；位移、比較、位元、邏輯等再分層。作者表以優先等級/結合性列出。它不是涵蓋解析器所有特例的形式文法。[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **空格會不會改變合法性？** 會。`10 + 5*6` 與 `10+5*6` 符合優先序；`10+5 * 6` 暗示加比乘先，probe 16 直接得到 `XCE1028`，儘管程序結束碼是零。運算混雜先加括號，不要用已習慣的格式化器機械改寫。
3. **可否多型分派？** `==` 表示比較，`===` 表示同一；`is` 做類別關係，`in` 查所屬。`~` 中綴是串接，前綴對不同對象則有不同含義；`>>`、`>>>` 不要混淆。許多運算能透過 `op_*` 和次鍵分派，短路及同一性則不能按一般方法理解。[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&`、`||` 回傳運算元而不必是布林；probe 35 的 `0 || f()` 回傳 0，因為 r483 的 0 為真，`false && f()` 不執行 f。`once` 保存該表達式第一次計算結果，不是全程禁止某函式再次呼叫；probe 15 同一位置兩次回傳同一個可變陣列，第一次參照可見第二次寫入。`once(a)+b` 與 `once (a)+b` 的語法範圍也可能不同。[doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
