# 涵蓋表：什麼是實測、什麼只確定有實作

[English](../15-coverage.md) · [日本語](../ja/15-coverage.md) · **繁體中文**

想知道一個範例究竟證明了什麼，可以查這張表。表中分開列出語法、具名 API、執行環境行為，以及宿主提供的功能。探針編號指向本書可執行的小測試；原作者測試索引則帶你去看原腳本。某一類方法有一個例子通過，不代表同類的所有方法都已經測過。 [原始測項索引](18-upstream.md)

|範圍|涵蓋問題|已實跑或有原始碼佐證|未驗證|
|---|---|---|---|
|詞法、優先序、字面值|識別字、註解、數字、格式、空白衝突、型別真假|探針 04、探針 14、探針 16、探針 19、探針 35；parser 和 ID 表|所有編碼／Unicode 邊界均已正反測|
|名稱、作用域、函式|冒號定義、指派、遮蔽、閉包、命名與展開|探針 03、探針 05、探針 21、探針 22、探針 32、探針 34、探針 36；test_fun/test_var_scope|所有動態 eval 寫局部正確（尚有紅項）|
|多值與參數調整|多對少、少對多、尾值展開、不是 Array|探針 01、探針 02、探針 27、探針 32；VM adjust_values3|0.9.x 和 r483 可以按同型別移植|
|類別、屬性、存取權、雙鍵|getter/setter、方法／成員、繼承、次鍵|探針 07、探針 17、探針 25、探針 26、探針 37；test_class、test_reload|所有多重繼承衝突序、所有熱替換都已測|
|控制與迭代|分支、帶標籤迴圈、else/nobreak、區塊協定|探針 08、探針 11、探針 12、探針 18；test_for/test_iter/test_nested_loops|所有 iterator 在中途修改時的集合語義|
|集合及值身分|Array、Map、Set、Values 差別；比較、缺鍵、越界|探針 01、探針 06、探針 13、探針 15、探針 33；test_array/test_map|每種型別 clone 是深複製、所有順序穩定|
|Fiber／例外|雙向值、alive 邊界、catch/finally、負診斷|探針 09、探針 10、探針 16、探針 17、探針 28、探針 33；test_fiber/test_except|宿主幀率、thread 排程與 Fiber 同義|
|命名空間與載入|直接註冊、搜尋路徑、從檔案載入後快取|探針 20、探針 29 + wikimodule.xtal；AutoLoader 原碼|各種 hook、跨程序與全部副檔名優先規則均已運行|
|字串、Text、XPEG、數學|字串格式、串接、XPEG 規則與匹配、註冊位置|探針 14、探針 23；test_string/test_xpeg；math 綁定索引|所有 XPEG capture 組合、所有 math 邊界都已測|
|I/O 與序列化|記憶體流、位元序、圖共享之實際一例|探針 24、探針 30、探針 31；test_serialize|所有宿主 FileStream、任意版本 bytecode 相容|
|C++ 宿主與 ABI|一個實際型別雙向呼叫、釋放與錯誤流程|native/wiki_meter.cpp + interop.xtal 實跑；usedoc|任意寄主物件都可自動註冊、每個平台 ABI 同樣|
|VM、GC、bytecode|來源模組、指令定義、scope/return/yield、物件管理位置|指令索引與操作來源；部分行為探針|每條 opcode 逐指令 differential 測試、任意記憶體壓力驗證|
|引擎組態、Thread、Qt、REPL|預設執行檔、Thread 條件編譯、除錯器與 ix 工具角色|預設 CLI 與原作者 runner；探針 28；Qt/ix 為來源|Thread-enabled、Qt4 GUI、Windows VC9 或 Android 實跑|
|較舊版本／應用自加名稱|舊版 MultiValue 與 r483 Values 用原碼可區分|版本固定，不以檔名猜|任何商業宿主與作者的 r483 完全等同|

**接下來怎麼補驗證？** 把 `eval.set_local_var` 的失敗範例縮到剛好足以重現，另跑還沒驗證的平台和啟用執行緒的配置，並為自己程式需要的函式庫方法撰寫個別測試。這些是尚待確認的問題，不是「其實通過，只是沒寫出來」。已記下輸入與結果的測試仍可在原條件下作為依據。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且結束碼都是 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

另有 A01–A07 共 7 個進階探針，皆與預期輸出相符。指令 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`，見第 22 章。

第 16 章有 788 筆原始碼項目、分成 78 組，適合拿來查宣告或別名，不是 788 份完整的 API 規格。想知道一個方法的規格要記到什麼程度，可以看第 22 章：它挑選部分方法說明引數、會不會改動接收者，以及邊界情況，不代表每個註冊方法都已驗證。

要動手試例子，可看[語言實驗](27-language-laboratory.md)、[物件實驗](28-object-laboratory.md)、[原生值與介面](29-native-value-boundary.md)及[註冊與位元碼](30-native-bindings-and-code.md)。[Doxygen 教學覆蓋指南](31-teaching-coverage.md)會分清哪些已教並實跑、哪些只看原始碼、哪些未驗證。

[回到首頁](README.md)
