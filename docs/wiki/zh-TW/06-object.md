# 類別、物件、屬性與兩個鍵的分派

[English](../06-object.md) · [日本語](../ja/06-object.md) · **繁體中文**

類別就像用來建立物件的樣板。定義 `class Meter{ + _n; twice{ return _n*2; } }` 後，用 `Meter()` 可以建立一個執行個體。探針 07 先做 `m.n=6`，接著 `println(m.twice)` 印出 `12`。真正儲存數值的是 `_n`；`+ _n` 提供讀取和寫入方法，因此賦值是呼叫 `set_n`，並不是把底層欄位開放給所有程式直接寫入。未標記的方法和以 `_` 開頭的欄位，存取規則不同。若只想公開讀取，或讓讀寫權限不對稱，就分別定義存取方法。原手冊說，子類別或事後加進類別的方法不能直接讀寫原本的欄位。 [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)



可以照探針 07 一步步操作：建立物件、設定屬性，再讀取方法結果與屬性。

```xtal
class Meter{ + _n; twice{ return _n*2; } }
m: Meter();
m.n = 6;
println(m.twice); println(m.n);
```

預期印出兩行：12 和 6。讀回屬性，可以和方法使用的值互相核對。

|寫法|意思|
|---|---|
|`+`／public、`#`／protected、`-`／private|剖析器認得這三組等價的可見性標記。類別內名稱的作用域，以及執行時如何查找方法，都會影響結果。|
|`class B(A){v{return 2;}}`|`B` 繼承 `A`，同時提供自己的 `v`。探針 26 得到 `2`，確認 `B() is A` 成立，也確認 `B::v` 和 `A::v` 不是同一個成員。|
|`initialize`|建構時供初始化的特別方法；作者的範例在子類別中以 `A::initialize(x)` 明確呼叫基底類別的初始化方法。若有多個基底類別，不能把其他語言的方法解析順序套用到 Xtal。|
|`Class::name: value`|定義／擴充成員；這不等於任何已有成員都能任意覆寫。普通 Class、Global、overwrite 等入口不同。|
|`singleton{…}`|作者測試中物件的 class 正是自己；可以定義 `op_call`。不限於單純命名空間。|
來源：[src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### 分清 send、member、動態名字與次鍵
`obj.m` 會向物件送出呼叫，可能執行一個方法；`C::m` 則是取出成員本身。`obj.(expr)` 和 `C::(expr)` 會先算出 `expr` 的值，拿來當成員名稱。「次鍵」讓你進一步區分同名成員。探針 37 定義了 `read#"a"` 和 `read#"b"`：呼叫 `o.read#k` 時，`k` 是 `"b"` 就傳回 `13`，是 `"a"` 則傳回 `8`。若移植時只用名字保存成員，就會遺失其中一個方法。原作者的測試程式也靠次鍵區分 `name#Test` 和 `name#Before`。 [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` 看起來像合理的型別檢查，實跑卻不同：預設命令列工具無法直接找到腳本名稱 `Method`，探針 17 因此報 `XRE1021`。你仍能取出 `B::v`，C++ 中也可能有對應類別。比對實際取得的成員或呼叫結果，比假定某個全域型別名稱一定存在更可靠。

### 覆寫與序列化不是隨便改 class
作者的 `Class::overwrite` 和 `reloaded` 測試示範了一種特定的更新方式：既有執行個體保留原測試欄位、新增欄位，並收到回呼。這不是把 C++ 物件的記憶體整塊換掉。用 `members`、`inherited_classes` 和 `ancestors` 查類別時，各自看到的範圍不同。直接列出成員，不能代表所有繼承、延後註冊或靠次鍵選擇的 API 都已列出。 [test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) · [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) · [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
