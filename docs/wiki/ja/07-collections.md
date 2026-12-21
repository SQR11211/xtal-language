# Array、Map、Set、Range と Iterator

[English](../07-collections.md) · **日本語** · [繁體中文](../zh-TW/07-collections.md)

### 見た目ではなくデータの形で選ぶ
|型|用途|誤りやすい推論|
|---|---|---|
|Array|添字読み書き、挿入・削除、append、slice、splice、push/pop、clone、join。|範囲外はこの版で RuntimeError XRE1020。undefined や IndexError という型ではない（33）。|
|Map|キー検索。pairs/keys/values の単位は異なり、clone で写せる。|欠落時は通常 undefined だが default_value は変更可能。13の複製に対する更新は子の深いコピーを証明しない。|
|Set|Map 派生で専用の each と to_s を持つ。順列ではなく集合用。|走査順、ハッシュ順、走査中変更の結果を仕様と決めつけない。|
|Values|言語の多値の尾。size・添字が使える。|反復可能でも可変 Array ではない。|
|Range|端点と開閉。整数・浮動小数・文字には別のバインディングがある。|端点を持っても全 Range が同じ離散 each を提供するわけではない。|
[src/xtal/xtal_bind.cpp:265–445](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L265-L445) [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal) [test/test_map.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_map.xtal)

`a..b` は閉、`a..<b` は右開、`a<..b` は左開、`a<..<b` は開区間。11の1～3は両閉で1,2,3、右開で1,2、両開で2。全域 `range(first,last,step:1)` は `i<last` を使う Fiber を生成し、リテラルの Range や Python の負ステップではない。first<last で0・負ステップを与えて自動停止を期待しない。 [src/xtal/xtal_bind.cpp:2021–2060](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2021-L2060)

### パイプラインを読む
`[2,3,4].select(|v| v%2==0).map(|v|v*3).join(":")` は6:12（08）。select で選び、map/collect で変換し、join が文字列に集める。各中間列を配列として確保するとは限らず、多くの結合子は Fiber を作る。`iter[]` は配列化、`iter[:]` はキーと値から Map 化。with_index は1回に複数値を渡し得るので、Python の enumerate の順を仮定せずテストを見る。 [test/test_iter.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_iter.xtal) · [src/xtal/xtal_bind.cpp:1690–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1818)

### 自作イテレータの最小契約
`items{ |v| … }` は、原稿では block_first で継続状態と値を取り、状態が真なら本体を実行し、状態に block_next を送る。離脱時は任意の block_break で後始末する。配列も直接ブロックを取れる。カーソルは共有・消費され得るため、再走査には each の再取得、Fiber の再生成または具体化を選ぶ。変数に入れるだけでキャッシュにはならない。break、return、例外、空入力は別経路で、作者の try_iter と入れ子テストはその一部を確認する。 [doc/doc.cpp:1359–1409](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1359-L1409) · [src/xtal/xtal_bind.cpp:445–454](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L445-L454)

Int::times は Fiber を返す。4.times の消費で0,1,2,3、和6。「コールバックを4回呼んで4を返す」のではない。時間依存ホストと比較するなら、まず数列、次に誰がいつ消費したかを確かめる。 [src/xtal/xtal_bind.cpp:1424–1435](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1424-L1435)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
