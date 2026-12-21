# 標準庫使用指南：字串、數學、XPEG、除錯與工具函式

[English](../10-stdlib.md) · [日本語](../ja/10-stdlib.md) · **繁體中文**

標準函式庫是執行環境已經準備好的一組常用工具。先從想做的事情找起，例如搜尋文字、讀檔，或從迭代器取資料。選方法前可先問：它會消耗輸入、傳回新的迭代器，還是需要宿主提供功能？要查某個名稱怎麼註冊，可以翻綁定索引。本章不包含遊戲專用 API。

|工作|建議入口|邊界／反例|
|---|---|---|
|串接或轉換文字|若 `s` 是字串，可用 `s.cat(other)`；也可參考 `to_i`、`to_f`、`to_s`、`~`|請用適用的字串運算，不要把 `+` 當成通用串接。`data_size` 不一定等於 Unicode 碼位數。|
|尋找、切割、取代|String::match/scan/parse/split/sub/gsub 與 xpeg::Element|match 成功的物件能作真值，不需要讓它字面上等於 true。match 不自動表示匹配整串。|
|數學|`math::abs/min/max`、sqrt/pow、sin/cos、PI/E|由綁定連到底層實作；浮點容差、亂數序列、平台差異不可由名字推得。|
|合併值序列或限制數量|`chain`、`zip`、`Iterator::take`、`find`、`inject`、`range`、`forever`|如果序列不會結束，要先限制數量再把結果收起來。`join` 會取用並消耗輸入。|
|列目錄、開檔|`filesystem::entries/is_directory/open`；builtin 亦提供 open|實際功能由宿主的 filesystem_lib 決定；不可把 Linux 實測等於所有嵌入環境。|
|觀察例外與追蹤|Exception::message/backtrace；`debug::set_*_hook`|程式可構建但沒有啟用該 hook 或 GUI；不是每個 call 都會自動產生日誌。|
|回收／生存期|builtin 的 `gc/full_gc/enable_gc/disable_gc`|不是用來修正 C++ 不正確持有物件的方法。測試 GC 需獨立設計。|
來源：[src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) · [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) · [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) · [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG：用一個實例分清編組與比對
XPEG 可以用小的元件組出比對模式。`p: xpeg::bos >> "abc" >> xpeg::eos;` 可讀成「字串開頭、文字 `abc`、字串結尾」。探針 23 中，`abc` 符合，`abcd` 不符合。你是在組合物件，不是把一條正規表示式字串交給另一個引擎。`|` 選擇替代分支，`>>` 依序接起元件，`decl()` 建立遞迴規則，`cap` 記錄擷取結果。`parse`、`scan` 與 `match` 各有用途。作者的範例包括成對括號、簡化的 XML、算術與擷取掃描；簡化範例不等於支援完整 XML 規格。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) · [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### 標準庫也會用 Xtal 自己寫
標準函式庫有些方法就是用 Xtal 寫的。`xtal_bind.cpp` 前段的 `Xdef_*` 註冊原生實作；後段的 `XTAL_BIND2` 和 `Xemb` 內含 Xtal 定義和內嵌資料，包括 `Int::times`、`Iterator::map/collect/select`、`String` 的 XPEG 輔助功能和 `builtin::range`。找不到對應的 C++ 方法時，不妨看這些區塊。因為有別名、動態委派、繼承與延後綁定，不能只數 `Xdef_method`，也不能只列直接成員就說已掌握所有公開 API。附錄把原始碼宣告與實際列舉到的結果分開保存。 [src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) · [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) · [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[回到首頁](README.md)
