# Array、Map、Set、Range と Iterator

[English](../07-collections.md) · **日本語** · [繁體中文](../zh-TW/07-collections.md)

### 何を手がかりに取り出すかで選ぶ
|型|用途|誤りやすい推論|
|---|---|---|
|Array|項目を順番に持ち、添字で読み書きできる。末尾への追加、挿入、削除、切り出し、切り出した部分の削除、push/pop、複製、連結に対応する。|範囲外の添字はプローブ 33 で `RuntimeError XRE1020` になる。`undefined` を返すのでも、`IndexError` という型になるのでもない。|
|Map|キーから値を探す。組、キー、値のうち何を反復するかを選べ、`clone` は対応関係をコピーする。|キーがなければ通常は `undefined` になるが、`default_value` で変更できる。プローブ 13 はコピーした Map を変えて確かめる例で、子オブジェクトまで複製されることは示さない。|
|Set|Map 派生で専用の each と to_s を持つ。順列ではなく集合用。|走査順、ハッシュ順、走査中変更の結果を仕様と決めつけない。|
|Values|言語の多値の尾。size・添字が使える。|反復可能でも可変 Array ではない。|
|Range|端点と開閉。整数・浮動小数・文字には別のバインディングがある。|端点を持っても全 Range が同じ離散 each を提供するわけではない。|
出典：[src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) · [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

範囲は値の区間を表し、記号によって端を含むかが変わる。`a..b` は両端を含み、`a..<b` は右端を除き、`a<..b` は左端を除き、`a<..<b` は両端を除く。プローブ 11 では `1..3` が `1,2,3`、右端なしが `1,2`、両端なしが `2` になる。グローバルな `range(first,last,step:1)` は別物で、`i<last` の間だけ進む Fiber を作る。範囲リテラルでも、負のステップを扱う Python の range でもない。`first<last` のときに 0 や負のステップを指定しても、自動で終わるとは限らない。 [src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### パイプラインを読む
パイプラインは、小さな処理を順につなぐ書き方である。`[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` は奇数を除き、残った数を 3 倍し、最後に `6:12` という文字列に連結する（プローブ 08）。`map` は `collect` とも書ける。こうしたメソッドの多くは、値を要求された時点で処理する Fiber を返すため、途中の各段階で配列を作るとは限らない。`iter[]` は Array に、`iter[:]` はキーと値の組を Map に集める。`with_index` は一度に複数の値を渡せる。Python の `enumerate` と同じ順番だと思わず、テストで確認する。 [test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) · [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### 自作イテレータの最小契約
イテレータは、値を一つずつ取り出すための現在位置を持つ。作者の説明では `items{ |v| … }` は、最初に `block_first` を呼び、継続用の状態、要素の順に受け取る。その状態が真なら本体を実行し、その状態の `block_next` を呼ぶ。ここでも新しい継続用の状態が先、次の要素が後である。途中で抜けたときは、用意してあれば `block_break` で処理できる。Array に直接ブロックを付けることもできる。共有したカーソルは反復で消費されるので、変数に保存するだけでは結果の保存にならない。初めから読むには `each` を取り直す、新しい Fiber を作る、先に結果を配列などへ集める、といった方法がある。`break`、`return`、例外、空入力は別々に試す。作者の `try_iter` と入れ子のループのテストは、このうちいくつかを通る。 [doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) · [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

`Int::times` は数列を供給する Fiber を返す。`4.times` を読むと `0,1,2,3` を得られ、合計は `6` になる。コールバックを四回呼び、そのまま `4` を返す処理ではない。タイミングが重要なホストなら、先に値の並びを確かめてから、どこでいつ値を消費するかを調べる。 [src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
