# C++ コース I：値、所有、言語をまたぐ呼び出し

[English](../29-native-value-boundary.md) · **日本語** · [繁體中文](../zh-TW/29-native-value-boundary.md)

このコースは任意である。[Xtal の入門](23-start-course.md)に C++ は不要だが、ここでは短い C++ プログラムを読む。ポインタ、オブジェクトの寿命、基本的な関数呼び出し、ライブラリをリンクする操作を理解しておく。[最初の組み込み例](11-native.md)は型を一つ公開する。このラボではさらに進み、ホストとスクリプトの境界を両側から検証する。

## 完全な例を実行する

無改変の r483 チェックアウトを用意し、[第 14 章](14-verification.md)と同様に `make -C gcc -j4 xtal` で静的ライブラリを作る。ビルド前に同じ Linux の前提を揃える。`W` はこの Wiki ファイルを含む絶対ディレクトリとし、原ソースとこの文書は別のチェックアウトでもよい。検証ツールは [C++ ホスト](../native/course_contracts.cpp) をコンパイル・リンクし、[信頼できるスクリプト一つ](../native/course_return.xtal)を実行する。バイトコードは一時ディレクトリに自分で作ったものだけ読み、[期待する出力](../native/course_native_expected.txt)と照合する。古い配布バイナリや、利用者が渡した任意のバイトコードは実行しない。

```sh
python3 "$W/verify_native_curriculum.py" "$PWD"
```

コマンドの二番目の引数がソースのチェックアウト先である。`$PWD` を使うなら、そこでコマンドを実行する。検証ツールはホストの出力を表示し、終了コードと標準エラーが空であることを確認する。想定外の段階が報告されたら、そのコンパイル、呼び出しや型変換を正常扱いせずに止まる。この例の実行確認は Linux x86-64 の GCC ビルドであり、Windows、他のエンコーディング、スレッドを有効にしたホストは未検証である。

## 参照を残さずにランタイムを起動・終了する

`Setting` の既定値は、空のスレッド・入出力・ファイルシステムと、C の標準アロケータ、UTF-8 の文字処理である。ネイティブ例では C stdio と POSIX ファイルシステムを選び、UTF-8 も明示している。サービスのオブジェクトは `uninitialize()` まで生存する必要がある。`main` から `exercise(...)` を呼ぶ構造を見ると、ローカルの `AnyPtr`、`CodePtr`、ストリームの参照が先にスコープから外れ、その後に処理系を終了する。スクリプトへ C++ のポインタやストリームを渡しても、所有権が自動で移るわけではない。メモリ上の式を評価するだけなら、実際に使えるファイルシステムを渡す必要もない。

`bind_error_message()` はメッセージ表を登録する。エラーを有効化する処理でも、不正なスクリプトを正す処理でもない。例は日本語 UTF-8 のヘッダを使うので、診断には翻訳された文が出ることがある。表示文だけでなく、変わらないコードや例外クラスと、どの段階で起きたかを残す。`compile(...)` や `call(...)` 後の `XTAL_CATCH_EXCEPT(error)` は VM の保留中のエラーを調べるもので、C++ の例外処理ではない。普通の r483 CLI がエラーを出して 0 で終了する場合でも、この例は想定外の失敗を 0 以外で返す。

出典：[doc/usedoc.cpp:27–126](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L126) · [src/xtal/xtal_environment.cpp:509–529](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L509-L529) · [gcc/xtal.cpp:68–104](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L104)

## AnyPtr、値の変換、実際の型を調べる

`AnyPtr` は Xtal の汎用スマートハンドル（`SmartPtr<Any>` の別名）で、任意のメモリを指すだけの C++ ポインタではない。この例では整数、浮動小数点数、`Xs(...)` を通した文字列リテラルから初期化する。`to_i()`、`to_f()`、`to_s()` は Xtal に値の**変換**を依頼する。変換によっては言語側のメソッドを呼び例外が発生するので、値と例外を別々に確認する。文字列へ変換できることは、もとの型が String だったという確認ではない。

既存の特定の型が必要なら `ptr_cast<T>` を使う。型の互換性を確認し、合わなければ空の型付きハンドルを返す。例では文字列をキャストすると `north` を使え、整数を同じようにキャストすると空になる。宣言は const 参照を返すので、保持するならローカルの `StringPtr` へコピーする。`c_str()` を使っている間は StringPtr を生かしておく。生の `const char_t*` は文字列の領域を見るだけで、保存しても文字列を保持しない。`unchecked_ptr_cast<T>` は型を調べないため、実際の型と寿命をすでに確かめた場合に限る。

```cpp
    AnyPtr integer = 9;
    AnyPtr floating = 2.5f;
    AnyPtr original_text = Xs("north");
    StringPtr rendered = original_text->to_s();
    StringPtr checked_text = ptr_cast<String>(original_text);
    StringPtr wrong_type = ptr_cast<String>(integer);
    std::printf("types:%d,%.1f,%s,%s,%s\n", (int)integer->to_i(), (double)floating->to_f(),
            rendered->c_str(), checked_text ? "string" : "absent", wrong_type ? "string" : "absent");
```

