# モジュール、I/O、書式化、直列化

[English](../09-io-module.md) · **日本語** · [繁體中文](../zh-TW/09-io-module.md)

### コンパイルするか、実行するか：四つの入口
1. 手元の文字列なら `compile(source,source_name)`、ファイルなら `compile_file(path)` を使う。どちらもコンパイル済みのプログラムを保持する `Code` を返し、本体はまだ実行しない。実行するには Xtal の `code()` や C++ の `code->call()` を呼ぶ。
2. `load(filename)` はファイルをコンパイルして、そのまま実行する。CLI もスクリプトへの引数を読み取った後にこの経路を使う。失敗したら、ファイルが見つからなかったのか、文法を解釈できなかったのか、実行開始後に例外が起きたのかを切り分ける。
3. `require_source(name)` は、ファイルを開く前にフックを調べる。フックとは `Code` を返せる対応表や関数で、`require(name)` は得られた Code を呼び出す。他の言語と同じようにオブジェクトがずっとキャッシュされるとは限らない。C++ のソースでは一時的に `name.xtalc` を組み立てるが、開く関数に渡すのは `name` である。どのファイルを見るかは、呼び出しの引数で確認する。 [src/xtal/xtal_environment.cpp:988–1051](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L988-L1051)
4. `lib::name` は既存のメンバーから探す。該当しなければ AutoLoader が検索パスを調べ、`undefined` 以外の結果をメンバーとして保存できる。`lib.append_load_path(".")` で検索ディレクトリを加えられる。プローブ 29 では `wikimodule.xtal` が `[34]` を返し、二度検索すると同じオブジェクトになる。プローブ 20 はファイルを一切使わず整数を登録する。失敗時の動作は経路ごとに違い、見つからなかった結果が必ずキャッシュされるわけではない。 [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

### ファイルスコープ、実行環境、公開名
`filelocal` はファイルの最上位のスコープを表す。`builtin` は `println` などの名前を提供し、`lib` はメンバーを探したり登録したりするためのオブジェクトである。`global` には別の上書き規則がある。読み込みが意図どおりでないときは、作業ディレクトリ、検索パス、戻り値、事前の登録を確認する。拡張子だけでは理由は分からない。プローブ 29 では意図的に `probes/` を作業ディレクトリにしている。

### ストリームと形式
ストリームはデータを順に読み書きするための窓口である。`MemoryStream` はメモリを使い、`StringStream` は文字列を包み、`FileStream(path,mode)` はホストのファイルシステムを使う。標準ストリームや圧縮ラッパーは別の型である。位置は `tell` で調べ、`seek` で移動する。`get_s` と `get_s_all` は文字列を読み、バイトを数値として読む操作とは異なる。プローブ 24 は `u8` を書いて先頭に戻り、`23` を読む。プローブ 30 は `put_u16be(0x1234)` に続けて `18`、`52`（16 進表記で `12`、`34`）を読む。CPU に任せず、`le` や `be` でバイト順を指定する。 [src/xtal/xtal_bind.cpp:610–730](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L730)

`String.length` と `String.data_size` が数えるものは異なる。マルチバイトの文字コードでは一文字に複数バイトを使うので、文字、格納単位、バイトを区別する。GCC の CLI は UTF-8、SJIS、EUC を選べる。`%f` は書式化を行うオブジェクトを作る一方、`%t`、`Text`、翻訳テーブルは別の仕組みである。構文や文字列の規則を変える前に、ホストが選んだ文字コード用のサービスを確認する。 [gcc/xtal.cpp:16–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L16-L46) · [src/xtal/xtal_bind.cpp:150–183](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L150-L183) · [src/xtal/xtal_bind.cpp:1249–1260](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1260)

### 永続化
直列化は値をストリームへ書き、後で元の値を復元する仕組みである。`ms.serialize(a); ms.seek(0); b:ms.deserialize;` と書いてみよう。プローブ 31 では `a` が自分自身を参照しており、読み戻した後も `b[2]===b` が成り立ち、`b[1]` は `8` になる。作者は `Values` や継承したインスタンスもテストしている。これは JSON ではなく、版・CPU・ホストをまたげることも示さない。形式には言語とは別の版がある。別環境とやり取りする場合は、型、版、文字コード、バイト順を決めておく。ここで使ったのは信頼できるローカル入力で、不特定のオブジェクトストリームではない。 [test/test_serialize.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_serialize.xtal) · [src/xtal/xtal_serializer.cpp:7–33](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_serializer.cpp#L7-L33) · [doc/usedoc.cpp:461–480](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L480)


[目次](README.md)
