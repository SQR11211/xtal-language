# 精確參考：優先序、成員派發與標準庫契約

[English](../22-precision.md) · [日本語](../ja/22-precision.md) · **繁體中文**

試過基本語法之後，或遇到腳本讀得進去、結果卻看不懂時，可以翻本章。A01–A07 是可在同一支未修改的命令列工具中分別執行的小程式，用來區分實際的 Xtal 行為與看起來相似的其他實作。

## 1. 優先序與結合性（由強到弱）

優先順序決定先把哪些運算組在一起；結合規則則處理像 `a-b-c` 這種同級運算連在一起時，要從哪邊開始分組。下表的數字來自作者手冊，不是指令或語法樹的編號。剖析器也另外區分成員和命名空間存取，並在較低的層級處理條件式與 catch 表示式；舊表未全列出。拿不準時直接加括號，不需要套用其他語言的規則。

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

探針 A04 每呼叫一次 `f()` 就會改變計數值。`once(10)+f()` 只記住 `10`，所以先得到 `11`、再得到 `12`。`once (10)+f()` 記住的是總和，所以得到兩次 `13`。探針 16 是另一種情況：空白暗示的分組和一般優先順序衝突，編譯會報 `XCE1028`。

來源：[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](../advanced/A04-once-spacing.xtal)

## 2. 運算子派發：接收者、方向與結果

「接收者」就是用來找出要呼叫哪個方法的值。即使是看似普通的比較，接收者也不一定寫在左邊。下表說明語意上該用哪個方法與後備路徑，不表示每次比較基本型別都必須呼叫腳本方法。編譯器會在指令中指定運算元順序、以及按真或假走哪個分支；VM 可以對基本值走快速路徑。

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

探針 A07 替帶有識別記號的物件註冊 `op_lt` 和 `op_in`，次鍵用類別本身。方法各自印出接收者並傳回真。`a>b` 印出 `b`、`true`；`a<=b` 印出 `b`、`false`；`a in b` 印出 `a`、`true`。記錄接收者能抓出只看布林結果時容易漏掉的左右顛倒。探針 A05 檢查另一件事：`(1..3)` 是 `IntRange`，而且兩種半開範圍都有正確的種類常數。

來源：[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](../advanced/A05-range-kind.xtal) · [A07-compare-receivers](../advanced/A07-compare-receivers.xtal)

## 3. 可見性、靜態參照、動態派發與次鍵

存取標記用來限制哪裡可以使用成員。依作者說明，`+`／`public` 允許外部存取，`#`／`protected` 限此類別或子類別的方法使用，`-`／`private` 則限宣告它的類別。以 `_` 開頭的執行個體欄位另有限制：原始名稱只屬於定義它的類別本體。`+_x` 會公開讀取方法 `x` 與寫入方法 `set_x`，但不代表子類別能直接碰 `_x`。要讓讀寫有不同權限，請分開撰寫存取方法。

|問題|寫法與反例|
|---|---|
|會呼叫這個類別定義的方法，還是子類別覆寫的方法？|在 `A` 裡，`value()` 在定義處的作用域找名稱；`this.value()` 則對實際的執行個體送出呼叫。探針 A01 的 `A` 傳回 `11`，`B` 覆寫為 `22`，因此 `B().fixed` 仍得 `11`，而 `B().virtual_value` 得 `22`。|
|成員不存在時會怎樣？|`C::name` 取出成員，`o.name` 送出呼叫。選用寫法 `C::?name` 和 `o.?name()` 找不到成員時會得到 `undefined`。探針 A03 先確認兩種缺少成員的情況，再捕捉一個已存在的方法從本體內丟出的例外。選用語法不會吞掉這種例外。|
|怎麼動態計算名稱，或用類別當次鍵？|用 `.(expr)` 或 `::(expr)` 中的括號算出主名稱。次鍵若是類別，也可能配對到它的祖先。探針 A02 定義了 `route#A`；當 `B(A)` 時，用 `route#B` 找到它，得到 `13`。這裡查的是次鍵自己的祖先，而不是接收者的基底類別。|

來源：[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](../advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](../advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](../advanced/A03-optional-errors.xtal)

## 4. 標準庫代表方法的契約與錯誤行為

|呼叫|回傳／副作用／邊界|
|---|---|
|`a.slice(start,n:1)`|複製 `n` 個元素到新 Array，不改動 `a`。`n=0` 時會先回傳空 Array，不檢查 `start`。數量是負數，或非空取樣範圍超出陣列，就會出現索引錯誤。|
|`a.splice(start,n:1)`／`a[-1]`|`splice` 會回傳切出的內容，並從 `a` 刪除。有效的負索引從尾端數回來。探針 A06 用 `slice` 讀到 `2`，原陣列仍印成 `123`；用 `splice` 取出 `2`，原陣列只剩 `13`；`[-1]` 得到 `3`。探針 33 的無效索引會報 `RuntimeError XRE1020`。|
|`m[key]`／`m.default_value=v`|存在取值，否則取當前缺鍵預設；改預設不產生鍵。A06 的新 map 對 absent 回 9、size 仍 0。初始缺鍵是 undefined。|
|`it.take(times)`／`it.inject(init,fn)`|數量為零或負數時，`take` 傳回 `null`；否則傳回一個取到指定數量或輸入結束就停止的 Fiber。`inject` 依序用 `fn(accumulator,item)` 處理項目，每次把結果交給下一次。沒有輸入時則傳回 `init`。|
|`it.select(pred)`／`it.collect(conv)`|內嵌定義均回惰性 Fiber。select 產生 pred 為真的原項，collect 產生 conv(item)，別名各為 filter／map。結果可被消耗，不等於改掉原資料。|

本章說明的是挑選過的方法行為，不是每個註冊函式的完整規格。第 16 章的 788 列索引還包含註冊、建構函式、別名與註記。要查其他方法，可先從索引找到實作，再以實際要用的引數寫法、輸入和建置做驗證。

來源：[src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](../advanced/A06-container-effects.xtal)

要重跑這七個檢查，請先完成第 14 章的準備，再執行 `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced`。保存的執行紀錄中，七個結果全都符合預期。這證明的是這批輸入與這個建置，不是表中所有組合。

[回到首頁](README.md)
