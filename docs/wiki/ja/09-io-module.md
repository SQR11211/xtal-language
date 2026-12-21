# モジュール、I/O、書式化、直列化

[English](../09-io-module.md) · **日本語** · [繁體中文](../zh-TW/09-io-module.md)

### 四つの入口を区別する
1. `compile(source,source_name)` と `compile_file(path)` は Code を作るだけで本体の実行は未確定。`code()` または C++ の `code->call()` で呼ぶ。
2. `load(filename)` はファイルをコンパイルして実行し、CLI は引数解析後にこの経路を使う。ファイル不在・構文エラー・実行開始後のエラーを分ける。
3. `require_source(name)` はファイルより先に、対応表または関数の hook から Code を求める。`require(name)` は得た Code を呼ぶ。他言語の require と同じ恒久キャッシュだと決めない。実装は一時的に name.xtalc を作るが、直後の open に渡すのは name。近くの拡張子でなく実引数を追う。 [src/xtal/xtal_environment.cpp:988–1051](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L988-L1051)
4. `lib::name` は既存成員を先に調べ、AutoLoader が探索パスを順に試す。結果が undefined でなければ成員に保存する。`lib.append_load_path(".")` で探索先を追加。29では別ファイルが[34]を返し、二度のアクセスは同一物。20はファイルなしの整数登録。失敗処理は経路によって異なり、永久の負キャッシュではない。 [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

### ファイルスコープ、実行環境、公開名
`filelocal` は各ファイルのトップレベル、builtin は println 等を提供し、lib はライブラリの探索・登録先。global には別の上書き動作がある。読み込み不具合は拡張子で推測せず、cwd、load_path、戻り値、既存登録を確認する。29は再現のため probes/ を cwd にする。

### ストリームと形式
MemoryStream はメモリ、StringStream は文字列、FileStream(path,mode) はホストのファイルシステムを扱う。標準入出力・圧縮ラッパーは別クラス。tell/seek は位置、get_s/get_s_all は数値バイト読みとは違う。24は u8 を書き先頭から23、30は put_u16be(0x1234) を書いて18、52（16進12、34）を確認。CPU の端序でなく le/be 指定に従う。 [src/xtal/xtal_bind.cpp:610–730](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L730)

String には length と data_size が別にあり、多バイトでは文字数・格納単位・バイト数を区別する。GCC CLI は UTF-8/SJIS/EUC を選択できる。`%f` は書式、`%t`/Text と対訳表は別の層。変換異常では語義変更の前に選択した文字処理ライブラリを確認する。 [gcc/xtal.cpp:16–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L16-L46) · [src/xtal/xtal_bind.cpp:150–183](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L150-L183) · [src/xtal/xtal_bind.cpp:1249–1260](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1260)

### 永続化
`ms.serialize(a); ms.seek(0); b:ms.deserialize;` で Xtal の直列化を往復する。31の a は自分を含み、復元後も b[2]===b、b[1] は8。作者は Values と継承インスタンスも試す。JSON ではなく、他の版・CPU・ホストとの互換を保証しない。形式番号は言語版と別である。交換には端序・文字コード・版・保存可能型を規定し、本書の信頼済みローカル入力の結果を任意の外部データに一般化しない。 [test/test_serialize.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_serialize.xtal) · [src/xtal/xtal_serializer.cpp:7–33](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_serializer.cpp#L7-L33) · [doc/usedoc.cpp:461–480](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L480)


[目次](README.md)
