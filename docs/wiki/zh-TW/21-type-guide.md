# 內建物件導覽：從問題找到正確方法族

[English](../21-type-guide.md) · [日本語](../ja/21-type-guide.md) · **繁體中文**

本章是索引前的語義查找表。`.foo` 以下代表傳送給物件的零引數調用；`::foo` 表示命名空間／類別成員，不要只因方法同名就假定接收者與參數相同。

### 取型別、比較與轉換
- **Any / Bool / Null / Undefined**：`o.class` 和 `o.get_class` 取得類別，`o.object_name` 是名稱；`o.p` 是觀察用輸出而非強制型別。`==` 比內容與否依類別實作，`===` 才比較同一性。Null 還提供 each 或轉空 Array／Map 的腳本實作，但這不使 undefined 也有完全相同的方法。[src/xtal/xtal_bind.cpp:186–220](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L220) [src/xtal/xtal_bind.cpp:1297–1335](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1297-L1335)
- **Int / Float**：`to_i/to_f/to_s` 的方向應從目標名字閱讀。Int 註冊的 f/F 是向 float 的別名；`times` 是 r483 的內嵌腳本，不能單憑原生函式表宣稱不存在。`Range::CLOSED` 等符號描述邊界，不是內建時間單位。[src/xtal/xtal_bind.cpp:225–309](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L225-L309)
- **String / Text**：String 有 intern/is_interned、is_ch、ascii、length、data_size、cat；`String::match/scan/split` 等部分在腳本層。`Text` 有自身的字串化及序列化入口，用來處理文字對照。多語系資源不能把每個 Text 直接替換為已翻譯 String 而不考慮切換時機。[src/xtal/xtal_bind.cpp:153–184](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L153-L184) [src/xtal/xtal_bind.cpp:590–602](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L590-L602)

### 容器的兩個軸：是否有鍵、是否改原件
- **Array**：新增用 push_front/push_back/insert，移除用 pop_front/pop_back/erase；讀頭尾 front/back 與移除不同。resize/upsize/downsize 改大小，size/length 查詢。slice 取段、splice 取段再移除。join(sep) 算字串，clone 產生新容器。`a(i)` 有對整數的 op_call 綁定，但這不是所有物件都支援的索引縮寫。[src/xtal/xtal_bind.cpp:328–378](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L328-L378) [src/xtal/xtal_array.cpp:283–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L283-L357)
- **Map / Set**：Map 既可 op_at，也可按參數 op_call；缺鍵走 default_value（實作初值 undefined）。assign / append / op_cat_assign 與回新物件的 op_cat 分開查。Set 繼承 Map 且重新定義 each，列舉元素時別假設得到 (key,value)。[src/xtal/xtal_bind.cpp:394–434](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L434) [src/xtal/xtal_map.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp)
- **Arguments**：length/size、ordered_arguments、named_arguments、pairs/each；相同 `[key]` 運算子按 Int 與 String 走不同目標。寫 wrapper 時保留名字，`f(...args)` 不等於把 args.ordered_arguments 轉陣列後傳一個參數。[src/xtal/xtal_bind.cpp:459–490](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L459-L490)
- **Iterator / Iterable**：map=collect、filter=select；有 with_index / with_prev / zip / chain / take / cycle、類 fold 的 inject 與 find。換一個宿主仍應保留順序、提早離開、適當的尾部清理和惰性；只對空集合或單元素確認結果不夠。[src/xtal/xtal_bind.cpp:1690–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1911)

### 執行、反射與錯誤
- **Fun / Lambda / Fiber、NativeFun / NativeMethod**：前者由語言建立，後者通往 C++。不能因為皆可 call 就假設相同引數匹配、this 或執行狀態。Fiber 提供 is_alive/halt/reset，且是 Iterator；ordinary fun 不等於 scheduler。[src/xtal/xtal_bind.cpp:434–462](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L434-L462) [src/xtal/xtal_bind.cpp:597–609](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L597-L609)
- **Frame / Class / Code**：Frame::members/outer；Class::inherited_classes、is_inherited、overwrite、find_near_member（可選次鍵）；Code::filelocal、inspect。列舉直接成員、向祖先搜尋和完整的可調用行為是三項不同觀察。[src/xtal/xtal_bind.cpp:493–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L493-L553)
- **Exception**：message、backtrace、append_backtrace，按 RuntimeError / CompileError / ArgumentError / IOError / YieldError 等辨別。實際錯誤應記「類別＋代碼＋發生階段」，例如同是負例，probe 16 是語法問題，probe 33 是越界才報。[src/xtal/xtal_bind.cpp:802–909](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L909)

### 輸入／輸出、數學與模式比對
- **Stream**：文字 get_s/get_s_all/put_s/print/println/printf；位置或狀態 seek/tell/size/eos；搬移 pour/pour_all；序列化 serialize/deserialize。`get_u16be` 等讀寫顯式端序；`close/flush` 是不同責任。MemoryStream 提供 resize；StringStream、FileStream、壓縮 enc/dec 等有各自的建構需求。[src/xtal/xtal_bind.cpp:610–727](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L727)
- **math**：函式實作有數值特化，max/min 的比較與 random_range 的邊界需看實作，不能自行補一份 Python/C 語意。`math::PI`、`math::E` 是綁定處的浮點常數。[src/xtal/xtal_bind.cpp:929–1101](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L929-L1101)
- **xpeg**：Element 表模式節點，Executor 是消費輸入的狀態物件，可查 captures、prefix、suffix、errors、tree、peek/read 及 bos/eos。不要把 Executor 與每個 match 的字串內容等同；重複掃描時應留意游標已移動。StreamExecutor、IteratorExecutor 是其他輸入來源。[src/xtal/xtal_bind.cpp:1120–1227](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1120-L1227) [src/xtal/xtal_xpeg.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_xpeg.cpp)
- **debug / filesystem**：debug hook 有設定、清除、開關、可觀察狀態；filesystem 提供 open、entries、is_directory。兩者皆包含宿主責任，不承諾某平台一定有 UI、某目錄可以寫。[src/xtal/xtal_bind.cpp:731–782](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L731-L782) [src/xtal/xtal_bind.cpp:902–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L902-L925)

找不到方法時的順序：先查 `16-bindings.md` 中的直接註冊與別名，接著看同型別的 Xemb 段、繼承／委派、編譯條件與是否有作者案例。最後用最短腳本試呼叫記錄結果；「反射剛好沒有印到」本身不能當成證明。


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
