# C++ 嵌入：從初始化到一個真的能呼叫的類別

[English](../11-native.md) · [日本語](../ja/11-native.md) · **繁體中文**

### 實跑的最小宿主
嵌入 Xtal，就是讓自己的應用程式啟動 Xtal 執行環境，並選擇要把哪些 C++ 功能交給腳本。這個範例公開 `WikiMeter` 型別，裡面有儲存數字的 `n` 和 `add` 方法。Xtal 腳本以 `40` 建立物件，加上 `2`，把 `n` 改為 `9` 再讀回。預期標準輸出依序是獨立兩行的 `42` 和 `9`，標準錯誤為空，結束碼是 0。這檢查了 C++ 端啟動與建立物件，也測了 Xtal 端的呼叫和屬性存取，不代表其他宿主的物件擁有權或生命週期已驗證。 [wiki_meter.cpp](../native/wiki_meter.cpp) · [interop.xtal](../native/interop.xtal)

請依[第 14 章](14-verification.md)建置靜態函式庫，停留在專案最上層。`W` 指向三語共用的 Wiki 目錄，而不是個別語言的子目錄。照第 14 章把來源與文件一起取出的話，`W="$PWD/docs/wiki"` 就會指到正確位置。下方指令把範例和剛建好的函式庫連結起來。
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```



這是範例宿主實際執行的腳本。依序建立物件、加值、設定屬性，再把它讀出來。

```xtal
m:lib::WikiMeter(40);
println(m.add(2));
m.n=9;
println(m.n);
```

請由範例宿主執行，而不是交給沒有註冊 `WikiMeter` 的普通命令列工具。

### 宿主的責任清單
1. **提供宿主服務。** 此範例用 C stdio、POSIX 檔案系統與 `UTF8ChCodeLib` 物件提供輸入輸出、檔案存取和字元編碼服務，將它們的指標放到 `Setting` 後再初始化。這些物件要一直保留到 `uninitialize`。Windows 範例用的是不同的服務實作，不只是換類別名稱。 [doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) · [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **註冊 C++ 型別，讓腳本找得到。** 在 `XTAL_PREBIND(WikiMeter)` 中，`Xregister(Lib)` 選擇命名空間，`Xdef_ctor1(int)` 公開需要一個整數的建構函式。在 `XTAL_BIND(WikiMeter)` 中，`Xdef_var(n)` 公開屬性，`Xdef_method(add)` 公開方法。範例也明確呼叫了 `cpp_class<WikiMeter>()`。只在 C++ 寫好類別，腳本還不會看到 `lib::WikiMeter`。 [doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) · [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **先分辨要呼叫還是取值。** `AnyPtr` 能保留一個 Xtal 值。`call` 執行呼叫，`send` 對接收者送出訊息，`send2` 另帶次鍵，`member` 則取出成員本身。`Xid` 把名字轉成可重用的內部識別字。`to_i`、`to_s` 是轉換，不是查原本的型別；要查型別適不適用，請看 `ptr_cast<T>`，不要從顯示結果猜。 [doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) · [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **回報錯誤，再依序收尾。** `XTAL_CATCH_EXCEPT(e)` 檢查的是 VM 的例外，並不是照搬 C++ 的 `try`／`catch`。發現例外時，此範例會回傳表示失敗的結束碼，與一般命令列工具不同。`uninitialize` 前就要離開持有 `AnyPtr` 或 `CodePtr` 的作用域，宿主的參照才不會活得比環境還久。
5. **決定要接幾個結果，以及由誰管理。** 函式回傳多個值時，核對呼叫端要接幾格，以及用什麼方式取出每個值。不要默默把 `Values` 的尾端當作 C++ vector。可用 `SmartPtr`、`xnew` 或自訂管理方式，但不是每個原始指標都能交給 Xtal 刪除；請先說清楚各物件由誰釋放。 [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### 本例刻意沒做的事
這個測試沒有開 GUI、連網、使用音訊或啟動遊戲迴圈，也沒有修改引擎或改建置開關掩蓋作者測試的失敗。它只證明能在原生 Xtal 新增並呼叫一種 C++ 型別。新增綁定時，要檢查腳本找不找得到名稱、值和型別是否正確，以及錯誤輸入時是否按預期失敗。C++ 符號存在，只能說明原生端有這個名稱。


[回到首頁](README.md)
