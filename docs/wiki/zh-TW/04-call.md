# 函式、方法、Lambda 與引數契約

[English](../04-call.md) · [日本語](../ja/04-call.md) · **繁體中文**

### 五種相似外形的事
|語法|發生的事|
|---|---|
|`x: f;`|取名字 f 對應物件，不呼叫；普通零參數函式要寫 `f()`。|
|`o.m`|對接收者 o 做零參數方法呼叫；這也說明為何讀 property 可能有副作用。|
|`o::m`|取成員本身，和上列傳送訊息不同；若值可呼叫可接 `(...)`。|
|`f: fun(x) x+1;`|表達式形式自動回傳結果；主體若用大括號則用明確 return 表示要回傳的值。|
|`o.?m()`|找不到方法時回傳 undefined（probe 25）。不是要求所有執行期錯誤都變成 undefined。|
[doc/doc.cpp:546–596](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L596) [doc/doc.cpp:1692–1771](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1771)

### this 取決於如何造出可呼叫物件
`fun` 保留定義處的 this。因此在物件方法內 return 一個 `fun{ return this.n; }`，取出後裸呼叫仍拿到原物件的 n（probe 34=11）。`method` 的接收者由呼叫端提供；寫成 `obj.m()` 是讓 obj 當 this。類別內 `m(x){…}` 是方法的簡寫；`m: fun…` 不是同一種綁定。`fiber` 和 fun 一樣在建立時處理 this，但能保留暫停點。`callee` 自指，應與「呼叫我的對象」區分。[doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744)

### 位置、名稱、預設與轉傳
`fun(x,y:4,z:3) x*100+y*10+z` 接受 `f(1,z:8,y:2)` 返回 128；只給 `f(1)` 得 143（probe 05）。名字對應形參，不依出現的字典排列。`fun(a,...rest)` 把剩餘位置與命名引數保存成 Arguments，`rest[0]` 取第一個餘下位置參數，`rest["named"]` 查命名部分。`f(rest)` 傳一個 Arguments，`f(...rest)` 展開整包（probe 36 實測 9、4）。請勿把「有多個引數」和「一個 Values 型別引數」混作同一種呼叫。[test/test_fun.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fun.xtal) [src/xtal/xtal_bind.cpp:462–496](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L462-L496)

Lambda 的 `|a,b| expr` 以類似多重賦值的方式接參數，跟 fun 對位置／預設／名稱的處理不同。probe 32：`l:|a,b| a+b; l((5,6))` 回傳 11；`v:|a| a; v(3,9) is Values` 為真。作者說明 Lambda 不接受預設與命名參數宣告。文檔有 `5+6` 算例註解與算術不合的舊筆誤，請以可重跑的數值核對，不複製註解當規則。[doc/doc.cpp:645–666](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L645-L666)

### 元件邊界
Xtal 的函式可作為值被儲存、回傳、封裝成 iterator 的轉換器。`|v| v*3` 在 select/map 管線裡可被延後執行；把 callback 註冊到宿主時，單憑名稱不能推斷宿主何時調用、每次傳幾個結果或會不會重入。讀函式要標示「誰提供 this、誰決定需求值個數、生命週期由誰持有」。


[回到首頁](README.md)
