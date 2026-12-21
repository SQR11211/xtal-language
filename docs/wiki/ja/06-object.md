# クラス、オブジェクト、プロパティと二つのキー

[English](../06-object.md) · **日本語** · [繁體中文](../zh-TW/06-object.md)

`class Meter{ + _n; twice{ return _n*2; } }` はインスタンス化できるクラス。`m:Meter(); m.n=6; println(m.twice);` は12（07）。`_n` はこのクラス内で宣言したスロットで、無修飾の通常メソッドと下線フィールドの公開範囲は同じではない。`+ _n` は getter/setter を公開し、代入は set_n の送信であって生の格納場所を開放しない。読み取り専用や異なる可視性には別メソッドを定義する。原稿では派生クラスや後付けメソッドもこのスロットを直接名前で触れない。 [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)

|表記|意味|
|---|---|
|`+`/public、`#`/protected、`-`/private|構文解析時の三組の同義修飾子。定義スコープと実行時の探索の両方に注意。|
|`class B(A){v{return 2;}}`|B は A を継承して v を上書き。26では2を得て B() is A が真、B::v と A::v は別物。|
|`initialize`|生成時の初期化。原稿の派生クラス例は `A::initialize(x)` を明示する。別言語の多重継承順序を流用しない。|
|`Class::name: value`|成員の定義・追加。既存成員の無条件上書きではなく、通常の Class、Global、overwrite では経路が異なる。|
|`singleton{…}`|作者テストでは class が自身となり、op_call も定義可能。単なる名前空間に限らない。|
[src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### 送信、成員取得、動的な名前、セカンダリキー
`obj.m` は送信、`C::m` は成員取得。`obj.(expr)` と `C::(expr)` は実行時に名前を計算する。37では同一主名の `read#"a"` と `read#"b"` に対し、k=b で `o.read#k` は13、aなら8。主名だけの辞書にすると片方を失う。作者のハーネスも `name#Test` と `name#Before` を次キーで発見する。 [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` はもっともらしいが、既定 CLI に直接解決できる Method 名はない（17：XRE1021）。C++ 側のクラスや成員取得を否定するものではない。存在しない全域型名を仮定せず、実際に得た成員や分派結果を比較する。

### 上書きや永続化は無制限のクラス変更ではない
Class::overwrite/reloaded の作者テストは、既存インスタンスの test を保ち、フィールドを増やしてコールバックを呼ぶ。これは専用の経路で、C++ オブジェクトのメモリ差し替えではない。直接成員、inherited_classes、ancestors は別の見方で、直接列挙に継承・遅延登録・次キー付き API がすべて出るわけではない。 [test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) · [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) · [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
