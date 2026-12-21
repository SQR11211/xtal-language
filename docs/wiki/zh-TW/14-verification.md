# 可重建流程、結果、版本差異與界限

[English](../14-verification.md) · [日本語](../ja/14-verification.md) · **繁體中文**

### 從零重跑本書
以下指令請在 Linux 終端機執行。先準備 Git、GNU make、g++、ar、ranlib、strip 與 pthread，驗證工具另需 Python 3。本書使用 Linux x86-64 和 g++ 14.2.0（Debian 14.2.0-19）。請重新取出一份專案，避免混入之前的物件檔或預編譯標頭。不要執行來源不明的舊版程式。
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach 7507f5c57a9eda6b51cacb955bf9a57ff9600b4f
git rev-parse HEAD
git diff --exit-code e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3 HEAD -- src gcc test vc9
W="$PWD/docs/wiki"
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
為什麼有兩個提交？`7507f5c…` 是同時含原始碼與 Wiki 驗證工具的固定快照；`e26c24b…` 則是全書引用的原始碼鏡像。指定的來源、建置與測試目錄相同，所以上方的 `git diff` 預期沒有輸出。`W` 現在指向共用的 `docs/wiki`。作者測試程式從 `gcc/` 啟動，因為它會讀 `../test`；指令已將輸出保存到 `upstream.log`。建置會寫入 `gcc/` 下的物件檔、`lib/libxtal.a`、`bin/` 下的執行檔與預編譯標頭。當時出現了舊日文編碼等警告，沒有為了改變結果去修改原始碼或關閉警告。 [gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) · [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### 實際驗收
- 重建的直譯器用 `-v` 執行時，會顯示 `xtal 1.1.0.0`。我們沒有加修改語意的補丁；與 Google Code 封存的比對可查來源紀錄。
- 保留的首次紀錄中，原作者測試程式對 **全部 27 個檔案**進入 `run_file`，結束碼是 0，結果卻是 **142 通過、3 失敗**。有些檔案沒有可執行的 `#Test`，所以檔案數不等於案例數。`test_thread.test` 和 `.mee` 因 `Thread` 不可用而失敗；`test_eval.set_local_var` 則在 `eval("a = 1;")` 附近報 `XRE1021`。原因還沒查明，不能據此說是某版編譯器的問題。完整輸出與檔案索引可另行對照。 [test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) · [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- 作者的測試程式有兩層錯誤處理：檔案層印出錯誤時不一定會加 `_fail`，具名案例層則會加。普通命令列工具也可能印了錯誤，結束碼還是 0。探針 16、17、28 和 33 是故意觸發錯誤，看到指定錯誤才算通過，不是沒有任何輸出就算成功。 [test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) · [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- Wiki 的驗證工具會為每個探針開一個新行程，比對標準輸出、預期的標準錯誤或診斷，以及結束碼。故意失敗的測試若有先印出部分結果，也會寫入 JSON 預期紀錄。第 11 章的原生 C++ 範例另外計算，不會加進作者的 142 個成功案例。
- 技術文件涵蓋不同證據強度：未在本次跑 Windows、VC9、Qt GUI、多執行緒組態或原版 0.9.x，也不承諾其他程序的宿主綁定。沒有把這些列作「通過」。

### 版本比較不能只靠檔名
本書的範例以 1.1.0.0 為準。固定的 0.9.9.0 快照有不同的多值回傳測試；0.9.4.4 則是封存版本標籤。這兩個舊版在本書都沒有重建。不能靠 ZIP 名稱推定常數、語法或硬體行為。比對時請記下分支、提交、實際建置與準確輸入，才不會把舊範例誤當成目前版本的語意。 [固定提交](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8) · [封存分支](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)

**這些驗證能確認什麼？** 本書提供語言、函式庫註冊、C++ 介面、VM 和除錯器的查證與重現途徑，並把失敗和未測的項目列出來。這不是對所有輸入或宿主配置的證明。在固定版本找到一個反例，就值得回頭檢查說法；若結果來自另一版本，也要如實標明。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且結束碼都是 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

另有 A01–A07 共 7 個進階探針，皆與預期輸出相符。指令 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`，見第 22 章。

[回到首頁](README.md)
