# C++ 嵌入：從初始化到一個真的能呼叫的類別

[English](../11-native.md) · [日本語](../ja/11-native.md) · **繁體中文**

### 實跑的最小宿主
附 [wiki_meter.cpp](../native/wiki_meter.cpp) 與 [interop.xtal](../native/interop.xtal)，不是只摘巨集名字。WikiMeter 由 C++ 持有 n 和 add；Xtal 腳本做三件事：用 40 建實例、呼叫 add(2)、把屬性改成 9 再讀回。輸出必須只有 **42** 與 **9** 各一行，stderr 空白，程序狀態 0。這個測項驗證 C++→VM 初始化、建構與 Xtal→C++ 方法／資料成員兩個方向；沒有替其他宿主的物件生命週期背書。

在原始碼副本的根目錄建出靜態函式庫後（先按第 14 章），設定 W 為此 Wiki 目錄的**絕對路徑**：
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```

### 宿主的責任清單
1. **設定**：本例建立 C stdio、POSIX filesystem 與 UTF8ChCodeLib，把指標交給 Setting，再 initialize。這些服務至少活到 uninitialize。原作者 Windows 範例用不同實作，切換平台不是只換類別名稱。[doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **暴露型別**：`XTAL_PREBIND(WikiMeter)` 中 `Xregister(Lib)` 指定名字所在空間，`Xdef_ctor1(int)` 指定建構契約；`XTAL_BIND(WikiMeter)` 中用 `Xdef_var(n)` 與 `Xdef_method(add)` 暴露欄位與方法。本例顯式要求 `cpp_class<WikiMeter>()`。C++ 類別存在不等於腳本 `lib::WikiMeter` 必然存在。[doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **呼叫、取得與型別**：`AnyPtr` 保存語言值；`call` 呼叫手上值、`send` 對特定物件送方法、`send2` 帶次鍵、`member` 取成員。`Xid` 使用 interned name；`to_i/to_s` 是轉換而非物件識別；`ptr_cast<T>` 應檢查結果，不要因顯示字串「像 T」就當型別相容。[doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **錯誤與釋放**：`XTAL_CATCH_EXCEPT(e)` 是檢查 VM 設置的例外，不是 C++ 原生 try/catch 的直接翻譯。本例顯式將它轉成非零 exit，這與上游一般 CLI 故意不同。先離開持有 AnyPtr／CodePtr 的區域，再 uninitialize；不要讓 host 引用在環境解構後存活。
5. **多值／參照**：需要多個結果的 binder 應檢查呼叫端所需數目和何處讀取，不要把腳本的 Values 尾巴擅自變 vector。C++ 端可能用 SmartPtr、xnew、指定管理策略；不是所有原始指標都可交給 Xtal 釋放，邊界須定義誰擁有誰。[doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### 本例刻意沒做的事
未開 GUI、網路、音效或遊戲迴圈，不修改引擎，也沒有為失敗測項偷換巨集；這是最小的「原廠 Xtal 擴充可行」證據。若要新增綁定，建議三層檢驗：腳本能找到名字、能取得預期型別／值、失敗時回傳正確例外。單看 public C++ 符號只證明方法在 native 端存在。


[回到首頁](README.md)
