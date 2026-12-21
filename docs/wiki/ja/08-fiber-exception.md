# Fiber、例外、再開可能な制御フロー

[English](../08-fiber-exception.md) · **日本語** · [繁體中文](../zh-TW/08-fiber-exception.md)

### yield は双方向
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5：Fiber に入り最初の値を渡す
println(f(7));       // 14：前回の yield は7を受け、次の yield で停止
println(f.is_alive); // true：最後の yield で停止中、まだ return していない
f();                 // 関数の末尾まで進める
println(f.is_alive); // false
```
09：`yield 5` は5秒・5フレーム待機ではない。次に再開しなければ進まない。初回の仮引数と、停止中の yield に渡し返す値は別経路で、作者は (20,40) の多値再開も試す。原稿のスケジューラはホスト方針の例で言語の時計ではない。古い例の is_finished と現版の is_alive を混同しない。 [test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) · [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|状態・事象|観察点|
|---|---|
|生成後・初回進入前|作者テストでは is_alive は真、本体の出力はまだない。|
|yield で停止|実行位置と局所、呼び出し元との値の受け渡しを保持し、次回再開。|
|最終 yield 後、再開前|まだ alive。最後の要素を出しただけで解放してよいとは限らない。|
|正常復帰・途中離脱|以降も供給し続けると仮定しない。halt、reset、block_break は異なる入口。|
|エラー|初回 yield の前後で例外を受け取る呼び出しが異なる。作者は except0 と except を分ける。|

### Fiber は Thread ではない
Fiber は Fun・Iterator と関係し、OS スレッドなしに each やブロックで消費できる。一方 Thread/Mutex の登録は `#ifndef XTAL_NO_THREAD` 内で、既定ヘッダはそのマクロを定義する。pthread TLS やリンクだけではこの CLI に Thread は現れない。28と作者の thread 失敗2件が境界を示す。スレッド有効の別ビルドは未実測。 [src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) · [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### throw、catch、finally
10は内側の try で文字列を throw し、その finally が F、外側 catch が C を追加して FC。原稿は通常離脱・break・continue・return・throw を finally の後始末対象とし、test_except は組合せを検査する。Exception の message/backtrace が使え、CompileError と実行後の RuntimeError は別。catch 式は代替値を返せるため catch 文とも区別する。 [doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) · [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) · [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**診断：** 名前欠落はスタックフレームの前にホスト提供機能とビルド設定を確認する。メッセージ表が未ロードでも XRE1021 をタイムアウトと解釈しない。未処理例外を stderr に書いて終了値0となり得るので、標準出力・エラー・終了値をすべて残す。


[目次](README.md)
