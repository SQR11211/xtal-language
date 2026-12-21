# 型、名前解決、制御フロー

[English](../03-state-control.md) · **日本語** · [繁體中文](../zh-TW/03-state-control.md)

### 名前と値は別物
`x: 7` は現在のスコープに名前を定義し、`x = 9` は既存の束縛を更新する。型は宣言でなく値に属し、null で初期化した名前と未定義名は異なる。03 の内側 `x: x` は外側の7で新規局所変数を初期化し、2を足して9を出す。外側は7のまま。その後のクロージャは捕捉した外側を更新し、内外とも8になる。作者は再帰的な `x: fun x` も試しており、すべての初期化を数値例の文字置換として扱えない。 [test/test_var_scope.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_var_scope.xtal)

`null` はオブジェクトなし、`undefined` は足りない戻り値や存在しない任意成員、`false` は真偽値。条件中では三つとも偽で、同一性には `===` を使う。0と空文字列は真（04）。Int は Float を継承して登録されるため06では両方の is が真だが、整数の内部表現が浮動小数点になったわけではない。内容の等しい別々の配列は等しくても同一ではない。 [src/xtal/xtal_bind.cpp:218–265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L218-L265) · [doc/doc.cpp:321–377](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L321-L377)

名前解決失敗は undefined が正常に返ることと違う。既定ビルドの `Thread();` は XRE1021。字句上の局所、ファイルの `filelocal`、そこが継承する builtin、明示的な `lib::name` を区別する。`callee` は現在の呼出対象、`this` はレシーバまたは捕捉した文脈である。

### 分岐と多方向選択
文なら `if(cond){…}else{…}`、式なら `cond ? a:b`。switch の `case(2,4){…}` は値を複数挙げられ、独立した本体を持つ。C のフォールスルーではない。原稿による比較は `===`。18は2で hit、3で miss だが、すべての型を試したわけではない。switch 内の break は C の case 離脱ではなく、外側のループに作用し得る。 [doc/doc.cpp:1277–1336](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1336) · [test/test_if.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_if.xtal)

### ループの通常終了と早期終了
|形式|動作|
|---|---|
|`for(i:0; i<n; ++i){…}` / `while(cond){…}`|回数・条件による反復。条件が偽になるか break で終了。|
|`items{…}` / `items.each{ \|x\| … }`|反復規約に従い、明示しなければ `it`。後置ブロックは匿名関数を渡す操作と同じではない。|
|ループの `else`|条件が一度も真でなかったときだけ実行。「break しなかった」とは別。|
|`nobreak`|break がなければ0回でも実行。else との併用はしない。|
|`outer: for(…){…}`|`break outer`／`continue outer` は指定した外側ループを対象とする。|
12では空のループ二つが empty と normal を出し、すぐ break する三つ目は bad を出さない。原稿の `first_step` は最初の反復だけ真とされる。区切り文字等に使う前に個別に確認する。 [doc/doc.cpp:1338–1493](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1338-L1493) · [test/test_for.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_for.xtal) · [test/test_nested_loops.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_nested_loops.xtal)

**診断例：** `if(index)` は添字0を除外しない。`if(map[k])` はキー欠落と格納された false を区別しない。欠落時の既定値が実際に undefined の場合だけ、その同一性で判別する。Map の既定値は変更可能である。


[目次](README.md)