出典：[doc/usedoc.cpp:144–201](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L201) · [src/xtal/xtal_cast.h:151–174](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_cast.h#L151-L174)

## 管理されるオブジェクトの生成、添字、反復

`xnew<T>(...)` は Xtal が管理するオブジェクトを作り、`SmartPtr<T>` を返す。この例では `xnew<Array>(2)` で二要素の Array を作り、二か所に代入してから `push_back` で三つ目を加える。ホストはこのハンドルに対して `delete` を呼ばない。ただし処理系の終了前にはスマートハンドルを手放す。独自の解放処理を付けた生領域の所有は別の方針なので、その方式を使う前に作者の例と型の動作を確認する。

C++ の `Array::at` と `set_at` は、呼び出し側が `0 <= index < size` を満たすことを確認する必要がある。内部のアクセス処理にはアサーションがあるが、リリース時のエラー契約ではない。不正な添字を渡さない。一方、スクリプト向けの `op_at` と `op_set_at` は有効な負の添字を補正し、不正ならエラーを出す。この例は添字の失敗を `op_at(99)` だけで試し、`RuntimeError` を得る。`Map::at` はキー検索に処理を渡し、なければ既定値を返す。既定値を 7 に変えても要素数は 1 のままである。

`Xfor(value, a)` は一回に一つの値を受け取る。C++ の `first_step` を使い、二つ目以降でだけカンマを表示する。`break` で 20 の後に抜けるので 30 は表示されない。`Xfor2(key, value, m)` はキーと値を同時に受け取る。Map 一要素の結果を一般的な順序の保証にはしない。これは C++ のマクロであって Xtal の構文ではないので、中でも `value->to_i()` のような C++ の書き方を使う。

```cpp
    ArrayPtr a = xnew<Array>(2);
    a->set_at(0, 10);
    a->set_at(1, 20);
    a->push_back(30);
    std::printf("array-at:%d\n", (int)a->at(1)->to_i());
    std::printf("array-each:");
    Xfor(value, a) {
        if (!first_step) std::printf(",");
        std::printf("%d", (int)value->to_i());
        if (value->to_i() == 20) break;
    }
```

出典：[doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [doc/usedoc.cpp:252–297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L252-L297) · [src/xtal/xtal_macro.h:20–41](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_macro.h#L20-L41) · [src/xtal/xtal_array.h:104–119](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L104-L119) · [src/xtal/xtal_array.h:353–375](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L353-L375) · [src/xtal/xtal_array.cpp:285–295](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L285-L295) · [src/xtal/xtal_map.cpp:26–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L26-L46)

## 値を呼ぶ、受け手に送る、メンバーを取る

`compile(text)` は実行せず `CodePtr` を作る。例の補助関数は Code があることを確かめてから呼ぶ。まず関数を返す文字列を評価する。`call(5)` は位置引数だけを渡して 52 を返し、`call(5, Xnamed(b, 9))` は省略可能な名前付き引数も渡すので 59 になる。`send(Xid(length))` は対象の Array で `length` を呼び、3 を返す。`Xid` は名前を検索用に内部化する。`send2(Xid(distance), Xs("west"))` はセカンダリキーを指定し、18 になる。隣の `member` の例は、ない名前を探して `undefined` を得るだけである。自動読み込みやホストのフックも含め、例外が絶対にないとは言えない。

```cpp
    AnyPtr script_function = eval_source("return fun(a,b:2){ return a*10+b; };");
    if (report_unexpected("compile functions")) return 13;
    AnyPtr positional = script_function->call(5);
    AnyPtr named = script_function->call(5, Xnamed(b, 9));
    AnyPtr receiver_list = a;
    AnyPtr length = receiver_list->send(Xid(length));
    std::printf("call:%d,%d,send-length:%d\n", (int)positional->to_i(), (int)named->to_i(),
            (int)length->to_i());
    AnyPtr choices = eval_source("class Route{ distance#\"east\"{ return 12; } distance#\"west\"{ return 18; }} return Route();");
    if (report_unexpected("compile routes")) return 14;
    AnyPtr result = choices->send2(Xid(distance), Xs("west"));
    AnyPtr missing = choices->member(Xid(no_such_member));
    std::printf("send2:%d,member-absent:%s\n", (int)result->to_i(), is_undefined(missing) ? "undefined" : "other");
    if (report_unexpected("member lookup")) return 15;
```

出典：[doc/usedoc.cpp:128–142](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L128-L142) · [doc/usedoc.cpp:227–251](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L251) · [src/xtal/xtal_any.cpp:29–60](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_any.cpp#L29-L60)

[ネイティブ型の登録と、信頼できるバイトコードの往復へ進む](30-native-bindings-and-code.md)。

[Wiki の目次](README.md)
