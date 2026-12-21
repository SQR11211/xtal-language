# Xtal 語言與執行環境 Wiki

[English](../README.md) · [日本語](../ja/README.md) · **繁體中文**

這裡介紹 Tatsunori Ishibashi 以 C++ 實作的原作者 Xtal：一種可嵌入主程式的動態型別腳本語言。英文為主版，日文與繁中收錄同等內容。這不是特定遊戲、分支或宿主應用程式的規格。

## 基準版本

目前可查證最新的作者主幹是 **Google Code SVN r483**（2013-11-14 UTC），重建的 CLI 顯示 **xtal 1.1.0.0**。這不代表任何遊戲採用此版本，也無法排除另有未公開或未封存的進展。鏡像提交 `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3` 的 200 個追蹤檔案中，192 個和原封存同路徑逐位元組相符，其餘路徑另外列於來源紀錄。

## 依用途閱讀
- **第一次學：** 依序讀 01–08，再跑第 20 章的小例子。先試函式回三值卻只用兩個變數接：後者可能拿到封裝剩餘值的 Values，而不單是第二個元素（第 05 章）。
- **嵌入或實作語言：** 追結果數量調整（05）、分派（06、22）、暫停（08）、載入（09）、原生呼叫（11）、位元碼（12、17）。改實作之前，先按 14 重現最小案例。
- **驗證主張或給全新對話：** 先讀覆蓋矩陣（15），查型別或契約（21、22）、反例（19），跟固定原始碼並重跑。精確註冊名稱查 16。能註冊或能解析不等於行為一致。

## 哪些是真的跑過

以 GCC 14.2.0 在 Linux x86-64 從未改動的原始碼建置。基礎 **37/37**（含四個預期診斷）、精確行為 **7/7** 輸出符合契約。另行編譯的 C++ 嵌入範例輸出 **42** 和 **9**。作者測試讀取 27 個檔案，最初保存的一次結果為 **142 通過／3 失敗**，結束狀態為 0；另跑十輪六次 143/2、四次 142/3。此設定下兩個 Thread 案例每次失敗，eval.set_local_var 間歇性失敗，原因不明。不能只憑 exit 0 判定成功。

請區分：記有實際輸入和輸出才是**此建置觀察到**；可定位的註冊或程式路徑是**有原始碼佐證**；兩者都沒有就是**未證實**。此處未驗證 Qt GUI、Windows 工具鏈、開啟執行緒的建置、舊版本或任意宿主。API 索引的一列是查原始碼入口，不是所有參數及邊界行為的證明。

## 章節目錄

- 01. [版本、證據與第一支程式](01-orientation.md)
- 02. [從字元到表達式：名稱、字面值與運算子](02-lexical.md)
- 03. [型別、名稱解析與流程控制](03-state-control.md)
- 04. [函式、方法、Lambda 與引數契約](04-call.md)
- 05. [完整示範：多重回傳不是 Array](05-values.md)
- 06. [類別、物件、屬性與兩個鍵的分派](06-object.md)
- 07. [Array、Map、Set、Range 與 Iterator](07-collections.md)
- 08. [Fiber、例外與可重入的控制流](08-fiber-exception.md)
- 09. [模組、I/O、格式化與序列化](09-io-module.md)
- 10. [標準庫使用指南：字串、數學、XPEG、除錯與工具函式](10-stdlib.md)
- 11. [C++ 嵌入：從初始化到一個真的能呼叫的類別](11-native.md)
- 12. [從解析器到 VM：讀原始碼與追執行順序](12-vm.md)
- 13. [除錯、互動工具與常見誤診](13-debug.md)
- 14. [可重建流程、結果、版本差異與界限](14-verification.md)
- 15. [涵蓋表：什麼是實測、什麼只確定有實作](15-coverage.md)
- 16. [中央綁定索引：原生宣告、別名與嵌入腳本](16-bindings.md)
- 17. [指令逐項來源索引](17-opcodes.md)
- 18. [原作者測試與日文文件反查](18-upstream.md)
- 19. [逐例讀寫：輸入、預測、反例與輸出](19-probes.md)
- 20. [進階讀法：九個可直接採用的判讀配方](20-cookbook.md)
- 21. [內建物件導覽：從問題找到正確方法族](21-type-guide.md)
- 22. [精確參考：優先序、成員派發與標準庫契約](22-precision.md)

## 共用來源、證據與重現工具

- [Google Code 原始封存](https://storage.googleapis.com/google-code-archive-source/v2/code.google.com/xtal-language/source-archive.zip)
- [固定的原始碼樹](https://github.com/SQR11211/xtal-language/tree/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3)
- [來源紀錄與封存雜湊](../evidence/provenance.json)
- [建置紀錄](../evidence/build-facts.txt)
- [作者測試原始輸出](../evidence/upstream.log)
- [額外十次結果](../evidence/repeat-upstream.tsv)
- [基礎探針契約](../probes/expected.json)
- [基礎探針結果](../evidence/probe-results.txt)
- [精確探針契約](../advanced/expected.json)
- [精確探針結果](../evidence/advanced-results.txt)
- [C++ 嵌入範例來源](../native/wiki_meter.cpp)
- [C++ 執行結果](../evidence/native-results.txt)
- [執行探針工具](../verify.py)
- [三語結構及連結檢查](../verify_structure.py)
- [上游 MIT 授權](../notices/upstream-MIT.txt)
- [其他上游聲明](../notices/upstream-notices.txt)
