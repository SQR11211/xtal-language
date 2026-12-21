# Fiber、例外與可重入的控制流

[English](../08-fiber-exception.md) · [日本語](../ja/08-fiber-exception.md) · **繁體中文**

### 暫停函式，並傳值回去

Fiber 會記住停在哪裡，再呼叫就從那裡繼續。請按順序看下方的兩次呼叫：第一次給一般引數，第二次把值送回暫停中的 `yield`。
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5：以 x = 4 開始，送出 x + 1
println(f(7));       // 14：把 7 送回上一個 yield，繼續到下一次暫停
println(f.is_alive); // true：Fiber 只是暫停，還沒跑完
f();                 // 再繼續一次，讓函式跑完
println(f.is_alive); // false
```
這是探針 09 的行為。`yield 5` 把數值 `5` 交給呼叫端，不是等五秒或五個影格。沒有下一次呼叫讓 Fiber 恢復，它就不會往下跑。初次傳入的引數和送回暫停中 `yield` 的值是兩條不同的路徑；作者也測了送回 `(20,40)` 的例子。排程範例只示範宿主怎麼選擇恢復時機，並不是 Xtal 自帶的時鐘。舊範例用 `is_finished`，本書在 r483 實測的是 `is_alive`。 [test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) · [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|狀態或事件|應觀察什麼|
|---|---|
|建立、尚未進入|作者測項中 is_alive 為真，主體中的輸出仍未發生。|
|暫停於 yield|維持執行位置、局部與返回者之間的值；下一次呼叫恢復。|
|送出最後一個值，但還沒再呼叫|Fiber 還活著。收到預期的最後一個值不等於它已完成；再恢復一次才會走到回傳。|
|正常返回／中途離開|不要再把它當持續資料源。本版暴露 halt、reset、block_break 等不同入口；它們不是同一事件。|
|錯誤|在第一個 yield 前後可能由不同次呼叫收到錯誤；上游 except0／except 分開測。|

### Fiber 不是 Thread
Fiber 可以像函式一樣呼叫，也能像迭代器一樣取值，不必另外開作業系統執行緒。它和 `Fun`、`Iterator` 有關，可以用 `each` 或區塊取用。只有未定義 `XTAL_NO_THREAD` 時才會註冊 `Thread` 與 `Mutex`，但預設標頭已定義它。所以只連結 pthread 或設定 pthread TLS 旗標，並不會讓 `Thread` 出現在腳本中；探針 28 和失敗的兩個作者測試就是例子。本書未驗證另一套啟用執行緒的配置。 [src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) · [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### 丟出例外後，哪些程式還會執行？
`throw` 用來丟出例外，`catch` 負責處理，`finally` 則是在離開區塊時做清理。探針 10 的內層 `try` 會丟出字串。內層 `finally` 先加上 `F`，外層 `catch` 才加上 `C`，所以印出 `FC`。原手冊列出正常離開、`break`、`continue`、`return` 和 `throw` 等清理路徑，`test_except` 測了不同組合。`Exception` 提供訊息與呼叫堆疊。`CompileError` 發生在編譯程式碼時。已在執行的腳本也可能呼叫 `compile`，並捕捉這個錯誤。`RuntimeError` 則發生在執行程式碼時。catch 表示式可以提供替代值，和 catch 陳述式不同。 [doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) · [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) · [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**除錯提示：** 找不到名稱時，先檢查宿主提供的功能與建置設定，再往呼叫堆疊追。沒載入錯誤訊息表時，`XRE1021` 可能只有錯誤代號，這不表示逾時。未處理的錯誤有時會出現在標準錯誤，結束碼卻還是 0，所以要同時保留標準輸出、標準錯誤與結束碼。


[回到首頁](README.md)
