# Array、Map、Set、Range 與 Iterator

[English](../07-collections.md) · [日本語](../ja/07-collections.md) · **繁體中文**

### 用資料形狀而非外表選型別
|型別|適合做什麼|容易出錯的假設|
|---|---|---|
|Array|以位置取值、更改、插入刪除；append、slice、splice、push/pop、clone、join。|`a[i]` 越界在本版預設 CLI 得 `RuntimeError: XRE1020`，不是返回 undefined 或名為 IndexError 的對象（probe 33）。|
|Map|以鍵查資料，pairs/keys/values 各有不同迭代單位；可 clone。|預設缺鍵可得 undefined；default_value 可設。probe 13 改複本不影響原鍵值，不代表 clone 深複製所有子物件。|
|Set|從 Map 繼承，另定義 each 與 to_s，用於集合而非有順序的序列。|不要假設列舉順序、雜湊次序或迭代時修改的結果是規格。|
|Values|裝語言層的多值尾，支援 size、取項等。|不因能迭代就等於可變 Array。|
|Range|表示端點及開閉種類；整數、浮點、字元範圍分別綁定。|知道左右界不代表每種 Range 都提供相同離散 each。|
[src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

`a..b` 雙閉，`a..<b` 左閉右開，`a<..b` 左開右閉，`a<..<b` 雙開。probe 11：1 到 3 雙閉列出 1,2,3，右開是 1,2，雙開剩 2。另一個全域 `range(first,last,step:1)` 是腳本建出的 Fiber，以 `i<last` 判斷；**不是**範圍字面值的同名建構器，也不能照搬 Python 的負步進行為。零或負 step 配 first<last 的寫法不該以「應該會自停」執行。[src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### 看懂一條管線
`[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` 產生 `6:12`（probe 08）。select 選出符合者，map／collect 產生轉換後的值，join 才把結果收集成文字。實作許多組合子用 Fiber 建構，不能因為教學列出中間陣列就假定每一步真的配置陣列。`iter[]` 物化陣列，`iter[:]` 依照鍵值對建立 map；`iter.with_index` 同一步可帶多個值，形參順序最好對照測試，不要照 Python enumerate 猜。[test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### 自訂迭代器的最小契約
作者把 `items{ |v| … }` 解釋為先調 `block_first` 得「下一個狀態、當步值」，狀態為真時執行，對狀態再調 `block_next`；離開時有可選的 `block_break` 收尾。陣列可以直接接受區塊。某些 iterator 對應共享、可消耗的 cursor；要多遍走訪應重新取得 each、重建 Fiber 或明確物化，不能假定「把 iterable 放變數」等於快取。`break`、`return`、例外與空序列各自都是另一條收尾路徑；作者的 try_iter / nested-loop 測覆蓋部分案例。[doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

`Int::times` 是回傳 Fiber 的方法。4.times 依序產生 0、1、2、3，數值和為 6，並非直接呼叫 callback 四次回傳「4」。如要把結果和呈現動畫對比，先測它輸出的數列，再測誰在何時消費它。[src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
