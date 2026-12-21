# 精確參考：優先序、成員派發與標準庫契約

[English](../22-precision.md) · [日本語](../ja/22-precision.md) · **繁體中文**

以下專門處理「看起來等價、執行卻不同」的情況。`A01–A07` 是可各自執行的程式，不是從另一個移植版倒推的結果。使用未修改的作者 CLI。

## 1. 優先序與結合性（由強到弱）

下表的數字是作者手冊的層級，不是 opcode 或 AST 常數。實作另區分 member／namespace，低優先群還有三元、catch 表達式等，舊表並沒有替每一種構文編號。混合書寫時應用括號明示，不應套別種語言的規則。

|層級|結合性|形式與解讀|
|---|---|---|
|15|左|傳送 `a.b`、索引 `a[b]`、呼叫 `a()`、範圍、陣列／Map 轉換 `a[]`／`a[:]`。|
|14|右|前綴 `+ - ~ !`。|
|13|左|乘、除、餘 `* / %`。|
|12|左|加減；r483 的中綴串接 `~` 也與 ADD 同層。|
|11|左|位移 `<< >> >>>`。|
|10|左|`== != === !== < > <= >= is !is`；parser 的 `in !in` 亦在此處，別假定等同 Python 的數學式串接比較。|
|9→8→7|各自左結合|依序位元 AND、XOR、OR。|
|6→5|各自左結合|邏輯 AND、OR。短路且回傳所選運算元值。|
|0 特例|右|`once a`。緊貼括號與空格可改變第一次求值的範圍。|

A04 每調一次 f 就加一；`once(10)+f()` 兩次得到 11、12；`once (10)+f()` 兩次得到 13、13。前者快取 10，後者快取總和。負例 16 又是另一種情況：空白暗示的優先級衝突可能報 XCE1028。

[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](../advanced/A04-once-spacing.xtal)

## 2. 運算子派發：接收者、方向與結果

下表是語義派發／回退說明，不是說基本型別的最佳化路徑一定會調到腳本方法。編譯器先決定比較的運算元順序、真假分支，VM 可能使用快路徑。

|運算|處理|
|---|---|
|前綴 `+a -a ~a`、轉換 `a[] a[:]`|a 作接收者：op_pos/op_neg/op_com、op_to_array/op_to_map。|
|`+ - ~ * / %`|a 收、b 當參數；依次 op_add/sub/cat/mul/div/mod。|
|位元與位移|a 收：op_and/op_or/op_xor/op_shl/op_shr/op_ushr。|
|`a==b`／`a!=b`|a.op_eq(b) 或反向真假分支；同一性有獨立 VM 指令，與此不同。|
|`a<b`／`a>b`|a.op_lt(b)／**b.op_lt(a)**。|
|`a<=b`／`a>=b`|**!b.op_lt(a)**／!a.op_lt(b)。|
|`a in b`／`a !in b`|**a.op_in(b)** 或其否定。不是對 b 送 contains(a)。|
|索引與範圍|a[b] 走 op_at；賦值走 op_set_at。範圍是把 op_range(b,kind) 送給 a，不做布林否定；舊原稿表的 ! 與 VM 和 A05 結果不合。|
|複合代入|++/-- 走增減入口；算術、位元與位移指定有 op_*_assign 類入口。勿任意改寫屬性／索引接收者的求值，getter 可能有副作用。|

A07 用有名字的類別與類別次鍵註冊 op_lt/op_in，方法印接收者後回真。a>b 印 b、true；a<=b 印 b、false；a in b 印 a、true。只查算出的純量可能漏掉左右派反。A05 檢查 (1..3) 確是 IntRange 及兩種半開 kind 常數。

[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](../advanced/A05-range-kind.xtal) · [A07-compare-receivers](../advanced/A07-compare-receivers.xtal)

## 3. 可見性、靜態參照、動態派發與次鍵

+/public 對外，#/protected 給自身／繼承類別的方法，-/private 給宣告它的類別，這是原稿列出的成員規則。底線欄位另外受宣告類別的詞法限制。+_x 生成 getter x 與 setter set_x，不等於讓子類直接碰原始 _x。不同讀寫權限要分開定義。

|問題|寫法與反例|
|---|---|
|類別內的名字或執行時覆寫？|A 內 `value()` 詞法解析，`this.value()` 對實體派發。A01 讓 A 回 11、B 覆寫回 22，故 B().fixed 得 11，B().virtual_value 得 22。|
|取成員還是呼叫？不存在怎麼辦？|`C::name` 取成員，`o.name` 傳送。可選 `C::?name`／`o.?name()` 遇缺席回 undefined；A03 兩種都測，且**存在的**方法內 throw 仍可在外層 catch，不會被吞掉。|
|動態主名，還是以類別當次鍵？|主名運算可寫 .(expr) 或 ::(expr)。類別次鍵也可命中祖先：A02 定義 route#A，B(A) 傳 route#B 仍得 13，並不是在找接收者自身的父類。|

[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](../advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](../advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](../advanced/A03-optional-errors.xtal)

## 4. 標準庫代表方法的契約與錯誤行為

|呼叫|回傳／副作用／邊界|
|---|---|
|`a.slice(start,n:1)`|回傳 n 個元素的新 Array，不改原件；n=0 先於驗 start 回空陣列，負 n 或非空範圍超界報錯。|
|`a.splice(start,n:1)`／`a[-1]`|splice 回傳切下段並從原件刪除；有效負索引從尾端算。A06：slice 得 2、原 123，splice 得 2、原 13，[-1] 得 3。33 的無效索引報 RuntimeError XRE1020。|
|`m[key]`／`m.default_value=v`|存在取值，否則取當前缺鍵預設；改預設不產生鍵。A06 的新 map 對 absent 回 9、size 仍 0。初始缺鍵是 undefined。|
|`it.take(times)`／`it.inject(init,fn)`|take 在非正數回 null，正數回 Fiber，取到數量或來源結束即停。inject 對來源呼叫 fn(累積,項目)，回最終累積值，空列回 init。|
|`it.select(pred)`／`it.collect(conv)`|內嵌定義均回惰性 Fiber。select 產生 pred 為真的原項，collect 產生 conv(item)，別名各為 filter／map。結果可被消耗，不等於改掉原資料。|

這是**代表性行為契約**，不是 788 份完整方法規格。第 16 章的 788 行包含註冊、建構器、別名和注記。需要某項未逐述的契約時，應從索引追到實作，再用實際參數、輸入、組態驗證。

[src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](../advanced/A06-container-effects.xtal)

另有 A01–A07 共 7 個進階探針，皆與預期輸出相符。指令 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`，見第 22 章。

[回到首頁](README.md)
