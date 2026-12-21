# 涵蓋表：什麼是實測、什麼只確定有實作

[English](../15-coverage.md) · [日本語](../ja/15-coverage.md) · **繁體中文**

「純語言」不是只有文法。下面分開語法、公開名稱、執行期、系統介面；證據欄用探針編號對應本包，作者測項可在[原始測項索引](18-upstream.md)直接查。**涉及多條 API 的一列只表示有代表證據，不表示其中所有方法都跑過。**

|主題|已能回答什麼|本輪可重現證據|仍不能宣稱|
|---|---|---|---|
|詞法、優先序、字面值|識別字、註解、數字、格式、空白衝突、型別真假|04、14、16、19、35；parser 和 ID 表|所有編碼／Unicode 邊界均已正反測|
|名稱、作用域、函式|冒號定義、指派、遮蔽、閉包、命名與展開|03、05、21、22、32、34、36；test_fun/test_var_scope|所有動態 eval 寫局部正確（尚有紅項）|
|多值與參數調整|多對少、少對多、尾值展開、不是 Array|01、02、27、32；VM adjust_values3|0.9.x 和 r483 可以按同型別移植|
|類別、屬性、存取權、雙鍵|getter/setter、方法／成員、繼承、次鍵|07、17、25、26、37；test_class、test_reload|所有多重繼承衝突序、所有熱替換都已測|
|控制與迭代|分支、帶標籤迴圈、else/nobreak、區塊協定|08、11、12、18；test_for/test_iter/test_nested_loops|所有 iterator 在中途修改時的集合語義|
|集合及值身分|Array、Map、Set、Values 差別；比較、缺鍵、越界|01、06、13、15、33；test_array/test_map|每種型別 clone 是深複製、所有順序穩定|
|Fiber／例外|雙向值、alive 邊界、catch/finally、負診斷|09、10、16、17、28、33；test_fiber/test_except|宿主幀率、thread 排程與 Fiber 同義|
|命名空間與載入|直接註冊、搜尋路徑、從檔案載入後快取|20、29 + wikimodule.xtal；AutoLoader 原碼|各種 hook、跨程序與全部副檔名優先規則均已運行|
|字串、Text、XPEG、數學|字串格式、串接、XPEG 規則與匹配、註冊位置|14、23；test_string/test_xpeg；math 綁定索引|所有 XPEG capture 組合、所有 math 邊界都已測|
|I/O 與序列化|記憶體流、位元序、圖共享之實際一例|24、30、31；test_serialize|所有宿主 FileStream、任意版本 bytecode 相容|
|C++ 宿主與 ABI|一個實際型別雙向呼叫、釋放與錯誤流程|native/wiki_meter.cpp + interop.xtal 實跑；usedoc|任意寄主物件都可自動註冊、每個平台 ABI 同樣|
|VM、GC、bytecode|來源模組、指令定義、scope/return/yield、物件管理位置|指令索引與操作來源；部分行為探針|每條 opcode 逐指令 differential 測試、任意記憶體壓力驗證|
|引擎組態、Thread、Qt、REPL|預設執行檔、Thread 條件編譯、除錯器與 ix 工具角色|預設 CLI 與原作者 runner；28；Qt/ix 為來源|Thread-enabled、Qt4 GUI、Windows VC9 或 Android 實跑|
|較舊版本／應用自加名稱|舊版 MultiValue 與 r483 Values 用原碼可區分|版本固定，不以檔名猜|任何商業宿主與作者的 r483 完全等同|

**補缺優先序**：若要新增測試，最有價值的是拆出 eval.set_local_var 的正反對照、跨平台和啟用 Thread 的獨立組態、針對具體工作負載的 API 逐項規格。這些是不確定性清單，不是假裝通過，也不表示本版 Wiki 的文稿還要等才能閱讀。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且 exit 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

另有 A01–A07 共 7 個進階探針，皆與預期輸出相符。指令 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`，見第 22 章。

第 16 章是 78 組、788 筆註冊／定義行的索引，並非 788 份完整的 API 契約。第 22 章另行說明部分方法的參數、副作用及邊界；並未逐一證明所有註冊方法的行為。

[回到首頁](README.md)
