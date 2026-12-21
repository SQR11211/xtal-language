# C++ 組み込み：初期化から呼べるネイティブクラスまで

[English](../11-native.md) · **日本語** · [繁體中文](../zh-TW/11-native.md)

### 実際に動かした最小ホスト
Xtal を組み込むとは、処理系を起動し、必要な C++ の機能をスクリプトから使えるようにすることだ。この例では数値 `n` を保持し、`add` を持つ C++ の型 `WikiMeter` を公開する。Xtal スクリプトは `40` を渡して作成し、`2` を加え、`n` に `9` を書いて読み直す。標準出力は別々の行の `42` と `9`、標準エラーは空、終了コードは 0 である。これで C++ 側の起動と生成、Xtal 側からの呼び出しとプロパティアクセスを確認できたが、他のホストの所有権や寿命までは確認していない。 [wiki_meter.cpp](../native/wiki_meter.cpp) · [interop.xtal](../native/interop.xtal)

[第 14 章](14-verification.md)の手順で静的ライブラリをビルドし、チェックアウトの最上位にとどまる。`W` は言語別のサブディレクトリではなく共通の Wiki ディレクトリを指す。第 14 章のように一緒にチェックアウトしたなら、`W="$PWD/docs/wiki"` がその場所になる。以下のコマンドで、ビルドしたライブラリと例をリンクする。
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```



この例のホストが実行するスクリプトである。生成、加算、代入、読み出しの順に見る。

```xtal
m:lib::WikiMeter(40);
println(m.add(2));
m.n=9;
println(m.n);
```

`WikiMeter` を登録していない通常の CLI ではなく、例のホストで実行する。

### ホスト側の責任
1. **ホストが機能を用意する。** この例は入出力、ファイルアクセス、文字コードの機能として、C stdio、POSIX ファイルシステム、`UTF8ChCodeLib` のオブジェクトを作る。ポインタを `Setting` に入れて初期化する。各オブジェクトは `uninitialize` まで生かしておく。Windows の例は単なるクラス名の置き換えではなく、別の実装を使っている。 [doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) · [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **C++ の型を登録し、スクリプトに公開する。** `XTAL_PREBIND(WikiMeter)` の `Xregister(Lib)` は名前空間を選び、`Xdef_ctor1(int)` は整数一つを取るコンストラクタを公開する。`XTAL_BIND(WikiMeter)` の `Xdef_var(n)` はプロパティ、`Xdef_method(add)` はメソッドを公開する。この例は明示的に `cpp_class<WikiMeter>()` を呼ぶ。C++ のクラスを書いただけでは、スクリプトに `lib::WikiMeter` という名前は現れない。 [doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) · [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **値を取り出すか、呼び出すかを選ぶ。** `AnyPtr` は Xtal の値を保持する。`call` は呼び出し、`send` は受け手の指定、`send2` はセカンダリキー付きの送信、`member` はメンバーの取得に使う。`Xid` は名前を内部化して再利用できる識別子にする。`to_i` と `to_s` は変換で、元の型を特定する操作ではない。表示に頼らず `ptr_cast<T>` の結果を見る。 [doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) · [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **失敗を報告し、順に終了する。** `XTAL_CATCH_EXCEPT(e)` は VM の例外を調べるもので、C++ の `try` / `catch` をそのまま移した仕組みではない。この例は例外があれば通常の CLI とは異なり、失敗の終了コードを返す。`AnyPtr` や `CodePtr` を保持するスコープは `uninitialize` の前に抜けて、参照を環境より長く残さない。
5. **結果の個数と所有者を決める。** 値が複数返るときは、呼び出し側が要求する個数と取り出し方を確認する。末尾にある `Values` を、暗黙に C++ の vector に変えてはいけない。`SmartPtr`、`xnew`、独自の管理方法を使える。生ポインタをどれでも Xtal が解放できるわけではないので、どちらが各オブジェクトを解放するかを決めておく。 [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### 意図した対象外
このテストでは GUI、ネットワーク、音声、ゲームループを使わない。処理系を改変したり、ビルド設定で作者のテスト失敗を隠したりもしていない。確認したのはオリジナル Xtal にネイティブの型を一つ追加する方法である。新しいバインディングを作ったら、スクリプトから名前が見えるか、値と型が合うか、失敗時に期待どおりの結果になるかを確認する。C++ のシンボルはネイティブ側にその名前があることまでしか示さない。


[目次](README.md)
