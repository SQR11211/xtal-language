# クラス、オブジェクト、プロパティと二つのキー

[English](../06-object.md) · **日本語** · [繁體中文](../zh-TW/06-object.md)

クラスはオブジェクトを作るひな形である。`class Meter{ + _n; twice{ return _n*2; } }` と定義したら、`Meter()` で一つのインスタンスを作れる。プローブ 07 は `m.n=6` を実行し、`println(m.twice)` で `12` を表示する。実際に値を保持するフィールドは `_n` だが、`+ _n` は読み出しと書き込みのメソッドを公開する。代入が呼び出すのは `set_n` であり、格納場所を直接開放するわけではない。印のないメソッドと `_` で始まるフィールドではアクセス規則が異なる。読み取りだけを公開したり読み書きの権限を変えたりする場合は、アクセサを別々に定義する。作者の文書では、派生クラスやクラス本体の外から後で追加したメソッドは、そのフィールドを直接参照できない。 [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)



プローブ 07 を順に試す。オブジェクトを作り、プロパティに代入し、メソッドの結果とプロパティを読む。

```xtal
class Meter{ + _n; twice{ return _n*2; } }
m: Meter();
m.n = 6;
println(m.twice); println(m.n);
```

出力は 12 と 6 の二行である。プロパティも読むと、メソッドが使った値を setter が保存したことが分かる。

|表記|意味|
|---|---|
|`+`/public、`#`/protected、`-`/private|構文解析時の三組の同義修飾子。定義スコープと実行時の探索の両方に注意。|
|`class B(A){v{return 2;}}`|`B` は `A` を継承し、自分の `v` を持つ。プローブ 26 は `2` を得て `B() is A` を確かめ、`B::v` と `A::v` が同一ではないことも確認する。|
|`initialize`|生成時の初期化。原稿の派生クラス例は `A::initialize(x)` を明示する。別言語の多重継承順序を流用しない。|
|`Class::name: value`|メンバーの定義・追加。既存メンバーの無条件上書きではなく、通常の Class、Global、overwrite では経路が異なる。|
|`singleton{…}`|作者テストでは class が自身となり、op_call も定義可能。単なる名前空間に限らない。|
出典：[src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### 送信、メンバー取得、動的な名前、セカンダリキー
`obj.m` はメッセージを送り、メソッドの本体を実行しうる。`C::m` はメンバー自体を取り出す。`obj.(expr)` や `C::(expr)` では `expr` を評価して名前を求める。*セカンダリキー* を付ければ、主名が同じメンバーを区別できる。プローブ 37 は `read#"a"` と `read#"b"` を定義し、`o.read#k` に対して `k` が `"b"` なら `13`、`"a"` なら `8` を返す。移植で名前しか保存しなければ、どちらか一方が消えてしまう。作者のテストランナーも同じ仕組みで `name#Test` と `name#Before` を見分ける。 [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` は型を調べる式に見えるが、既定の CLI ではスクリプト名 `Method` を直接解決できず、プローブ 17 は `XRE1021` を報告する。それでも `B::v` は取り出せるし、C++ 側に対応するクラスがあっても矛盾しない。登録されていない型名を仮定するより、実際に取り出したメンバーや呼び出し結果を比較しよう。

### 上書きや永続化は無制限のクラス変更ではない
作者の `Class::overwrite` と `reloaded` のテストでは、既存のインスタンスが元のテスト用フィールドを保持し、新しいフィールドが加わり、コールバックが呼ばれる。この仕組みは C++ オブジェクトのメモリを自由に置き換えるものではない。クラスを調べる `members`、`inherited_classes`、`ancestors` はそれぞれ別の情報を返す。直接のメンバーの一覧だけでは、継承や後からの登録、セカンダリキーで選ぶ API をすべて把握できない。 [test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) · [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) · [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
