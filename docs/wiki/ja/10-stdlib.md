# 標準ライブラリの使い方：文字列、数学、XPEG、デバッグ、補助関数

[English](../10-stdlib.md) · **日本語** · [繁體中文](../zh-TW/10-stdlib.md)

各登録行は登録索引を参照。本章は、どの型を選ぶか、値を返すのか反復元か、どこでホストの能力が必要かを示す。ゲーム固有 API の一覧ではない。

|用途|入口|境界・反例|
|---|---|---|
|文字の連結・変換|String の cat、to_i/to_f、to_s、`~`|+ を何にでも使える文字列連結と考えず、data_size をコードポイント数と仮定しない。|
|検索・分割・置換|String::match/scan/parse/split/sub/gsub、xpeg::Element|成功値は真とみなせても true 自体とは限らず、全体一致とも限らない。|
|数学|math::abs/min/max、sqrt/pow、sin/cos、PI/E|下位実装に結び付く。名称だけでは許容誤差、乱数列、機種差は分からない。|
|列の合成・抽出|chain、zip、Iterator::take/find/inject、range、forever|無限列の具体化には終了条件が必要。join は入力を消費する。|
|列挙・開く|filesystem::entries/is_directory/open、builtin の open|filesystem_lib に依存。Linux の結果はすべての組み込み先を保証しない。|
|例外・追跡|Exception::message/backtrace、debug::set_*_hook|ビルド可能でも hook や GUI が有効とは限らず、各 call が自動記録されるわけではない。|
|回収・寿命|gc/full_gc/enable_gc/disable_gc|C++ の誤った所有関係の修理手段ではない。GC の負荷試験は別設計。|
[src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG：規則の構築と照合を分ける
`p: xpeg::bos >> "abc" >> xpeg::eos;` が先頭・リテラル・末尾を結ぶ。23で abc は一致し abcd は不一致。外部エンジンに正規表現文字列を渡すのでなく、合成可能なオブジェクトを作る。`|` は選択、`>>` は連接、decl() は再帰規則、cap は捕捉で、parse/scan/match の用途は異なる。作者の括弧・簡易 XML・算術・捕捉の例は XML 全仕様の実装証明ではない。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) · [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### 標準ライブラリの一部は Xtal で書かれる
xtal_bind.cpp の前半は Xdef_* による native 登録。後半の XTAL_BIND2/Xemb は Xtal 定義と埋め込みデータを持ち、Int::times、Iterator::map/collect/select、String の XPEG ラッパー、builtin::range 等がある。C++ メソッド名だけを検索してはならない。別名・動的委譲・継承・遅延登録があり、Xdef_method の件数も直接反射の一覧も公開 API 全体ではない。付録は原コードの宣言と一回の実測列挙を分ける。 [src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) · [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) · [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[目次](README.md)
