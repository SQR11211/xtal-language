# 版本、證據與第一支程式

[English](../01-orientation.md) · [日本語](../ja/01-orientation.md) · **繁體中文**

**從未寫過程式？** 從[入門課程第一課](23-start-course.md)開始。它會帶你準備環境、儲存純文字檔、執行程式並看懂輸出。不必先讀完這個參考章。

Xtal 是 Tatsunori Ishibashi 的腳本語言，不是 Crystal。它的直譯器以 C++ 實作，也可以放進宿主應用程式；不過，要跑這本書的例子，不必準備宿主或懂日文。如果已準備好直譯器，可以先跑下面的短例子，再讀到類別與迭代。如果你是來比較直譯器，從第 5 章的多值回傳開始，再看 Fiber、負責執行編譯後指令的虛擬機器（VM），以及驗證方法。遊戲專用的宿主 API 或移植版，並不是 Xtal 本身的規格。

### 「最新版」指哪一版？
Google Code 目前可查到最新的主幹是 r483（2013-11-14），對應的鏡像原始碼固定在 `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`。SVN 版次告訴你用的是哪批檔案；版本則有兩項獨立佐證：原始碼的四個常數是 1、1、0、0，重建的命令列工具也印出 `xtal 1.1.0.0`。匯入 Git 的日期不等於作者發行日期。凡是舊版 0.9.x 的行為，會另外標註。 [README.md:1–16](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/README.md#L1-L16) · [src/xtal/xtal_utility.h:15–21](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_utility.h#L15-L21) · [Google Code 原始專案](https://code.google.com/archive/p/xtal-language/)

### 怎麼讀證據
- **已實跑：** 在這個建置上執行了標明的作者測試或探針，並記下結果。它證明的是這次輸入的行為，不是所有版本的行為。
- **原始碼佐證：** 固定版本的程式碼能指出執行路徑、註冊名稱或測試期望。讀到方法的註冊，不代表範例已在每個平台跑過。
- **作者文件：** 原手冊以 Doxygen 格式撰寫，內容有時早於目前的實作。遇到文件與實跑結果不一致時，本書會指出差別。
- **未驗證：** 缺少所需的環境，或還沒取得足夠證據。也值得跑跑反例：即使一條規則看來合理，只要有一個相反的結果，就得回頭檢查。

### 最短工作迴圈
還沒準備好直譯器，就先照[第一課](23-start-course.md)操作。要完整重現建置與測試時，再看[第 14 章](14-verification.md)。在取出的專案目錄中，把 `println("Hello, Xtal");` 存成 `hello.xtal`，接著在同個目錄執行 `bin/xtal.exe hello.xtal`。預期會看到一整行 `Hello, Xtal`。Linux 版建置出來也叫 `xtal.exe`，不必裝 Wine。`println` 是內建函式，而簡寫 `"text".p` 是對字串呼叫方法，最後傳回原字串。排查問題時，請分開記下標準輸出、標準錯誤與結束碼。程式沒有閃退不代表成功，本書也不附舊版執行檔。

```xtal
notes: [2, 5, 8];
total: 0;
notes{ |n| total += n; }
println(total); // 15；自行重打可先看冒號、區塊和方法呼叫
```

`notes:` 和 `total:` 各定義一個名稱。中括號內三個數字存入 Array，也就是陣列。大括號是區塊，它依序以 `n` 接住各個數字，再加進 `total`。迭代結束後，`println(total)` 會印出 `15`。把這四行存成副檔名為 `.xtal` 的文字檔，照剛才執行 `hello.xtal` 的方式跑就好，不需要遊戲的時鐘或繪圖功能。文字腳本、編譯後的 `Code` 物件、它的序列化形式、圖形除錯器和宿主提供的方法，是不同層的東西。 [doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) · [gcc/xtal.cpp:41–106](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L41-L106)


[回到首頁](README.md)
