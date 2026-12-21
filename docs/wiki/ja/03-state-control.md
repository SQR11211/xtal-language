# 型、名前解決、制御フロー

[English](../03-state-control.md) · **日本語** · [繁體中文](../zh-TW/03-state-control.md)

### 名前と値は別物
名前は値に付ける目印だと考えよう。`x: 7` は現在のスコープ（その名前が見える範囲）に定義し、`x = 9` は既存の名前の値を変える。型が付くのは値であり、定義時に名前の型を固定するわけではない。値が `null` でも名前は存在する。プローブ 03 では、内側の `x: x` は外側の `7` を受けてから 2 を加えて `9` を表示するが、外側は変わらない。後でクロージャ、つまり周囲の変数を使い続けられる関数が外側の `x` を増やすと、どちらからも `8` が見える。作者は再帰する `x: fun x` もテストしているので、初期化を単純な文字の置換として扱ってはいけない。 [test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` はオブジェクトがないことを、`undefined` は結果やオプションのメンバーがないことなどを表し、`false` は真偽値である。条件では三つとも偽になるが、`===` で区別できる。0 と空文字列は真になる（プローブ 04）。プローブ 06 では `Int` が `Float` の派生クラスとして登録されているので、`4 is Float` と `4 is Int` は両方とも真である。整数の内部表現が浮動小数点になるという意味ではない。新しく作った二つの配列も、内容が等しくても同一のオブジェクトとは限らない。 [src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) · [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

名前を見つけられない場合と、呼び出しが成功して `undefined` を返す場合は違う。既定のビルドで `Thread();` を試すと `XRE1021` が出る。範囲内のローカルなのか、現在のファイルの `filelocal` にあるのか、継承した組み込み名なのか、`lib::name` で明示する必要があるのかを確認しよう。`callee` は実行中の呼び出し可能な値を指し、`this` は受け手または保持した文脈を指す。

### 分岐と多方向選択
`if(cond){…}else{…}` は処理するブロックを選び、`cond ? a:b` は式の値を選ぶ。`switch` の `case(2,4){…}` には専用の本体があり、候補のどちらにも一致できる。C のように次の case へそのまま進むラベルではない。作者の文書では `===` で比較する。プローブ 18 は 2 に対して `hit`、3 に対して `miss` になることを示すが、あらゆる型を試したわけではない。case を終えるための `break` は不要で、書くと外側のループを抜ける場合がある。 [doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) · [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### ループの通常終了と早期終了
|形式|動作|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|回数・条件による反復。条件が偽になるか break で終了。|
|`items{…}` / `items.each{ \|x\| … }`|反復規約に従い、明示しなければ `it`。後置ブロックは匿名関数を渡す操作と同じではない。|
|ループの `else`|条件が一度も真でなかったときだけ実行。「break しなかった」とは別。|
|`nobreak`|break がなければ0回でも実行。else との併用はしない。|
|`outer: for(…){…}`|`break outer`／`continue outer` は指定した外側ループを対象とする。|
プローブ 12 では、空のループに付いた `else` が `empty` を表示し、空のループに付いた `nobreak` が `normal` を表示する。三つ目のループは入った直後に抜けるので `bad` は表示されない。作者の文書では `first_step` は初回の反復だけ真になる。区切り文字などをこれで制御するなら、そのループを個別に試すとよい。 [doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) · [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) · [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**間違えやすい点：** `if(index)` では `0` を除外できない。また、`if(map[k])` ではキーがない場合と `false` が入っている場合を区別できない。欠けたキーの既定値が `undefined` なら、それと比較すると区別できる。ただし Map の既定値は変更できる。


[目次](README.md)
