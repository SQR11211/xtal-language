# 標準庫使用指南：字串、數學、XPEG、除錯與工具函式

[English](../10-stdlib.md) · [日本語](../ja/10-stdlib.md) · **繁體中文**

完整逐筆來源入口見「註冊索引」；此章回答：先選哪個類別、它回傳的是值還是迭代來源、哪些情況需要平台提供能力。所列不是遊戲 API。

|工作|建議入口|邊界／反例|
|---|---|---|
|文字串接與轉型|String 的 cat、to_i/to_f、to_s；運算子 `~`|`+` 不能當作任意物件的字串拼接；不要假設 data_size 就是 Unicode 碼點數。|
|尋找、切割、取代|String::match/scan/parse/split/sub/gsub 與 xpeg::Element|match 成功的對象能作真值，不需要讓它字面上等於 true。match 不自動表示匹配整串。|
|數學|`math::abs/min/max`、sqrt/pow、sin/cos、PI/E|由綁定連到底層實作；浮點容差、亂數序列、平台差異不可由名字推得。|
|串接與選取資料流|`chain`、`zip`、`Iterator::take/find/inject`、`range`、`forever`|無限資料源必須有明確終止條件才可物化；join 會消耗輸入。|
|列目錄、開檔|`filesystem::entries/is_directory/open`；builtin 亦提供 open|實際功能由宿主的 filesystem_lib 決定；不可把 Linux 實測等於所有嵌入環境。|
|觀察例外與追蹤|Exception::message/backtrace；`debug::set_*_hook`|程式可構建但沒有啟用該 hook 或 GUI；不是每個 call 都會自動產生日誌。|
|回收／生存期|builtin 的 `gc/full_gc/enable_gc/disable_gc`|不是用來修正 C++ 不正確持有物件的方法。測試 GC 需獨立設計。|
[src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG：用一個實例分清編組與比對
`p: xpeg::bos >> "abc" >> xpeg::eos;` 把「輸入起點」、「abc」和「輸入終點」串接。probe 23：`"abc".match(p)` 為真，`"abcd".match(p)` 為假。這不是把正規表示式字串交給外部 regex 引擎，而是建立可組合的 Xtal 物件。`|` 組選擇、`>>` 串接、`decl()` 建可延後設定的遞迴規則，`cap` 記捕獲；`parse`、`scan`、`match` 目的不同。作者用配對括號、簡式 XML、算術表達式和掃描捕獲當測例，並**不是**在證明範例已是完整 XML 規格。[test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### 標準庫也會用 Xtal 自己寫
`xtal_bind.cpp` 的第一段用 Xdef_* 註冊原生入口；後段 `XTAL_BIND2` 中的 `Xemb` 內含 Xtal 原碼與已嵌入的資料。例如 Int::times、Iterator::map/collect/select、String 的 XPEG 包裝和 builtin::range 都應從那裡追，不只在 C++ 搜尋同名方法。部分是別名或動態委派給 Iterator；不能用 `grep Xdef_method` 統計「完整標準庫 API 數」。反射清單也會受延遲綁定及是否含祖先影響。附錄分開記「來源宣告」和「此行程此次枚舉」，不是拿較小的清單當缺件。[src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[回到首頁](README.md)
