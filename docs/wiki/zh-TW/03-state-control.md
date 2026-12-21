# 型別、名稱解析與流程控制

[English](../03-state-control.md) · [日本語](../ja/03-state-control.md) · **繁體中文**

### 名稱不是值本身
`x: 7` 在這個作用域定義名字，`x = 9` 改既有值。型別在物件／值上，名稱沒有靜態宣告；`x: null` 不是未定義名稱。probe 03 在內層 `x: x` 首先以外層 7 初始化新的局部值，內層加二輸出 9，回到外層仍為 7；閉包內 `x += 1` 此時改到捕獲的外層，連印兩個 8。作者另有 `x: fun x` 的遞迴自指測項，不可將所有同名右側一律按數字例機械代換。[test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` 是無對象；`undefined` 代表缺值（例如多返少配、可選成員不存在）；`false` 是布林值。三者都為假，辨身使用 `===`。`0`、`""` 為真，見 probe 04。r483 內建 `Int` 在註冊時繼承 `Float`，所以 probe 06 的 `4 is Float` 和 `4 is Int` 都是真，並不表示 4 的物理儲存方式變成浮點。兩個新陣列內容相同時在探針中 `==` 真、`===` 假；別將值比較當物件共用證明。[src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

未找到的局部參考和回傳 `undefined` 是不同事件：例如本組態 `Thread();` 會報 XRE1021，不會安靜得到空值。查找層次請區分詞法局部、當前檔案的 `filelocal`、該物件繼承的 builtin，以及顯式 `lib::name`。`callee` 是正在執行的可呼叫物件，`this` 是接收者或捕獲的上下文，不是同義詞。

### 分支與多路選擇
`if(cond){…}else{…}`，需要表達式時用 `cond ? a:b`。`switch(v){case(2,4){…}default{…}}` 中的 case 是自帶區塊、可以列多值，並非 C 的 fall-through 標籤。作者說明 case 比較以 `===`；probe 18 用單值 2 走 hit、3 走 miss，並未遍歷所有可比較型別。switch 中的 break 不能當 C-style 的離開 case，若在外層迴圈內則會影響外層。[doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### 迴圈的正常與提早結束
|形式|行為|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|一般計數／條件式；假值或 break 終止。|
|`items{…}`、`items.each{ \|x\| … }`|使用迭代協定；沒有顯式參數時用 `it`。這是式後的語言區塊，不一定是傳入匿名函式。|
|`else`（接迴圈）|條件從未為真才執行；不要當成「沒有 break」。|
|`nobreak`|未因 break 離開時執行，包括零次迭代；與迴圈 else 只可選一種。|
|`outer: for(…){…}`|`break outer` / `continue outer` 可跨出或繼續指定外層。|
probe 12 的兩個空迴圈分別印 empty、normal，另一個主體立即 break，沒有印 bad。`first_step` 在作者文檔是第一輪為真的迴圈記號；做格式分隔前應依需求實測。[doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**診斷例：** 寫成 `if(index){…}` 並不能篩掉索引 0；寫成 `if(map[k])` 也無法區分該鍵缺失與明確裝入 false。若預設缺值確為 undefined，可先與 `undefined` 作身分比較；Map 的 default_value 可更改，見集合章。


[回到首頁](README.md)
