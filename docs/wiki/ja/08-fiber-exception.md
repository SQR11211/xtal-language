# Fiber、例外、再開可能な制御フロー

[English](../08-fiber-exception.md) · **日本語** · [繁體中文](../zh-TW/08-fiber-exception.md)

### 関数を一時停止し、値を送り返す

Fiber は停止した位置を覚えているので、もう一度呼ぶと続きから実行できる。以下では、最初の呼び出しで普通の引数を渡し、二回目で停止中の `yield` に値を送り返す。
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5：x = 4 で始め、x + 1 を渡す
println(f(7));       // 14：前の yield に 7 を渡して再開し、次の値を渡す
println(f.is_alive); // true：まだ終了せず、停止している
f();                 // もう一度再開して最後まで実行する
println(f.is_alive); // false
```
これはプローブ 09 の動作である。`yield 5` は値 `5` を呼び出し側へ渡す。5 秒や 5 フレーム待つ指定ではない。Fiber は再開されるまで先へ進まない。最初の呼び出しに渡す引数と、停止中の `yield` に返す値は別である。作者のテストでは `(20,40)` を送り返す例もある。スケジューラの例はホストがいつ再開するか決める方針であり、言語に備わった時計ではない。古い例には `is_finished` があるが、ここで r483 の動作を確認したのは `is_alive` である。 [test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) · [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|状態・事象|観察点|
|---|---|
|生成後・初回進入前|作者テストでは is_alive は真、本体の出力はまだない。|
|yield で停止|実行位置と局所、呼び出し元との値の受け渡しを保持し、次回再開。|
|最後の yield の直後で、まだ再開していない|Fiber はまだ生きている。最後の値を受け取っただけでは終了していない。もう一度再開すれば return まで進む。|
|正常復帰・途中離脱|以降も供給し続けると仮定しない。halt、reset、block_break は異なる入口。|
|エラー|初回 yield の前後で例外を受け取る呼び出しが異なる。作者は except0 と except を分ける。|

### Fiber は Thread ではない
Fiber は関数のように呼び出し、イテレータのように読み進められる。OS のスレッドを起動する必要はない。関連する型は `Fun` と `Iterator` で、`each` やブロックで値を取り出せる。`Thread` と `Mutex` は `XTAL_NO_THREAD` が未定義の場合だけ登録されるが、既定のヘッダでは定義されている。pthread をリンクし pthread TLS のフラグを付けただけでは `Thread` は公開されない。プローブ 28 と作者のテスト 2 件の失敗はこの違いを示している。スレッドを有効にした別構成は本書の検証に含めていない。 [src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) · [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### 例外が投げられたら何が実行されるか
`throw` で例外を投げ、`catch` で扱い、`finally` でブロックを抜けるときの後処理を書く。プローブ 10 では内側の `try` が文字列を投げる。外側の `catch` が `C` を追加するより先に、内側の `finally` が `F` を追加するので、出力は `FC` になる。作者の文書では、通常終了、`break`、`continue`、`return`、`throw` が後処理に入る経路であり、`test_except` が組み合わせを検証する。`Exception` からはメッセージと呼び出し履歴が得られる。`CompileError` はコードのコンパイル中に発生する。実行中のスクリプトが `compile` を呼び、そこで起きた例外を捕まえることもある。`RuntimeError` はコードの実行中に発生する。catch 式は別の値を返せる点で catch 文と異なる。 [doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) · [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) · [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**デバッグの手がかり：** 名前が見つからないときは、呼び出しフレームより先にホスト側の機能とビルド設定を調べる。メッセージカタログがないと `XRE1021` の説明が分かりにくいが、タイムアウトを示すわけではない。未処理のエラーが標準エラーへ出ても終了コードが 0 のことがあるので、標準出力、標準エラー、終了コードを一緒に記録する。


[目次](README.md)
