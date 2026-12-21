# 精密リファレンス：優先順位、分派、ライブラリ契約

[English](../22-precision.md) · **日本語** · [繁體中文](../zh-TW/22-precision.md)

基本の構文を試した後や、読み込めるのに結果が説明できないときに、この章を読む。A01〜A07 は、無改変の同じ CLI で個別に実行できる小さなプログラムである。他の処理系と似たように見える規則と、実際に起きる動作を区別するために使う。

## 1. 優先順位と結合性（強い順）

優先順位は、どの演算が先にまとまるかを決める。結合規則は、たとえば `a-b-c` のように同じ優先順位が続くときに、どちらからまとまるかを決める。表の番号は作者の文書に由来し、命令や構文木の番号ではない。構文解析器はメンバーと名前空間へのアクセスを分け、条件式と catch 式にも下位の段階を持つ。古い表にはすべて載っていないので、別の言語の規則を仮定するより括弧で意図を示すとよい。

|階層|結合|形式と解釈|
|---|---|---|
|15|左|送信 `a.b`、添字 `a[b]`、呼出 `a()`、範囲、配列／Map 化 `a[]`/`a[:]`。|
|14|右|前置 `+ - ~ !`。|
|13|左|乗算・除算・剰余 `* / %`。|
|12|左|加減。r483 は中置の文字列等の結合 `~` も ADD と同じ階層。|
|11|左|シフト `<< >> >>>`。|
|10|左|`== != === !== < > <= >= is !is`、構文解析器では `in !in` も同位。Python と同じ連鎖比較にはならないと考え、必要なら括弧で分ける。|
|9→8→7|各左|順にビット AND、XOR、OR。|
|6→5|各左|論理 AND、次に OR。短絡し、オペランドの値を返す。|
|0・特例|右|`once a`。括弧の前の空白の有無が保存対象の式を変える。|

プローブ A04 の `f()` は呼ぶたびにカウンターを変える。`once(10)+f()` は `10` だけを記憶するので `11`、`12` と変わる。`once (10)+f()` は和を記憶するので `13` が二回返る。一方、プローブ 16 は空白で見えるまとまりが通常の優先順位に反した例で、コンパイル時に `XCE1028` が出る。

出典：[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](../advanced/A04-once-spacing.xtal)

## 2. 演算子分派：レシーバ、方向、結果

*受け手* は、メソッドを選ぶ基準になる値である。比較演算の左側に書かれている値が、いつも受け手とは限らない。この表は意味上のメソッドと代替経路を示す。基本値の比較でも必ずスクリプトのメソッドを呼ぶ、というわけではない。コンパイラはオペランドの順序と真偽の分岐を命令に入れ、VM は基本値のときに高速な処理を選べる。

|演算|意味上の処理|
|---|---|
|前置 `+a -a ~a`、変換 `a[] a[:]`|a に op_pos/op_neg/op_com、op_to_array/op_to_map。|
|`+ - ~ * / %`|a がレシーバ、b が引数。順に op_add/sub/cat/mul/div/mod。|
|ビット演算・シフト|a に op_and/op_or/op_xor/op_shl/op_shr/op_ushr。|
|`a==b` / `a!=b`|a.op_eq(b) またはその否定。同一性は別の VM 命令で、このオーバーロードではない。|
|`a<b` / `a>b`|a.op_lt(b) / **b.op_lt(a)**。|
|`a<=b` / `a>=b`|**!b.op_lt(a)** / !a.op_lt(b)。|
|`a in b` / `a !in b`|**a.op_in(b)** またはその否定。b に contains(a) を送るのではない。|
|添字・範囲|a[b] は op_at、書き込みは op_set_at。範囲は a に op_range(b,kind) を送り否定しない。旧原稿表の先頭 ! は VM/A05 の結果に反する。|
|複合代入|++/-- は増減経路、算術・ビット・シフト複合代入は op_*_assign 系。属性・添字のレシーバ評価順を安易に変えない。getter に副作用があり得る。|

プローブ A07 は、目印付きのオブジェクトに `op_lt` と `op_in` を登録し、クラス自体をセカンダリキーにする。各メソッドは受け手を表示して真を返す。`a>b` は `b` と `true`、`a<=b` は `b` と `false`、`a in b` は `a` と `true` の順で表示する。真偽値だけでは見落とす受け手の取り違えも、名前を表示すれば発見できる。プローブ A05 は別の確認で、`(1..3)` が `IntRange` になることと、二つの半開区間の種別定数を確かめる。

