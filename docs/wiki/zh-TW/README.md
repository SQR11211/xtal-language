# Xtal 語言與執行環境 Wiki

[English](../README.md) · [日本語](../ja/README.md) · **繁體中文**

這本書談的是 Tatsunori Ishibashi 創作的原版 Xtal。即使沒用過 Xtal、沒寫過 C++，也不懂直譯器，都可以從這裡開始。Xtal 以 C++ 實作，可以嵌入另一個應用程式，也就是「宿主」。腳本可以使用數值、字串和陣列，定義變數時不必逐一標註型別。英文為主版，日文與繁中涵蓋相同內容。這不是任何遊戲、分支或宿主專案的操作手冊。

## 第一次執行，以及接下來怎麼讀

- **從未寫過程式？** 從[七堂自學課](23-start-course.md)開始。先學儲存、執行第一支腳本，接著學判斷、迴圈、函式、容器、物件和 Fiber，最後做完小作品。每課都有驗證過的練習與解答。第一課會帶你在 Linux 從空資料夾開始操作。[完整建置與測試指南](14-verification.md)用來重現參考手冊的結果，不是入門的前置作業。
- **要嵌入 Xtal 或寫自己的執行環境時，** 先跑一個例子，再追結果數量怎麼調整（05）、呼叫時怎麼選方法（06、22）、什麼會暫停（08）、如何載入檔案（09）、怎麼進入 C++（11），以及編譯後的指令怎麼執行（12、17）。改實作以前，先按第 14 章的步驟重現那個例子。
- **要驗證某項說法時，** 先到第 15 章查涵蓋範圍，再查第 21 或 22 章的型別或行為規則，並挑第 19 章的相關反例來跑。「探針」是事先寫明預期結果的小測試；搭配連結中的固定版本原始碼，就能判斷這個結果說明了什麼。要查精確的註冊名稱，可以翻第 16 章。名稱存在、腳本讀得進去，都不能證明兩套實作的行為相同。

## 基準版本

本書採用目前查證得到的最新作者主幹 **Google Code SVN r483**（2013-11-14 UTC）。從這份原始碼建置的命令列工具會顯示 **xtal 1.1.0.0**。原始碼固定在 `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`；鏡像的 200 個追蹤檔案中，有 192 個與原封存中相同路徑的檔案逐位元組一致，其餘路徑請見來源紀錄。這不代表某款遊戲用了這個版本，也不排除有未封存的後續開發。

## 哪些是真的跑過

我們在 Linux x86-64 上用 GCC 14.2.0 建置未修改的原始碼。基礎探針 **37/37**（含四個預期錯誤）及精確探針 **7/7** 都符合預期；獨立編譯的 C++ 嵌入範例印出 **42** 和 **9**。原作者測試程式讀了 27 個檔案，第一次保存的紀錄是 **142 通過、3 失敗**，結束碼卻是 0。後續十輪有六輪 143/2、四輪 142/3。這幾輪的兩個 Thread 案例都失敗；`eval.set_local_var` 有時通過、有時失敗，原因未確定。這個測試程式請看明細，不要只看結束碼。

不同證據能回答的問題不一樣。**已實跑**代表在這個建置上記下了輸入和輸出；**原始碼佐證**代表能在固定版本找到註冊或執行路徑；**未驗證**代表這項說法還沒有足夠證據。這裡未驗證 Qt GUI、Windows 工具鏈、啟用執行緒的配置、舊版或任意宿主。API 索引的一列只是帶你找到實作，不會替所有引數和邊界情況背書。

## 章節目錄

- 01. [版本、證據與第一支程式](01-orientation.md)
- 02. [從字元到表示式：名稱、字面值與運算子](02-lexical.md)
- 03. [型別、名稱解析與流程控制](03-state-control.md)
- 04. [函式、方法、Lambda 與引數契約](04-call.md)
- 05. [完整示範：多重回傳不是 Array](05-values.md)
- 06. [類別、物件、屬性與兩個鍵的分派](06-object.md)
- 07. [Array、Map、Set、Range 與 Iterator](07-collections.md)
- 08. [Fiber、例外與可重入的控制流](08-fiber-exception.md)
- 09. [模組、I/O、格式化與序列化](09-io-module.md)
- 10. [標準庫使用指南：字串、數學、XPEG、除錯與工具函式](10-stdlib.md)
- 11. [C++ 嵌入：從初始化到一個真的能呼叫的類別](11-native.md)
- 12. [從剖析器到 VM：讀原始碼與追執行順序](12-vm.md)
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
- 23. [從零學 Xtal：動手執行第一支程式](23-start-course.md)
- 24. [第 2–3 課：名稱、判斷與重複](24-course-values-and-loops.md)
- 25. [第 4–5 課：替處理取名，再把資料與行為放在一起](25-course-functions-and-objects.md)
- 26. [第 6–7 課：暫停、處理錯誤並完成小作品](26-course-fibers-and-project.md)
- 27. [語言實驗：r483 語法與行為的精確規則](27-language-laboratory.md)
- 28. [物件實驗：欄位、繼承、動態名稱與修改](28-object-laboratory.md)
- 29. [C++ 路線 I：值、擁有權與跨語言呼叫](29-native-value-boundary.md)
- 30. [C++ 路線 II：註冊類別、將值回傳給宿主、讀取自己產生的位元碼](30-native-bindings-and-code.md)
- 31. [覆蓋指南：從原作者文件找到可動手的練習](31-teaching-coverage.md)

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

- [教材腳本驗證工具](../verify_curriculum.py)
- [原生 C++ 教材驗證工具](../verify_native_curriculum.py)
- [Doxygen 教學覆蓋表](31-teaching-coverage.md)
