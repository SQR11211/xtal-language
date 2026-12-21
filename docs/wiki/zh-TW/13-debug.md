# 除錯、互動工具與常見誤診

[English](../13-debug.md) · [日本語](../ja/13-debug.md) · **繁體中文**

### 依問題挑選除錯工具
|入口|用途|本次狀態|
|---|---|---|
|由 `gcc/xtal.cpp` 建置的 `xtal.exe`|從檔案執行腳本，`-v` 顯示版本，也能選字元編碼。|**已實跑。** 從未修改的原始碼建置並執行。|
|`gcc/ix.cpp` 與 `ixmake` 建置目標|互動工具在有編號的提示後讀一段輸入，再交給 `eval_compile` 與 VM 執行。|**原始碼佐證。** 不拿互動結果代替可重複執行的探針檔。|
|`debugger/` 中的 Qt 專案|顯示專案、原始碼、中斷點、呼叫堆疊與表示式；除錯資料由另一個宿主傳入。|**原始碼佐證。** Qt4 GUI、接收連線和跨平台操作都未驗證。|
來源：[gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) · [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) · [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) · [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

`debugger/readme.txt` 看起來像亂碼時，先用日文 CP932／Shift-JIS 開啟。readme 的範例由宿主建立並連接 `Debugger`，還會定期呼叫 `update`；只用一般命令列工具跑腳本，不會自動提供單步除錯。封存中有缺少的資源，也沒有證明新版本 Qt 能跑這套 GUI。腳本的除錯掛鉤可回應中斷點、呼叫、回傳、丟出例外或斷言事件；`HookInfo` 的 `fun`、`lineno`、`file_name`、`exception` 是這些事件的資訊，不等於 GUI 功能。 [src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### 錯在哪一層？用一個最小分辨實驗
|症狀|先查|已知例子|
|---|---|---|
|根本沒輸出，程序卻成功|stderr 是否有 CompileError、腳本是否被找到、CLI 是否 enable debug|探針 16 語法錯誤但 rc=0；一般 assert 不宜作唯一訊號。|
|畫面顯示的物件很像陣列|直接查 is Values、size、索引、放到不同數目目的格|探針 01、27。|
|Fiber 的最後一幀多活一次|最後一次 yield 還沒走完的合法狀態，先記錄每次呼叫與 is_alive|探針 09。|
|看起來能存取的 C++ 型別，腳本卻找不到|看 Xregister 和編譯巨集，是否公開別名，作用域是否正確|Method、Thread 在此組態直接按名字查失敗，不是 VM 沒有對應 native 概念。|
|拿到一致的成功結束碼|比對 stdout、stderr、每個測項出現次數；作者 harness 另印 fail 但不一定加進總失敗|見第 14 章。|
|一次執行改值成功；換執行檔或換 scope 失敗|記錄 build、編譯時 debug 開關、filelocal/局部/closure；先縮到 `eval` 小例|作者 set_local_var 實際失敗，並非所有 eval 都不可用。|

### 建議的缺陷記錄格式
好用的問題報告，應該讓別人可以照著重現。記下固定提交、建置旗標、最小輸入、預期結果與依據，還有實際的標準輸出、標準錯誤和結束碼。也請說明不靠宿主、單用命令列工具時能不能重現；沒重現不代表宿主沒問題。引用時，可以附章節連向的原作者測試或手冊，不要把旁人的解釋當成規格。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且結束碼都是 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

[回到首頁](README.md)
