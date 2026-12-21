# 類別、物件、屬性與兩個鍵的分派

[English](../06-object.md) · [日本語](../ja/06-object.md) · **繁體中文**

`class Meter{ + _n; twice{ return _n*2; } }` 定義可建立物件的類別；`m:Meter(); m.n=6; println(m.twice);` 印 12（probe 07）。`_n` 是該 class 體所宣告的實例槽；沒修飾的普通方法和沒修飾的底線欄位不可混談。`+ _n` 建立可見 getter 與 setter；`m.n=6` 編為傳送 set_n，這不是讓外部自由取原始欄位。要做唯讀／不同存取權限，就各自定義目標方法。作者說實例欄位也不能從子類別方法或類別結束後才補上的方法直接按名字存取。[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)

|寫法|意思|
|---|---|
|`+`／public、`#`／protected、`-`／private|parser 的三組等價可見性標記。類內自行定義的 scope 和執行時方法查找都會影響結果。|
|`class B(A){v{return 2;}}`|B 沿用 A，並覆寫 v。探針 26 的 B().v = 2、B() is A 為真，原始成員 B::v 與 A::v 不是同一物件。|
|`initialize`|建構時供初始化的特別方法；作者的顯式子類初始化範例使用 `A::initialize(x)`。有多基底時不要擅用另一語言的 MRO。|
|`Class::name: value`|定義／擴充成員；這不等於任何已有成員都能任意覆寫。普通 Class、Global、overwrite 等入口不同。|
|`singleton{…}`|作者測試中物件的 class 正是自己；可以定義 `op_call`。不限於單純命名空間。|
[src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### 分清 send、member、動態名字與次鍵
`obj.m` 是 send；`C::m` 是獲取成員；`obj.(expr)`、`C::(expr)` 則讓名字本身在執行時決定。成員還可帶第二個鍵。probe 37 在同類別同主名 read 下分兩個方法：`read#"a"`、`read#"b"`；`o.read#k` 在 k 為 b 時返回 13，a 的分派返回 8。這不是「只有函式名稱」的字典；把 (主鍵,次鍵) 攤為一個名字會漏掉其中之一。作者測試框架 `name#Test` 和 `name#Before` 也依次鍵反射。[doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` 看似合理，但本次預設 CLI **沒有公開 Method 這個可直接查到的名稱**，probe 17 實得 XRE1021。這不否定 C++ 中存在對應類別，也不是說方法不能被取出。可以比較已取到的成員、檢查接收者與分派結果，而不要為了判型發明內建全域名稱。

### 覆寫與序列化不是隨便改 class
r483 有 Class::overwrite 與 `reloaded` 測例，作者測試對已存在物件保留 test 欄位、加入新欄位並回調。這是特定支持路徑，不是把 C++ 物件記憶體直接換掉。`Class::members`、`inherited_classes`、`ancestors` 應分開看：本類的直接成員列表不是含祖先、延遲綁定、次鍵的全部 API。[test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[精確規則、反例與證據](22-precision.md)

[回到首頁](README.md)
