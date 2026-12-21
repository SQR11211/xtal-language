# 覆蓋指南：從原作者文件找到可動手的練習

[English](../31-teaching-coverage.md) · [日本語](../ja/31-teaching-coverage.md) · **繁體中文**

這張表把原作者 Doxygen 的語言與嵌入文件對應到本書解說和可執行案例。索引裡有一條連結，不等於正文已經教到。最後一欄分開標出**已實跑**、**原始碼佐證**和**未驗證**。目標是 r483，不是任何遊戲內建的版本。

按順序學請從[第 23–26 章](23-start-course.md)開始。查術語及驗證可用[第 15 章](15-coverage.md)、[原始主題索引](18-upstream.md)、[探針](19-probes.md)和[精確參考](22-precision.md)。第 18 章保留可搜尋的作者日文標題。遇到歷史範例與明確的實跑結果不一致時，可以循固定 GitHub 行號查證。

## 語言文件（doc.cpp）

|原手冊範圍|在這份 Wiki 哪裡學|證據範圍|
|---|---|---|
|[doc/doc.cpp:1–114](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1-L114) 介紹與特色|[01](01-orientation.md)、[11](11-native.md)、[12](12-vm.md)、[15](15-coverage.md)、[23](23-start-course.md)|已實跑 CLI 與特定宿主；有原始碼佐證 VM 各層。未驗證任意多 VM、配置或宿主。|
|[doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) 第一支腳本與基本語法速覽|[23](23-start-course.md) → [24](24-course-values-and-loops.md) → [25](25-course-functions-and-objects.md)|練習儲存、建置、執行、值、陣列修改、條件、迴圈、函式、Lambda 與獨立物件。|
|[doc/doc.cpp:200–398](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L398) 詞元、作用域與特殊名稱|[02](02-lexical.md)、[03](03-state-control.md)、[27](27-language-laboratory.md)|已實跑 UTF-8 名稱、最上層 filelocal／this、callee 遞迴。保留字表與掃描器由原始碼佐證。未驗證所有編碼及保留字用法。|
|[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) 字面值|[02](02-lexical.md)、[27](27-language-laboratory.md)|實跑進位制、指數、格式 String、Text 翻譯映射、巢狀與非法分隔符、保留 `\v`、混合字面值。分隔符及跳脫分支看原始碼。|
|[doc/doc.cpp:546–842](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L842) 可呼叫型別與 Fiber|[04](04-call.md)、[08](08-fiber-exception.md)、[25](25-course-functions-and-objects.md)、[26](26-course-fibers-and-project.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|實跑具名與行內函式、區塊 Lambda、預設與位置引數不足、fun／method 接收者、`dofun`、雙向 yield、手動交替兩個 Fiber 與結束時機。未驗證宿主排程。|
|[doc/doc.cpp:844–1075](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L844-L1075) 大括號邊界、類別、欄位、繼承|[06](06-object.md)、[22](22-precision.md)、[28](28-object-laboratory.md)|實跑指定的有無分組、手寫存取方法、protected／private 錯誤、明確基底初始化及呼叫、兩個直接基底的衝突。未驗證複雜繼承圖的通用查找順序。|
|[doc/doc.cpp:1077–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1077-L1275) 賦值及運算子|[05](05-values.md)、[22](22-precision.md)、[24](24-course-values-and-loops.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|實跑交換、更新、詞元拼法差異、運算子接收者、修改和替換、索引 setter 結果。未驗證所有基本型別及算術邊界。|
|[doc/doc.cpp:1277–1494](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1494) 分支與迭代|[03](03-state-control.md)、[07](07-collections.md)、[24](24-course-values-and-loops.md)、[27](27-language-laboratory.md)|實跑條件定義、不受理的 while 定義、switch 同一性與 break、迴圈和 first_step 差異。區塊協定的順序有原始碼佐證。未驗證任意迭代中修改。|
|[doc/doc.cpp:1495–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1495-L1947) 表示式、存取、轉換與優先順序|[02](02-lexical.md)、[06](06-object.md)、[07](07-collections.md)、[22](22-precision.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|實跑範圍、轉換、動態名稱、選用缺名、條件式與 once 空白差異；運算種類與優先順序另有原始碼佐證。|
|[doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) 例外與清理|[08](08-fiber-exception.md)、[13](13-debug.md)、[26](26-course-fibers-and-project.md)、[27](27-language-laboratory.md)、[30](30-native-bindings-and-code.md)|實跑巢狀 finally、處理例外後繼續、catch 表示式、執行中編譯及 C++ 分階段捕捉。不是所有例外路徑的完整矩陣。|

## 嵌入文件（usedoc.cpp）

|原手冊範圍|在這份 Wiki 哪裡學|證據範圍|
|---|---|---|
|[doc/usedoc.cpp:19–126](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L19-L126) 初始化、載入、錯誤|[11](11-native.md)、[29](29-native-value-boundary.md)、[30](30-native-bindings-and-code.md)|實跑 Linux 初始化、檔案執行與兩種錯誤階段。服務預設值及收尾有原始碼佐證；原 Windows 範例未驗證。|
|[doc/usedoc.cpp:128–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L128-L225) 記憶體中編譯、AnyPtr、轉型、受管理配置|[29](29-native-value-boundary.md)、[30](30-native-bindings-and-code.md)|實跑成功與失敗編譯、整數／浮點／字串、檢查轉型不符、內建及自訂型別 xnew。擁有權界線有原始碼佐證；未驗證任意釋放器或 GC 壓力。|
|[doc/usedoc.cpp:227–297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L297) 呼叫、寄送、迭代及成員與索引|[29](29-native-value-boundary.md)|實跑位置與具名呼叫、send／send2、缺少成員、Xfor／Xfor2 和索引行為。C++ Array 直接存取的前提由原始碼佐證，不送入無效索引。|
|[doc/usedoc.cpp:299–459](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L299-L459) 檔案結果、建構函式、原生繼承|[11](11-native.md)、[30](30-native-bindings-and-code.md)|實跑明確與隱含最上層回傳、建構預設與具名引數、基底方法及子／基底轉型。未驗證所有宿主 ABI。|
|[doc/usedoc.cpp:461–479](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L479) 編譯位元碼並執行 Code|[09](09-io-module.md)、[12](12-vm.md)、[30](30-native-bindings-and-code.md)|實跑同一建置自產 Code 往返；未驗證外部檔案或跨版、跨平台的序列化。|

## 用測試查覆蓋範圍，不把它當成完整性證明

用 r483 直譯器的路徑執行[教材驗證工具](../verify_curriculum.py)。它實跑各語言共用的教學及實驗檔案，再比對精確輸出與預期診斷代號。不要只靠 `assert` 判斷成功，一般命令列工具可能略過除錯用的檢查。建好函式庫後，將固定原始碼資料夾路徑交給[C++ 範例驗證工具](../verify_native_curriculum.py)，就能重跑原生實驗。既有驗證和指令索引不變。這次擴充是讓讀者能學習、重現明列的行為，不代表 Qt GUI、Windows、所有宿主 API、任意編碼或啟用執行緒的建置都通過。

[Wiki 目錄](README.md)
