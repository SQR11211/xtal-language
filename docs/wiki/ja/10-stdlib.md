# 標準ライブラリの使い方：文字列、数学、XPEG、デバッグ、補助関数

[English](../10-stdlib.md) · **日本語** · [繁體中文](../zh-TW/10-stdlib.md)

標準ライブラリは、処理系が日常的な作業のために用意している道具の集まりである。文字列の検索、ファイルの読み込み、イテレータから値を取り出すことなど、まずしたい作業から探す。メソッドを選ぶ前に、入力を消費するのか、別のイテレータを返すのか、ホストの機能が必要なのかを確認する。個々の登録はバインディング索引で引けるが、ゲーム固有の API は扱わない。

|用途|入口|境界・反例|
|---|---|---|
|文字列の連結と変換|文字列 `s` には `s.cat(other)` を使う。ほかに `to_i`、`to_f`、`to_s`、`~`|`+` が何でも文字列として結合するとは限らない。`data_size` も Unicode の符号位置の個数とは限らない。|
|検索・分割・置換|String::match/scan/parse/split/sub/gsub、xpeg::Element|成功値は真とみなせても true 自体とは限らず、全体一致とも限らない。|
|数学|math::abs/min/max、sqrt/pow、sin/cos、PI/E|下位実装に結び付く。名称だけでは許容誤差、乱数列、機種差は分からない。|
|値の列をつなぐ、または個数を制限する|`chain`、`zip`、`Iterator::take`、`find`、`inject`、`range`、`forever`|終わりのない列を集めるときは、先に個数を制限する。`join` は読み取った値を消費する。|
|列挙・開く|filesystem::entries/is_directory/open、builtin の open|filesystem_lib に依存。Linux の結果はすべての組み込み先を保証しない。|
|例外・追跡|Exception::message/backtrace、debug::set_*_hook|ビルド可能でも hook や GUI が有効とは限らず、各 call が自動記録されるわけではない。|
|回収・寿命|gc/full_gc/enable_gc/disable_gc|C++ の誤った所有関係の修理手段ではない。GC の負荷試験は別設計。|
出典：[src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) · [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) · [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) · [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG：規則の構築と照合を分ける
XPEG では部品を組み合わせてパターンを作る。`p: xpeg::bos >> "abc" >> xpeg::eos;` は、文字列の先頭、`abc`、文字列の末尾の順である。プローブ 23 では `abc` は一致し、`abcd` は一致しない。ここで組み合わせるのはオブジェクトで、別の処理系に渡す正規表現の文字列ではない。`|` は選択、`>>` は順接、`decl()` は再帰規則、`cap` はキャプチャを導入する。`parse`、`scan`、`match` の目的は異なる。作者の例は対応する括弧、簡易 XML、算術、キャプチャの走査を扱うが、完全な XML 準拠は確認していない。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) · [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### 標準ライブラリの一部は Xtal で書かれる
標準ライブラリの処理には、Xtal 自体で書かれたものもある。`xtal_bind.cpp` の前半では `Xdef_*` によってネイティブ実装を登録する。後半の `XTAL_BIND2` と `Xemb` には、`Int::times`、`Iterator::map/collect/select`、`String` 用の XPEG 補助、`builtin::range` などの定義や埋め込みデータがある。C++ のメソッドを検索して見当たらないときは、ここも調べよう。別名、動的な委譲、継承、遅延バインディングがあるため、`Xdef_method` の件数や直接メンバーだけでは公開 API の全体は分からない。付録ではソース上の宣言と、実行して列挙した結果を分けて記録する。 [src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) · [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) · [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[目次](README.md)
