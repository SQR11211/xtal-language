# 型別、名稱解析與流程控制

[English](../03-state-control.md) · [日本語](../ja/03-state-control.md) · **繁體中文**

### 名稱不是值本身
名稱就像貼在值上的標籤。`x: 7` 在目前「作用域」內建立名稱，也就是讓這段程式能找到這個名稱；`x = 9` 則更新已存在的名稱。型別屬於值，定義時不會把名稱綁死在某一種型別。值是 `null`，也不代表名稱不存在。探針 03 中，內層的 `x: x` 以外層的 `7` 初始化，加二後印出 `9`，但外層沒變。後來，能繼續使用周圍變數的函式（閉包）把外層的 `x` 加一，內外都看到 `8`。原作者另有 `x: fun x` 的遞迴測試，別把數值初始化的結果解讀成單純的文字代換。 [test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` 表示沒有物件，`undefined` 可以表示缺少結果或選用成員，`false` 是布林值。三者在條件裡都算假，但能用 `===` 區別。探針 04 顯示，零與空字串反而算真。由於 `Int` 註冊為 `Float` 的子類別，探針 06 中 `4 is Float` 和 `4 is Int` 都成立；這不表示整數改成用浮點表示法儲存。分開建立的兩個陣列也可能內容相等，但不是同一個物件。 [src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) · [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

找不到名稱，和呼叫成功但傳回 `undefined`，是兩回事。像是預設配置下的 `Thread();` 會報 `XRE1021`。遇到這種問題，可先確認要找的是作用域中的區域名稱、這個檔案的 `filelocal`、從外層繼承的內建名稱，還是必須用 `lib::name` 指定的成員。`callee` 指目前正在呼叫的東西；`this` 則指接收呼叫的物件，或先前保留的執行環境。

### 分支與多路選擇
要選擇執行哪個區塊，用 `if(cond){…}else{…}`；要讓選擇本身傳回一個值，用 `cond ? a:b`。`switch` 裡的 `case(2,4){…}` 有自己的區塊，可比對任一候選值，不會像 C 的標籤一樣一路執行到下一個 case。手冊指定使用 `===` 比對。探針 18 中，2 對應 `hit`、3 對應 `miss`，但這不涵蓋所有型別。case 結束不必加 `break`；寫了反而可能跳出外層迴圈。 [doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) · [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### 迴圈的正常與提早結束
|形式|行為|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|一般計數／條件式；假值或 break 終止。|
|`items{…}`、`items.each{ \|x\| … }`|使用迭代協定；沒有顯式參數時用 `it`。這是式後的語言區塊，不一定是傳入匿名函式。|
|`else`（接迴圈）|條件從未為真才執行；不要當成「沒有 break」。|
|`nobreak`|未因 break 離開時執行，包括零次迭代；與迴圈 else 只可選一種。|
|`outer: for(…){…}`|`break outer` / `continue outer` 可跨出或繼續指定外層。|
探針 12 可以看出兩者的差別：空迴圈的 `else` 印出 `empty`，另一個空迴圈的 `nobreak` 印出 `normal`。第三個迴圈一進去就跳出，所以沒有印出 `bad`。手冊說 `first_step` 只在第一次迭代為真；如果要靠它插入分隔符號或排版，最好單獨測試自己的迴圈。 [doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) · [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) · [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**常見誤判：** `if(index)` 不會排除 `0`。此外，`if(map[k])` 分不出鍵不存在，還是該鍵真的存了 `false`。如果缺鍵的預設值是 `undefined`，就與它比較；Map 可修改這個預設值，所以先確認再用。


[回到首頁](README.md)
