# 可重建流程、結果、版本差異與界限

[English](../14-verification.md) · [日本語](../ja/14-verification.md) · **繁體中文**

### 從零重跑本書
條件：Git、GNU make、g++、ar、ranlib、strip、pthread 與 Python 3（後者只用來核對輸出）。本次平台 Linux x86-64、g++ 14.2.0 (Debian 14.2.0-19)。在獨立工作資料夾操作，避免以前建置的預編譯表頭或測試輸出混入。不要下載來路不明的歷史二進位。
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
git rev-parse HEAD
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
`W` 為解壓後的 docs/wiki **絕對路徑**；主測試程序請在 gcc 目錄執行，它以 ../test 當工作路徑。Makefile 寫入 gcc 物件檔、lib/libxtal.a、bin 與預編譯表頭，故用獨立副本。原版會產生編譯警告（含舊日文編碼），本次沒為了乾淨日誌而動來源或關掉警告。[gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### 實際驗收
- 直譯器 `-v`：`xtal 1.1.0.0`。重新編譯，無行為補丁。固定來源與 Google Code 封存交叉比對見附錄。
- 作者 runner：**27/27 個檔案進入 run_file，總結 ok=142, fail=3，程序狀態 0**。檔案不等於案例數：有些檔案沒有可執行的 #Test。三個失敗是 test_thread.xtal 的 test、mee（找不到 Thread），以及 test_eval.xtal 的 set_local_var（在 `eval("a = 1;")` 的路徑回報 XRE1021）。第三項的根因**未確定**，不要猜成編譯器版本問題。原輸出與各檔的案例明細隨附。[test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- 作者 runner 在檔案層 catch 只印出訊息，未必累加 _fail；具名案例 catch 才累加；一般 CLI 也可能印 stderr 後照常回傳 0。用案例如 probe 16、17、28、33 當負向測試時，**找對錯誤碼**才是成功，不是期望無錯。[test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- 本書的自寫驗證獨立於作者 runner。每一個 probe 另開程序，檢查精確 stdout、stderr 或指定診斷碼及 exit status；預期負例與不完整 stdout 都在 JSON 明記。C++ 額外測試須依第 11 章建置，沒有混進「作者 142」的數字中。
- 技術文件涵蓋不同證據強度：未在本次跑 Windows、VC9、Qt GUI、多執行緒組態或原版 0.9.x，也不承諾其他程序的宿主綁定。沒有把這些列作「通過」。

### 版本比較不能只靠檔名
主卷只針對 1.1.0.0。0.9.9.0 是[固定提交](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8)，多值測試的比較目標已不同；0.9.4.4 是[封存分支](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)，不要僅用 ZIP 名就假設任何版本常數、語法或硬體相同。未逐個舊版編譯。版本報告要標註「作者來源分支、提交、哪版編出來、哪一條輸入實測」，不要使一個較舊例子變成現版規格。

**何謂本次寫完：** 固定 r483 的主要語言通道、標準庫註冊、native 邊界、VM、debug 與重跑依據有可查的入口；附錄公開沒跑／失敗的部分。不是對所有輸入、所有後端的形式證明；如果任何驗收宣稱完美理解，一個反例、一次查錯版本便足以推翻。


**重跑結果：** 142/3 是保留的首次結果，不是固定值。同一執行檔再跑十次，全部讀取 27 個檔案且 exit 0；6 次為 143/2，4 次為 142/3。Thread 的兩項每次都失敗；eval.set_local_var 是間歇性失敗，原因未定。[逐輪結果與輸出雜湊](../evidence/repeat-upstream.tsv)。

另有 A01–A07 共 7 個進階探針，皆與預期輸出相符。指令 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`，見第 22 章。

[回到首頁](README.md)
