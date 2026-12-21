# C++ 路線 I：值、擁有權與跨語言呼叫

[English](../29-native-value-boundary.md) · [日本語](../ja/29-native-value-boundary.md) · **繁體中文**

這條路線是選讀。[Xtal 入門課](23-start-course.md)不需要 C++，但這裡會讀一支小型 C++ 程式，請先具備指標、物件生命週期、基本函式呼叫，以及把函式庫連結進程式的概念。[第一個嵌入範例](11-native.md)公開單一型別。本實驗往前一步，把宿主與腳本當作明確的介面，分別檢查兩端。

## 執行完整範例

請準備未改動的 r483 原始碼，依[第 14 章](14-verification.md)在 Linux 上備妥工具，以 `make -C gcc -j4 xtal` 建置靜態函式庫。`W` 設為這份 Wiki 所在的絕對路徑；原始碼和文件可以從不同的 checkout 取得。驗證工具編譯並連結[原生宿主](../native/course_contracts.cpp)，再跑[一支可信腳本](../native/course_return.xtal)。它只在暫存目錄讀回自己剛生成的位元碼，最後比對[精確輸出](../native/course_native_expected.txt)。不執行舊下載檔，也不接受從外部拿到的任意位元碼。

```sh
python3 "$W/verify_native_curriculum.py" "$PWD"
```

指令的第二個引數是原始碼 checkout 所在資料夾。若用 `$PWD`，要在該資料夾執行。驗證工具會印出宿主實際產生的資料，並核對結束碼與標準錯誤為空。若報告某階段出錯，範例會先停下來，不把失敗的編譯、呼叫或型別轉換當成成功。這個實驗實跑的是 Linux x86-64 的 GCC 建置，未驗證 Windows、其他編碼與啟用執行緒的宿主。

## 啟動與關閉執行環境時，不留下失效參照

`Setting` 原本就有預設值：空的執行緒、輸入輸出和檔案系統服務，以及 C 標準配置器和 UTF-8 字元處理。此範例選用可工作的 C stdio、POSIX 檔案系統，也明確設定 UTF-8。服務物件要活到 `uninitialize()`。請注意 `main` 呼叫 `exercise(...)` 的結構：區域的 `AnyPtr`、`CodePtr` 和串流參照先離開作用域，才關執行環境。把 C++ 指標或串流介面交給腳本，不會自動轉移擁有權。若只評估記憶體中的表示式，並不需要為此提供可用的檔案系統。

`bind_error_message()` 掛上錯誤訊息表，不會因此啟用例外，也不會把無效腳本變成有效。本範例用日文 UTF-8 的訊息標頭，因此診斷文字可能已本地化。排查時應同時記下穩定的錯誤代號或類別，以及在哪個階段出錯，不要只比對翻譯後的句子。在 `compile(...)` 或 `call(...)` 之後，`XTAL_CATCH_EXCEPT(error)` 檢查 VM 尚待處理的錯誤，而不是 C++ 自己的例外處理。一般 r483 命令列工具可能印完錯誤仍結束碼 0；這個宿主遇上非預期錯誤則回傳非零。

來源：[doc/usedoc.cpp:27–126](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L126) · [src/xtal/xtal_environment.cpp:509–529](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L509-L529) · [gcc/xtal.cpp:68–104](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L104)

## AnyPtr、值的轉換及實際型別檢查

`AnyPtr` 是 Xtal 的通用智慧控制代碼（`SmartPtr<Any>` 的別名），不是可以亂指向任意記憶體的 C++ 指標。範例用整數、浮點值以及經 `Xs(...)` 包裝的字串字面值初始化。`to_i()`、`to_f()` 和 `to_s()` 是要求 Xtal **轉換**值。部分轉換可能呼叫腳本方法並產生例外，所以要分開檢查回傳值與是否有例外。能將值轉為字串，不代表它原本的型別就是 String。

要確認值原本是不是某個型別，用 `ptr_cast<T>`。它檢查型別是否相容，不合時傳回空的型別化控制代碼。這個例子把字串轉成對應代碼後仍能用 `north`，把整數拿去做同樣的轉型則取得空值。它的宣告回傳 const 參照；需要留著時，可複製進區域的 `StringPtr`。使用 `c_str()` 時，請讓 StringPtr 繼續活著；原始的 `const char_t*` 只是指向字串儲存區，不會保住字串。`unchecked_ptr_cast<T>` 刻意跳過檢查，只有你已經掌握實際型別與生命週期時才使用。

```cpp
    AnyPtr integer = 9;
    AnyPtr floating = 2.5f;
    AnyPtr original_text = Xs("north");
    StringPtr rendered = original_text->to_s();
    StringPtr checked_text = ptr_cast<String>(original_text);
    StringPtr wrong_type = ptr_cast<String>(integer);
    std::printf("types:%d,%.1f,%s,%s,%s\n", (int)integer->to_i(), (double)floating->to_f(),
            rendered->c_str(), checked_text ? "string" : "absent", wrong_type ? "string" : "absent");
```

