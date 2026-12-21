# 內建物件導覽：從問題找到正確方法族

[English](../21-type-guide.md) · [日本語](../ja/21-type-guide.md) · **繁體中文**

手上已經有個值，卻不知道該用哪種操作時，可以先看本章。`.foo` 會對接收者送出不帶引數的呼叫，`::foo` 則指向類別或命名空間裡的成員。即使名字相同，適用的值或引數也可能不一樣。找到型別之後，再用宣告索引追查實作。

### 取型別、比較與轉換
- **Any／Bool／Null／Undefined。** 要找值所屬的類別，用 `o.class` 或 `o.get_class`。`o.object_name` 給出名稱，`o.p` 印出值，兩者都不轉換型別。`==` 可能依各型別自己的規則比較內容，`===` 則檢查是不是同一個值或物件。`Null` 有以腳本實作的 `each`，也能轉成空陣列或空 Map；不能因此認定 `undefined` 支援相同操作。 [src/xtal/xtal_bind.cpp:186–220](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L220) · [src/xtal/xtal_bind.cpp:1297–1335](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1297-L1335)
- **Int／Float。** 想轉成整數、浮點數或字串時，依序用 `to_i`、`to_f` 或 `to_s`。`Int` 的 `f` 和 `F` 也是轉成 Float 的別名。要找 `times`，除了原生方法表，也要看內嵌 Xtal 定義。`Range::CLOSED` 等常數是在說範圍包含哪些端點，不是時間單位。 [src/xtal/xtal_bind.cpp:225–309](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L225-L309)
- **String／Text。** `String` 提供 `intern`、`is_interned`、`is_ch`、`ascii`、`length`、`data_size` 和 `cat`，而 `match`、`scan` 和 `split` 有些處理來自腳本。`Text` 有自己的翻譯文字轉換和序列化掛鉤。先查應在何時換譯文，再決定是否能用已經套好翻譯的 `String` 取代每個 `Text`。 [src/xtal/xtal_bind.cpp:153–184](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L153-L184) · [src/xtal/xtal_bind.cpp:590–602](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L590-L602)

### 容器的兩個軸：是否有鍵、是否改原件
- **Array。** `push_front`、`push_back`、`insert` 新增項目；`pop_front`、`pop_back`、`erase` 移除項目；`front` 和 `back` 只讀兩端。`resize`、`upsize` 和 `downsize` 會改大小，`size`、`length` 只查大小。`slice` 複製一段內容，`splice` 還會把那段從原陣列移除。`join(sep)` 產生字串，`clone` 建立新容器。陣列可寫成 `a(i)`，是因為有接收整數的 `op_call`，並不是所有物件都能這樣取索引。 [src/xtal/xtal_bind.cpp:328–378](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L328-L378) · [src/xtal/xtal_array.cpp:283–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L283-L357)
- **Map／Set。** Map 用 `op_at` 或 `op_call` 依鍵取值，缺鍵則給 `default_value`，一開始是 `undefined`。會更新原物件的 `assign`、`append` 和 `op_cat_assign`，與傳回新物件的 `op_cat` 不同。Set 繼承 Map，但覆寫了 `each`，所以迭代時不一定會傳出 `(key,value)` 配對。 [src/xtal/xtal_bind.cpp:394–434](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L434) · [src/xtal/xtal_map.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp)
- **Arguments。** `length` 和 `size` 查數量；`ordered_arguments` 與 `named_arguments` 取不同類型的輸入，`pairs` 或 `each` 則可迭代。用 `Int` 鍵和 `String` 鍵做索引，會走不同路徑。轉呼叫時，`f(...args)` 能保留具名引數；只拿 `args.ordered_arguments` 轉成一個陣列傳進去，就不會保留名稱。 [src/xtal/xtal_bind.cpp:459–490](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L459-L490)
- **Iterator／Iterable。** `map` 是 `collect` 的別名，`filter` 是 `select` 的別名。要調整取值過程，可查 `with_index`、`with_prev`、`zip`、`chain`、`take`、`cycle` 等方法。`inject` 累積結果，`find` 尋找符合的項目。移植時要測順序、提早離開、清理，以及是否等到需要時才執行；只拿空輸入或單一項目，測不出所有差異。 [src/xtal/xtal_bind.cpp:1690–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1911)

