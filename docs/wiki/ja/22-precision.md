# 精密リファレンス：優先順位、分派、ライブラリ契約

[English](../22-precision.md) · **日本語** · [繁體中文](../zh-TW/22-precision.md)

似た移植でも挙動がずれる場合を切り分ける。`A01–A07` はそれぞれ実行できるプログラムで、別処理系から期待を推測したものではない。通常 CLI は無改変。

## 1. 優先順位と結合性（強い順）

下の番号は作者原稿の表で、opcode/AST の固定値ではない。実際の parser は成員／名前空間を区別し、三項式や catch 式などの弱い階層も持つ。旧表はすべての構文を番号付けしていない。他言語の文法を流用せず括弧で明示する。

|階層|結合|形式と解釈|
|---|---|---|
|15|左|送信 `a.b`、添字 `a[b]`、呼出 `a()`、範囲、配列／Map 化 `a[]`/`a[:]`。|
|14|右|前置 `+ - ~ !`。|
|13|左|乗算・除算・剰余 `* / %`。|
|12|左|加減。r483 は中置の文字列等の結合 `~` も ADD と同じ階層。|
|11|左|シフト `<< >> >>>`。|
|10|左|`== != === !== < > <= >= is !is`、parser では `in !in` も同位。Python 風連鎖比較とは仮定しない。|
|9→8→7|各左|順にビット AND、XOR、OR。|
|6→5|各左|論理 AND、次に OR。短絡し、オペランドの値を返す。|
|0・特例|右|`once a`。括弧の前の空白の有無が保存対象の式を変える。|

A04 は関数呼び出しごとにカウンタを増やす。`once(10)+f()` は11,12、`once (10)+f()` は13,13。前者は10だけ、後者は和全体が保持される。負例16はこれと異なり、通常順位に矛盾する空白が XCE1028 になる例。

[doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947) · [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044) · [A04-once-spacing](../advanced/A04-once-spacing.xtal)

## 2. 演算子分派：レシーバ、方向、結果

下表は意味上の分派・フォールバックで、最適化された基本型が毎回スクリプトメソッドを呼ぶという意味ではない。コンパイラがオペランド順と分岐方向を決め、VM には高速経路がある。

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

A07 は印を持つクラスの op_lt/op_in をクラス次キーで登録し、メソッドがレシーバを表示して真を返す。a>b は b,true、a<=b は b,false、a in b は a,true。値だけの比較では受け手の逆転を見逃す。A05 は (1..3) が IntRange であることと両方の半開 kind 定数を確認する。

[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_vmachine.cpp:1355–1399](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1355-L1399) · [src/xtal/xtal_vmachine.cpp:1757–1766](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L1757-L1766) · [A05-range-kind](../advanced/A05-range-kind.xtal) · [A07-compare-receivers](../advanced/A07-compare-receivers.xtal)

## 3. 可視性、静的な参照、仮想送信、次キー

成員の +/public は外部から、#/protected は自身と派生のクラスメソッドから、-/private は宣言クラスから参照できるというのが原稿の規則。先頭 _ の格納欄には定義クラスの字句的制限が別にある。+_x が作るのは x と set_x で、派生先が生の _x を使えるわけではない。読み書きで権限を分けるなら別アクセサにする。

|問い|書き方と反例|
|---|---|
|宣言クラスの名前か、実体の上書きか|A 内の `value()` は字句参照、`this.value()` は実インスタンスに送信。A01 は A を11、B を22にし、B().fixed が11、B().virtual_value が22。|
|成員取得か呼び出しか。不在なら？|`C::name` は取得、`o.name` は送信。不在時の `C::?name`／`o.?name()` は undefined。A03 は両方を調べ、**存在する**任意メソッドの内部 throw は消えず catch に届くことも確認。|
|動的主キーか、クラス次キーか|計算する名前は .(expr) / ::(expr)。次キーがクラスなら祖先でも合致する。A02 の route#A に B(A) の route#B を送り13。レシーバ自体の基底探索とは異なる。|

[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:1037–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1037-L1058) · [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [src/xtal/xtal_parser.cpp:1795–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1795-L1845) · [test/test_class.xtal:1–91](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L1-L91) · [A01-lexical-virtual](../advanced/A01-lexical-virtual.xtal) · [A02-subclass-secondary](../advanced/A02-subclass-secondary.xtal) · [A03-optional-errors](../advanced/A03-optional-errors.xtal)

## 4. 代表的な標準ライブラリ契約とエラー

|呼び出し|戻り値・副作用・境界|
|---|---|
|`a.slice(start,n:1)`|n要素の新配列で元は不変。n=0 は start 検査前に空配列を返す。負の n や末尾を越す非空区間は範囲エラー。|
|`a.splice(start,n:1)` / `a[-1]`|splice は切り出した要素を返し元配列から消す。有効な負添字は末尾から数える。A06 は slice が2で元123、splice が2で元13、[-1] が3。33の範囲外は RuntimeError XRE1020。|
|`m[key]` / `m.default_value=v`|値がなければ現在の既定値。設定時にキーは増えない。A06 は新規 Map が欠落に9を返して size は0のまま。初期既定値は undefined。|
|`it.take(times)` / `it.inject(init,fn)`|take は非正で null、正なら Fiber、要求数または入力末尾で停止。inject は fn(累積値,要素) を反復して最終値、空なら init を返す。|
|`it.select(pred)` / `it.collect(conv)`|埋め込み定義では遅延 Fiber。select は pred が真相当の元要素、collect は conv(item) を yield。別名はそれぞれ filter/map。消費され得るが入力自体を変える意味ではない。|

ここは**代表挙動のリファレンス**で、788メソッドすべての契約ではない。第16章の788行には登録、コンストラクタ、別名、注記が混在する。不足する契約は索引から実装を辿り、具体的なシグネチャ・入力・ビルドを試す。

[src/xtal/xtal_array.cpp:262–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L262-L357) · [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:1758–1810](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1810) · [src/xtal/xtal_bind.cpp:1886–1910](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1910) · [A06-container-effects](../advanced/A06-container-effects.xtal)

追加の精密検証 A01–A07 は独立した7件すべてが期待出力に一致した。第22章と `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` を参照。

[目次](README.md)