來源：[doc/usedoc.cpp:144–201](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L201) · [src/xtal/xtal_cast.h:151–174](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_cast.h#L151-L174)

## 由 Xtal 管理的物件、索引與迭代

`xnew<T>(...)` 建立由 Xtal 管理的物件，回傳 `SmartPtr<T>`。範例用 `xnew<Array>(2)` 建好兩格 Array，寫入這兩格，再用 `push_back` 放進第三個。宿主不必對這個控制代碼做 `delete`，但在結束執行環境之前要放掉手上的智慧控制代碼。用自訂釋放器管理原始儲存區，是另一種擁有權做法；採用前應先讀作者範例並核對型別行為。

C++ 的 `Array::at`、`set_at` 要由呼叫端確認 `0 <= index < size`。底層操作有斷言，但那不是發行配置會回報錯誤的保證，請勿傳入無效索引。腳本用的 `op_at` 與 `op_set_at` 則會處理有效的負索引，無效時回報錯誤。範例刻意只用有保護的 `op_at(99)` 測越界，得到 `RuntimeError`。`Map::at` 走的是依鍵查找，缺鍵給預設值。範例把預設改成 7，但元素數仍是 1。

`Xfor(value, a)` 每一輪取一個值。它提供 C++ 區域變數 `first_step`，讓範例只在第二項以後印逗號。到 20 時用 `break` 停下，所以不印 30。`Xfor2(key, value, m)` 同時取得鍵和值，不要從單一項目的 Map 就推論完整排序保證。這是 C++ 巨集，不是 Xtal 語法；在其中用的是 `value->to_i()` 等 C++ 呼叫寫法。

```cpp
    ArrayPtr a = xnew<Array>(2);
    a->set_at(0, 10);
    a->set_at(1, 20);
    a->push_back(30);
    std::printf("array-at:%d\n", (int)a->at(1)->to_i());
    std::printf("array-each:");
    Xfor(value, a) {
        if (!first_step) std::printf(",");
        std::printf("%d", (int)value->to_i());
        if (value->to_i() == 20) break;
    }
```

來源：[doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [doc/usedoc.cpp:252–297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L252-L297) · [src/xtal/xtal_macro.h:20–41](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_macro.h#L20-L41) · [src/xtal/xtal_array.h:104–119](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L104-L119) · [src/xtal/xtal_array.h:353–375](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L353-L375) · [src/xtal/xtal_array.cpp:285–295](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L285-L295) · [src/xtal/xtal_map.cpp:26–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L26-L46)

## 呼叫值、對接收者送出呼叫，或只取成員

`compile(text)` 建立 `CodePtr`，不會直接執行。範例的輔助函式先確認有取得 Code，才呼叫它。第一段字串傳回一個函式；`call(5)` 只給位置引數得到 52，`call(5, Xnamed(b, 9))` 也指定選用的具名引數，所以得到 59。`send(Xid(length))` 在目標 Array 上呼叫 `length`，得到 3；`Xid` 將名稱內部化以供查找。`send2(Xid(distance), Xs("west"))` 另外帶上次鍵，傳回 18。旁邊 `member` 的測試只查一個不存在的成員，得到 `undefined`；不能把這個單純的未命中推廣成自動載入或宿主掛鉤絕不會出例外。

```cpp
    AnyPtr script_function = eval_source("return fun(a,b:2){ return a*10+b; };");
    if (report_unexpected("compile functions")) return 13;
    AnyPtr positional = script_function->call(5);
    AnyPtr named = script_function->call(5, Xnamed(b, 9));
    AnyPtr receiver_list = a;
    AnyPtr length = receiver_list->send(Xid(length));
    std::printf("call:%d,%d,send-length:%d\n", (int)positional->to_i(), (int)named->to_i(),
            (int)length->to_i());
    AnyPtr choices = eval_source("class Route{ distance#\"east\"{ return 12; } distance#\"west\"{ return 18; }} return Route();");
    if (report_unexpected("compile routes")) return 14;
    AnyPtr result = choices->send2(Xid(distance), Xs("west"));
    AnyPtr missing = choices->member(Xid(no_such_member));
    std::printf("send2:%d,member-absent:%s\n", (int)result->to_i(), is_undefined(missing) ? "undefined" : "other");
    if (report_unexpected("member lookup")) return 15;
```

來源：[doc/usedoc.cpp:128–142](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L128-L142) · [doc/usedoc.cpp:227–251](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L251) · [src/xtal/xtal_any.cpp:29–60](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_any.cpp#L29-L60)

[接著看原生註冊與可信位元碼往返](30-native-bindings-and-code.md)。

[Wiki 目錄](README.md)
