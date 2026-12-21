# 模組、I/O、格式化與序列化

[English](../09-io-module.md) · [日本語](../ja/09-io-module.md) · **繁體中文**

### 四個入口不能混為一談
1. `compile(source,source_name)` 或 `compile_file(path)` 產生 Code；此時尚未代表檔案主體已執行。之後明確 `code()` 或 C++ `code->call()`。
2. `load(filename)` 編譯檔案並執行。CLI 發現腳本參數後走這條路。應區分「找不到檔案」、「檔案有語法錯」、「主體執行失敗」。
3. `require_source(name)` 有 hook 清單，可從 mapping 或函式求 Code；沒有結果再走檔案。`require(name)` 取得 Code 後呼叫，不能只因名字像其他語言就假定它永遠快取相同物件。實作中寫出 name.xtalc 的暫存名稱，實際呼叫 open 使用的是 name；切勿只看副檔名推測嘗試順序。[src/xtal/xtal_environment.cpp:988–1051](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L988-L1051)
4. `lib::name` 先查真正成員，再由 AutoLoader 依 load_path_list 載入，如得到非 undefined 值就記在成員上。可用 `lib.append_load_path(".")` 指定目錄；probe 29 使用獨立 `wikimodule.xtal` 返回 [34]，連取兩次是同一物件。probe 20 直接註冊整數成員，不需檔案。失敗時是否保留錯誤取決於路徑，不能當成永久負快取。[src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

### 檔案內、執行環境與對外名稱
`filelocal` 是目前檔案頂層；`builtin` 提供 println、類別等；`lib` 是可查找與註冊函式庫的物件。`global` 另有覆寫已存在成員的行為。以後綴副檔名猜 import 機制往往失敗：先釐清當下的工作目錄、是否有 append_load_path、是否回傳值，以及名稱在呼叫前是否已註冊。probe 29 故意在其 probes 資料夾當 cwd，讓結果可重跑。

### Stream 與格式
`MemoryStream()` 在記憶體讀寫；`StringStream(s)` 包字串；`FileStream(path,mode)` 仰賴宿主的 filesystem；另外有標準輸入輸出與壓縮包裝類別。`tell/seek` 處理位置，`get_s/get_s_all` 與位元讀取口徑不同。probe 24 寫 u8、seek(0)、讀回 23；probe 30 寫 `put_u16be(0x1234)` 從頭逐 byte 讀得 18、52，證明此例實際序列是 12 34（十六進位）。不要用宿主 CPU 端序猜所有 API；名稱帶 le/be 是有意區別。[src/xtal/xtal_bind.cpp:610–730](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L730)

字串的 length 與 data_size 有獨立方法；跨編碼或多位元字元切片時分清「字符、底層儲存單位、位元組」。GCC CLI 提供 UTF-8、SJIS、EUC 選擇。`%f` 可依名字格式化；`%t` 與 Text／文字對照表是另外一層。轉換失敗時先核對選用的字元庫，不要先改語言規則。[gcc/xtal.cpp:16–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L16-L46) [src/xtal/xtal_bind.cpp:150–183](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L150-L183) [src/xtal/xtal_bind.cpp:1249–1260](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1260)

### 持久化
`ms.serialize(a); ms.seek(0); b:ms.deserialize;` 讀回的是 Xtal 序列化資料。probe 31 的 a 是自指陣列，b[2]===b 為真，第二元素仍為 8；上游另有 Values 與跨類實例測項。它不是 JSON，也不等於能在不同 r/CPU/改過的宿主間通用。格式自身版本常數獨立於語言版本。通用協定請寫明位元序、編碼、版本和可保存的型別；以可信本地輸入驗證，本書不建議把序列化任意物件當面對外界的交換格式。[test/test_serialize.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_serialize.xtal) [src/xtal/xtal_serializer.cpp:7–33](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_serializer.cpp#L7-L33) [doc/usedoc.cpp:461–480](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L480)


[回到首頁](README.md)
