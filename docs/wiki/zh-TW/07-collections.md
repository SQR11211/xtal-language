# Array、Map、Set、Range 與 Iterator

[English](../07-collections.md) · [日本語](../ja/07-collections.md) · **繁體中文**

### 按照你要怎麼取值選容器
|型別|適合做什麼|容易出錯的假設|
|---|---|---|
|Array|陣列按順序存放項目，用索引讀寫，也提供追加、插入、刪除、切片、剪出、push／pop、複製與串接。|探針 33 的越界索引會報 `RuntimeError XRE1020`，不會得到 `undefined` 或名為 `IndexError` 的型別。|
|Map|用鍵查值，可以迭代鍵值配對、鍵或值。`clone` 會複製映射關係。|缺鍵原本會傳回 `undefined`，但可透過 `default_value` 改掉。探針 13 修改的是複製後的映射，不能證明裡面的每個物件也被深層複製。|
|Set|從 Map 繼承，另定義 each 與 to_s，用於集合而非有順序的序列。|不要假設列舉順序、雜湊次序或迭代時修改的結果是規格。|
|Values|裝語言層的多值尾，支援 size、取項等。|不因能迭代就等於可變 Array。|
|Range|表示端點及開閉種類；整數、浮點、字元範圍分別綁定。|知道左右界不代表每種 Range 都提供相同離散 each。|
來源：[src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) · [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

範圍描述一段值，端點要不要算進去由符號決定：`a..b` 包含兩端，`a..<b` 不含右端，`a<..b` 不含左端，`a<..<b` 則兩端都不含。探針 11 中，`1..3` 依序產生 `1,2,3`，排除右端得到 `1,2`，兩端都排除只剩 `2`。全域的 `range(first,last,step:1)` 另有用途：它建立一個在 `i<last` 時繼續執行的 Fiber。這不是範圍字面值，也不是支援負步長的 Python range。當 `first<last` 時，不要期待步長為零或負數就會自動停下。 [src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### 看懂一條管線
管線就是把幾項小處理接起來。`[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` 先濾掉奇數，把剩下的數乘三，再串成字串 `6:12`（探針 08）。`map` 也叫 `collect`。許多這類方法會傳回需要時才產生值的 Fiber，所以中間不一定會建立陣列。用 `iter[]` 把結果收成 Array，或用 `iter[:]` 把鍵值配對收成 Map。`with_index` 每個步驟可以給出不只一個值，請用測試確認順序，不要直接套用 Python 的 `enumerate`。 [test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) · [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### 自訂迭代器的最小契約
迭代器像是一個逐筆取值的游標。依手冊對 `items{ |v| … }` 的展開說明，先呼叫 `block_first`，按順序接收兩個結果：第一個是是否繼續的狀態，第二個是元素。狀態算真才執行區塊，接著在該狀態上呼叫 `block_next`；它也是先傳回新的繼續狀態，再傳回下一個元素。若有定義 `block_break`，就能處理提早結束。陣列也接受直接接在後面的區塊。共享的游標會跟著迭代消耗，把它放進變數不等於保存結果。要重頭讀，可重新取得 `each`、重建 Fiber，或先把值收進容器。`break`、`return`、例外與空輸入要分開測；作者的 `try_iter` 和巢狀迴圈已經涵蓋其中幾條路徑。 [doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) · [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

`Int::times` 傳回一個用來提供數列的 Fiber。逐一取出 `4.times` 的值會得到 `0,1,2,3`，加總是 `6`；它不是直接呼叫回呼四次，再給你一個 `4`。如果宿主依賴時間，先確認值的順序，再查由誰、在什麼時間取用這些值。 [src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