### 執行、反射與錯誤
- **Fun／Lambda／Fiber；NativeFun／NativeMethod。** 前三種是 Xtal 語言本身提供的可呼叫物件，後兩種用來跨到 C++。都能呼叫，不代表參數配對、`this` 或保存的狀態相同。Fiber 同時是 Iterator，提供 `is_alive`、`halt` 和 `reset`。普通的 `fun` 不會自己替你排程。 [src/xtal/xtal_bind.cpp:434–462](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L434-L462) · [src/xtal/xtal_bind.cpp:597–609](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L597-L609)
- **Frame／Class／Code。** `Frame` 可以查 `members` 和 `outer`。`Class` 提供 `inherited_classes`、`is_inherited`、`overwrite`，以及可選擇傳入次鍵的 `find_near_member`。`Code` 則有 `filelocal`、`inspect`。列出直接成員、向上找基底類別，以及實際呼叫方法，是三件不同的事。 [src/xtal/xtal_bind.cpp:493–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L493-L553)
- **Exception。** `message` 可讀錯誤說明，`backtrace` 可查呼叫紀錄，`append_backtrace` 可補上紀錄。`RuntimeError`、`CompileError`、`ArgumentError`、`IOError`、`YieldError` 是不同類別；排查時把類別、錯誤代號與出錯階段一起記下來。探針 16 在剖析時失敗，探針 33 則是讀取無效索引時失敗。 [src/xtal/xtal_bind.cpp:802–909](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L909)

### 輸入／輸出、數學與模式比對
- **Stream。** 文字操作有 `get_s`、`get_s_all`、`put_s`、`print`、`println` 和 `printf`。查位置或狀態用 `seek`、`tell`、`size`、`eos`。`pour` 和 `pour_all` 搬資料，`serialize` 與 `deserialize` 保存和重建物件資料。`get_u16be` 等方法可明確指定位元組順序。關閉串流不等於把緩衝資料送出。`MemoryStream` 可改大小；`StringStream`、`FileStream` 與壓縮包裝的建構引數不同。 [src/xtal/xtal_bind.cpp:610–727](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L727)
- **math。** 先看各種數值的實作，再判斷 `min`、`max` 和 `random_range` 對各種輸入與端點的處理是否跟 Python 或 C 一樣。綁定中的 `math::PI` 和 `math::E` 是浮點常數。 [src/xtal/xtal_bind.cpp:929–1101](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L929-L1101)
- **xpeg。** `Element` 是文法節點，`Executor` 則會逐步消耗輸入，提供擷取文字、前後未比對部分、錯誤、樹狀結果，以及 `peek`、`read`、`bos`、`eos` 等操作。執行器不是單次字串比對的結果；連續掃描會移動游標。`StreamExecutor` 和 `IteratorExecutor` 讀取的輸入來源不同。 [src/xtal/xtal_bind.cpp:1120–1227](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1120-L1227) · [src/xtal/xtal_xpeg.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_xpeg.cpp)
- **debug／filesystem。** 除錯掛鉤可以設定、開啟、關閉，也能查目前狀態。`filesystem` 提供 `open`、`entries` 和 `is_directory`。兩類功能都要看宿主實際提供什麼；看得到名稱不保證有 GUI，也不保證目錄能寫入。 [src/xtal/xtal_bind.cpp:731–782](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L731-L782) · [src/xtal/xtal_bind.cpp:902–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L902-L925)

方法似乎不見了，可以先去第 16 章查直接宣告或別名，再查內嵌 `Xemb` 定義、繼承或委派的成員，以及建置條件。作者測試也可能留有實際用法。最後，用最短的程式呼叫一次。某次反射列舉沒有出現，不代表你一定無法存取那個成員。


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
