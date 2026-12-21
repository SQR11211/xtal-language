# 読み違えやすいコードを見分ける九つの手順

[English](../20-cookbook.md) · **日本語** · [繁體中文](../zh-TW/20-cookbook.md)

スクリプトを実行できるようになったら、見た目が似た式でも動作が違う場合を小さな実験で確かめよう。どのレシピにも検証できる予想がある。**ソース確認** と書くときは固定した r483 の実装を指し、独自のホストや別の版は含まない。

**1. 元の配列は変わるか。** `Array::slice(start,n)` は一部分から新しい配列を作る。`splice` はその部分を返し、元から取り除く。二つの呼び出しの後で元の配列を比べてみよう。`clone` が複製するのは要素の参照で、参照先のすべてではない。変更可能な要素を入れて複製し、片方を変えたらもう片方がどう見えるか確かめるとよい。`op_cat` は元を直接伸ばすのではなく複製してから`op_cat_assign` を呼ぶ。C++ が範囲エラーを設定して `undefined` を返したとしても、スクリプトの読み取りが成功したわけではない。 [src/xtal/xtal_array.cpp:272–359](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L272-L359) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal)

**2. キーがないのに値があるように見えるか。** `Map::op_at` はキーが存在すれば格納値を返し、なければ既定値を返す。初期値は `undefined` である。`m.default_value=7` を実行してもキーが挿入されるわけではない。`pairs`、`keys`、`values` は異なる反復方法を選ぶ。キーが必要なら値と一緒に保持し、後から反復の順序で推測しない。 [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:394–423](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L423)

**3. 各要素はいつ処理されるか。** `collect` と `map`、`select` と `filter` はそれぞれ同じメソッドの別名である。`take` に 0 以下を渡すと `null`、正の数を渡すと指定個数で止まる Fiber が返る。`find` は一致した時点で止まり、`inject` は `init` から結果を積み上げる。`with_prev` の最初の「一つ前」は `undefined` になる。いつ処理されるかが大事なら、処理時に目印を出力する。最終的な配列だけでは 3 番目がいつ要求されたか分からない。 [src/xtal/xtal_bind.cpp:1758–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1818) · [src/xtal/xtal_bind.cpp:1886–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1911)

**4. 式を移す前に、どこでまとまるかを確認する。** 構文解析器は、ループや catch、条件式、論理 OR/AND、ビット OR/XOR/AND、`is` や `in` を含む比較、シフト、加減算や連結、乗除算や剰余、前置演算、添字・送信・呼び出し・範囲、メンバーや名前空間へのアクセス、`once` を別の段階として扱う。この区分とは別に空白の規則もある。先に評価したい部分を括弧で囲み、結果を比較する。プローブ 16 はコンパイラが受理しない配置を示す。 [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044)

**5. 入力全体を照合しているか。** 再帰する規則が必要なら、`decl()` で文法ノードの場所を用意し、後で `.body` を代入する。`bos` と `eos` は両端を固定するので、第 10 章の例では `abc` は一致するが `abcd` は一致しない。`scan` は一致を順に読み、`cap` は名前付きキャプチャを記録し、`node` と `leaf` は木の形を作る。受理される文字列に、末尾を一文字足したような拒否例を組み合わせてテストする。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2208–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2208-L2357)

**6. その綴りは API の一部か。** 作者のランナーはテスト名の接頭辞ではなく `name#Test` を探す。XPEG にも `degit` という歴史的な綴りが残る。綴りや大文字・小文字を変えると別の名前を探すことになる。誤字に見えても、構文解析とバインディングが何を受け付けるかを確認し、その綴りで短い例を実行する。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [test/exec.xtal:42–63](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L42-L63)

**7. プロパティを読むのか、メソッドを呼ぶのか。** `x.y` は getter を呼びうる。`x::y` は呼び出さずに取り出し、`x.y=0` は `set_y` を呼びうる。メンバーがなければ `x.?y()` は `undefined` を返す。結果を解釈する前に公開名と可視性を確認する。C++ 側にメンバーがあっても、自動的にスクリプトに公開されない。プローブ 07 と第 11 章の C++ ホストを比べれば、スクリプト内のアクセスとネイティブへのアクセスを分けて試せる。 [doc/doc.cpp:937–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L937-L982) · [src/xtal/xtal_bind.cpp:186–208](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L208)

**8. そのコードは今回のビルドに入ったか。** `#ifndef XTAL_NO_THREAD` の中はビルド設定によって取り除かれる。コメント中の `Xdef_method` や `//assert` も、登録やテストを行わない。空のファイルはケースではなく、直接のメンバー一覧には継承や遅延登録の名前が含まれないことがある。そのため、本書ではソース上の宣言、直接列挙した結果、観測した動作を別々に記録する。

**9. 実行前に予想を書く。** たとえば「四つの戻り値を二つで受けると後ろ二つが消える」「Fiber は最後の yield で終了する」「pthread をリンクすれば Thread が見える」。それぞれ短い実行で反証できる主張である。外れた予想、固定したソース、実際の標準出力とエラーを残せば、次に読む人は長い経緯を調べずに再現できる。


[目次](README.md)
