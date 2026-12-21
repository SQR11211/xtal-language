# 除錯、互動工具與常見誤診

[English](../13-debug.md) · [日本語](../ja/13-debug.md) · **繁體中文**

### 三個名字長得像，實際不是一個工具
|入口|用途|本次狀態|
|---|---|---|
|gcc/xtal.cpp 建的 xtal.exe|批次執行文字腳本、-v、選編碼|未修改原始碼建置並實跑。|
|gcc/ix.cpp、Makefile 的 ixmake 目標|互動式輸入：顯示 ix 行號提示，讀一段，eval_compile，再呼叫 VM 的 eval|本書檢查其入口，不用它替代批次可重跑證據。|
|debugger/ Qt 專案|專案檔、原始碼檢視、中斷點、呼叫堆疊、求值面板；用單獨宿主提供 debug 資料|原碼／原作者說明；未建置 Qt4、未開服務、未驗證跨平台 GUI。|
[gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

作者的 debugger/readme.txt 是日文 CP932/Shift-JIS，請用正確解碼，不要把亂碼當檔案壞掉。原示例是 host 建 Debugger 並 attach，且須持續 update，不代表只執行普通 CLI 就可以單步。快照整理說明有資源缺失；沒在當代 Qt 跑過就不要標為「已支援」。腳本端 debug 命名空間可設定 breakpoint/call/return/throw/assert hook；HookInfo 提供 fun、lineno、file_name、exception 等，和 GUI 功能本身分開。[src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### 錯在哪一層？用一個最小分辨實驗
|症狀|先查|已知例子|
|---|---|---|
|根本沒輸出，程序卻成功|stderr 是否有 CompileError、腳本是否被找到、CLI 是否 enable debug|probe 16 語法錯誤但 rc=0；一般 assert 不宜作唯一訊號。|
|畫面顯示的物件很像陣列|直接查 is Values、size、索引、放到不同數目目的格|probe 01、27。|
|Fiber 的最後一幀多活一次|最後一次 yield 還沒走完的合法狀態，先記錄每次呼叫與 is_alive|probe 09。|
|看起來能存取的 C++ 型別，腳本卻找不到|看 Xregister 和編譯巨集，是否公開別名，作用域是否正確|Method、Thread 在此組態直接按名字查失敗，不是 VM 沒有對應 native 概念。|
|拿到一致的成功退出碼|比對 stdout、stderr、每個測項出現次數；作者 harness 另印 fail 但不一定加進總失敗|見第 14 章。|
|一次執行改值成功；換執行檔或換 scope 失敗|記錄 build、編譯時 debug 開關、filelocal/局部/closure；先縮到 `eval` 小例|作者 set_local_var 實際失敗，並非所有 eval 都不可用。|

### 建議的缺陷記錄格式
最少記：固定 commit 和 build flags、最小輸入、預期（引用作者哪個測例／說明）、實際 stdout/stderr/exit、能否在純 CLI 重現。無法重現寫「未重現」，不要據此宣布宿主正確。每個章末的連結都是可獨立回去查的原始資料，而非引述別的 AI 作為語言規格。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且 exit 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

[回到首頁](README.md)
