# 模組、I/O、格式化與序列化

[English](../09-io-module.md) · [日本語](../ja/09-io-module.md) · **繁體中文**

### 只編譯還是馬上跑？四種入口
1. 已經有原始碼字串時，呼叫 `compile(source,source_name)`；手上是檔案時，用 `compile_file(path)`。兩者都傳回存放編譯結果的 `Code` 物件，不會執行檔案本體。接著呼叫 Xtal 的 `code()` 或 C++ 的 `code->call()` 才會開始執行。
2. `load(filename)` 會編譯檔案並立刻執行。命令列工具讀完腳本引數後也是走這條路徑。載入失敗時，先分辨是找不到檔案、語法無法讀取，還是開始執行後才出錯。
3. `require_source(name)` 開檔前會先查掛鉤，也就是能提供 `Code` 的映射表或函式。`require(name)` 則執行查到的 Code。不要因為其他語言的 `require` 會永久快取同一個物件，就假定 Xtal 也一樣。C++ 原始碼雖然暫時組出了 `name.xtalc`，但真正送給開檔函式的是 `name`；要知道它找哪個檔案，請看呼叫時傳入的值。 [src/xtal/xtal_environment.cpp:988–1051](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L988-L1051)
4. `lib::name` 先查既有成員。沒找到時，AutoLoader 才逐一查搜尋路徑，並可把不是 `undefined` 的結果保留為成員。`lib.append_load_path(".")` 會新增要搜尋的目錄。探針 29 的 `wikimodule.xtal` 傳回 `[34]`，查兩次得到同一個物件。探針 20 則不必讀檔，就能註冊一個整數。找不到時的行為取決於查找路徑，不能假定每一次失敗都會被快取。 [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

### 檔案內、執行環境與對外名稱
`filelocal` 指這個檔案的最上層作用域。`builtin` 提供 `println` 等內建名稱，`lib` 則是查找與註冊成員的物件。`global` 有另外的覆寫規則。匯入的結果和預期不同時，先看目前工作目錄、載入路徑、回傳值與先前的註冊紀錄，不要只靠副檔名猜。探針 29 刻意在 `probes/` 當作工作目錄時執行。

### Stream 與格式
串流讓你按照順序讀寫資料。`MemoryStream` 讀寫記憶體，`StringStream` 包住字串，而 `FileStream(path,mode)` 要靠宿主提供檔案系統。標準串流與壓縮包裝也各有不同類別。`tell` 查目前位置，`seek` 移動位置；`get_s` 和 `get_s_all` 讀的是字串，不是用數字表示的位元組。探針 24 寫入一個 `u8`、退回開頭，再讀到 `23`。探針 30 以 `put_u16be(0x1234)` 寫入後，依序讀到 `18` 和 `52`（十六進位的 `12`、`34`）。CPU 採用什麼順序不重要，這裡用 `le` 或 `be` 明確指定。 [src/xtal/xtal_bind.cpp:610–730](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L730)

`String.length` 和 `String.data_size` 回答的問題不同。使用多位元組編碼時，一個字元可能佔數個位元組，因此要分清楚字元數、儲存單位與位元組數。GCC 的命令列工具可以選 UTF-8、SJIS 和 EUC。`%f` 建立格式化工具，而 `%t`、`Text` 與翻譯映射是另一層功能。要修改剖析或字串規則前，先確認宿主選了哪套字元服務。 [gcc/xtal.cpp:16–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L16-L46) · [src/xtal/xtal_bind.cpp:150–183](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L150-L183) · [src/xtal/xtal_bind.cpp:1249–1260](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1260)

### 持久化
序列化是把值寫進串流，之後能從資料重建。可以試 `ms.serialize(a); ms.seek(0); b:ms.deserialize;`。探針 31 的 `a` 含有指向自己的參照，讀回來後 `b[2]===b` 仍成立，`b[1]` 也仍是 `8`。作者也分別測了 `Values` 和繼承的執行個體。這不是 JSON，也不能據此認定不同版本、CPU 或宿主都能互讀。序列化格式有自己的版本。要跨環境交換資料，先約定允許的型別、版本、編碼與位元組順序；本書測的是可信的本機資料，不是任意來源的物件串流。 [test/test_serialize.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_serialize.xtal) · [src/xtal/xtal_serializer.cpp:7–33](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_serializer.cpp#L7-L33) · [doc/usedoc.cpp:461–480](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L480)


[回到首頁](README.md)
