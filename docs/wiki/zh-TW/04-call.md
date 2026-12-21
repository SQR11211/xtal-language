# 函式、方法、Lambda 與引數契約

[English](../04-call.md) · [日本語](../ja/04-call.md) · **繁體中文**

### 分辨取出值與執行呼叫
|語法|發生的事|
|---|---|
|`x: f;`|替函式加一個新名稱，但不執行它。要呼叫不依附於物件、也不需要引數的函式，寫 `f()`。|
|`o.m`|對 `o` 送出一個不帶引數的呼叫。就算寫起來只像是在讀屬性，方法內部仍可能改變狀態。|
|`o::m`|取成員本身，和上列傳送訊息不同；若值可呼叫可接 `(...)`。|
|`f: fun(x) x+1;`|表達式形式自動回傳結果；主體若用大括號則用明確 return 表示要回傳的值。|
|`o.?m()`|方法不存在時會得到 `undefined`（探針 25）。但如果方法存在、執行時丟出例外，這個寫法不會把錯誤吞掉。|
來源：[doc/doc.cpp:546–596](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L596) · [doc/doc.cpp:1692–1771](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1771)

### this 取決於如何造出可呼叫物件
`this` 指這次呼叫正在處理的物件。`fun` 會保留定義時的 `this`；如果方法傳回 `fun{ return this.n; }`，之後即使不加物件前綴直接呼叫，還是會讀到原物件的 `n`。探針 34 的結果是 `11`。`method` 則在呼叫時取得接收者，例如 `obj.m()` 就以 `obj` 為接收者。類別內的 `m(x){…}` 是方法的簡寫，不等同 `m: fun…` 的綁定方式。Fiber 像 `fun` 一樣擷取 `this`，但執行中可以暫停。`callee` 指被呼叫的東西，不是發出呼叫的那端。 [doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744)

### 位置、名稱、預設與轉傳
「引數」是呼叫時送進去的值，「參數」是函式定義中接住這些值的名稱。以 `f: fun(x,y:4,z:3) x*100+y*10+z` 為例，`f(1,z:8,y:2)` 會傳回 `128`，因為具名引數按名稱配對，不看排列順序。`f(1)` 採用預設值，得到 `143`（探針 05）。`fun(a,...rest)` 會把剩下的位置引數與具名引數收進 `Arguments` 物件。`rest[0]` 和 `rest["named"]` 讀取不同部分。`f(rest)` 傳入一個物件，`f(...rest)` 則展開成多個引數（探針 36 印出 `9`、`4`）。一串引數不能一概換成一個 `Values` 引數。 [test/test_fun.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fun.xtal) · [src/xtal/xtal_bind.cpp:462–496](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L462-L496)

Lambda 是沒有名稱的小函式，這裡寫作 `|a,b| expr`。它按照類似多重賦值的規則接收值，不用 `fun` 的預設值與具名參數配對。探針 32 把 `(5,6)` 傳給 `l`，得到 `11`；若 `v:|a| a`，那麼 `v(3,9) is Values` 為真。手冊說 Lambda 不能宣告預設值或關鍵字參數。某處舊註解和 `5+6` 的結果不符，遇到這種情況要以實際執行為準。 [doc/doc.cpp:645–666](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L645-L666)

### 元件邊界
函式本身也是個值，可以存下來、傳回去，或交給迭代器逐一處理元素。把 `select` 和 `map` 接起來時，`|v| v*3` 可能要等到有人取結果才真正執行。把函式交給宿主之後再呼叫，就是回呼；光從名字看不出什麼時候會執行、需要幾個結果，或能不能再進入同一段處理。追呼叫時，先確認誰提供 `this`、誰要求結果、誰負責保留這個函式。


[回到首頁](README.md)
