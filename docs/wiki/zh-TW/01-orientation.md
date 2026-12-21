# 版本、證據與第一支程式

[English](../01-orientation.md) · [日本語](../ja/01-orientation.md) · **繁體中文**

這本書談的是Tatsunori Ishibashi的 **Xtal**：一個以 C++ 實作、可以嵌入其他程式的動態腳本語言。不是 Crystal，不假設讀者已經會日文，也不把使用它的遊戲、應用程式或特定移植層視為語言規格。讀它有兩條路：要寫程式，從本章到類別與迭代；要校對另一套直譯器，先做第 5 章多值試驗，再看 Fiber、VM 與驗證章。

### 「最新版」指哪一版？
可取得的作者 Google Code trunk 最後快照標示 r483（2013-11-14），社群整理的 main 是 `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`。四個版本常數為 1、1、0、0；以該提交原始碼新建的 CLI 印出 `xtal 1.1.0.0`。前者是快照來歷，後兩者是可交叉核對的程式事實。整理庫的 Git 提交時間不是語言發行日，也不是作者另發了新版。更老的 0.9.x 行為只在明確標註處比較。[README.md:1–16](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/README.md#L1-L16) [src/xtal/xtal_utility.h:15–21](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_utility.h#L15-L21) [Google Code 原始專案](https://code.google.com/archive/p/xtal-language/)

### 怎麼讀證據
- **實跑**：下文編號對應附錄的自寫探針，或明列的作者測項。此版、此工具鏈、此輸入；不是全版本保證。
- **原碼**：連到固定提交所定義的分支、註冊或測試期望。方法存在不表示示例已在所有平台通過。
- **作者說明**：來自 Doxygen 原稿。可能早於實作，有衝突就列出，不能冒充實測。
- **未驗**：無該環境或證據不足。Wiki 完整度與「所有組態、所有輸入均正確」是兩件事。本書特別列出反例。

### 最短工作迴圈
建立檔案 `hello.xtal`，內容 `println("Hello, Xtal");`，從快照根目錄執行 `bin/xtal.exe hello.xtal`。Linux 也沿用此 .exe 名稱，不表示要用 Wine。`println` 是內建函式；`"text".p` 是送出方法，還會回傳接收者；兩者別當同一個可替換副作用。自己寫實驗請同時保存 stdout、stderr、exit code，不要只用「沒崩潰」判定成功。下載的是原始碼而非本書附送的舊執行檔；重建步驟在驗證章。

```xtal
notes: [2, 5, 8];
total: 0;
notes{ |n| total += n; }
println(total); // 15；自行重打可先看冒號、區塊和方法呼叫
```

這四行有明確的層次：冒號定義局部名稱、Array 保存元素、區塊從集合取值，最後才輸出。它不需要遊戲更新迴圈、時間單位或繪圖 API。`.xtal` 是文字程式；`Code`、序列化格式、GUI debugger 及宿主方法則是另外的層次。[doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) [gcc/xtal.cpp:41–106](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L41-L106)


[回到首頁](README.md)