出典：[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](../advanced/A05-range-kind.xtal) · [A07-compare-receivers](../advanced/A07-compare-receivers.xtal)

## 3. 可視性、静的な参照、仮想送信、セカンダリキー

可視性の印は、どこからメンバーを使えるかを決める。作者の説明では `+` / `public` はクラスの外からも使え、`#` / `protected` は同じクラスや派生クラスのメソッドから、`-` / `private` は宣言したクラスから使える。`_` で始まるインスタンスのフィールドには別の制約があり、生の名前は定義したクラス本体に属する。`+_x` は getter `x` と setter `set_x` を公開するが、派生クラスに `_x` の直接アクセスまでは許さない。読み書きで権限を変えるなら、アクセサを別々に定義する。

|問い|書き方と反例|
|---|---|
|定義したクラスのメソッドか、上書きしたメソッドか。|`A` 内の `value()` は定義時のスコープで名前を探す。`this.value()` は実際のインスタンスにメッセージを送る。プローブ A01 で `A` は `11`、上書きした `B` は `22` を返す。`B().fixed` が `11` のままなのに対し、`B().virtual_value` は `22` になる。|
|メンバーが存在しなければどうなるか。|`C::name` はメンバーを取得し、`o.name` はメッセージを送る。オプション形式の `C::?name` と `o.?name()` は、なければ `undefined` を返す。プローブ A03 は二つの欠落例を確認した後、存在するメソッドが本体で投げた例外を捕まえる。オプション構文がその例外を握りつぶすわけではない。|
|名前を計算したり、クラスをセカンダリキーにしたりできるか。|主名を計算するなら `.(expr)` や `::(expr)` のように括弧で囲む。クラスをセカンダリキーにすると、その先祖に一致することがある。プローブ A02 では `B(A)` のとき、`route#B` から定義済みの `route#A` が見つかり、`13` を返す。探すのはキーの先祖であり、受け手の基底クラスではない。|

出典：[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](../advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](../advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](../advanced/A03-optional-errors.xtal)

## 4. 代表的な標準ライブラリ契約とエラー

|呼び出し|戻り値・副作用・境界|
|---|---|
|`a.slice(start,n:1)`|`n` 個の要素を新しい Array にコピーし、元の `a` は変えない。`n=0` なら `start` を確認する前に空の Array を返す。個数が負であるか、空でない範囲が配列の外に出れば添字エラーになる。|
|`a.splice(start,n:1)` / `a[-1]`|`splice` はコピーした部分を返して `a` から除く。有効な負の添字は末尾から数える。プローブ A06 は `slice` で `2` を読み、`123` を残す。次に `splice` で `2` を取り、`13` を残す。`[-1]` は `3` を返す。プローブ 33 で無効な添字を読むと `RuntimeError XRE1020` が出る。|
|`m[key]` / `m.default_value=v`|値がなければ現在の既定値。設定時にキーは増えない。A06 は新規 Map が欠落に9を返して size は0のまま。初期既定値は undefined。|
|`it.take(times)` / `it.inject(init,fn)`|個数が 0 以下なら `take` は `null` を返す。正なら指定個数か入力の末尾で止まる Fiber を返す。`inject` は要素ごとに `fn(accumulator,item)` を呼び、得られた結果を次へ引き継ぐ。空入力なら `init` を返す。|
|`it.select(pred)` / `it.collect(conv)`|埋め込み定義では遅延 Fiber。select は pred が真相当の元要素、collect は conv(item) を yield。別名はそれぞれ filter/map。消費され得るが入力自体を変える意味ではない。|

この章で説明したのは選んだメソッドの動作で、登録されている全関数の仕様ではない。第 16 章の 788 行には登録、コンストラクタ、別名、引数注記も含まれる。別のメソッドを知りたいときは索引で実装を探し、実際に使う引数の書き方、入力、ビルドで確認する。

出典：[src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](../advanced/A06-container-effects.xtal)

七つの結果を再現するには、第 14 章の準備を済ませて `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` を実行する。保存した実行では七つすべてが一致した。その結果が保証するのは、この入力とこのビルドであり、表のすべての組み合わせではない。

[目次](README.md)
