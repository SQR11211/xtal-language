# 読み違えやすいコードを見分ける九つの手順

[English](../20-cookbook.md) · **日本語** · [繁體中文](../zh-TW/20-cookbook.md)

Xtal を動かせても似た書き方の違いに迷う人向け。ここでいう原コードは r483 の具体的な実装で、すべての派生処理系の仕様ではない。

**1. 元の集合を変えるか。** Array::slice(start,n) は新しい配列、splice は slice 後に同じ区間を erase。clone は要素参照を写し、すべての子を再帰複製しない。op_cat はまず clone し cat_assign を呼ぶ。外側の同一性を比較し、次に可変な子で別名共有を試す。範囲外では VM 例外も見る。C++ のエラー設定後に return undefined があっても、スクリプトが正常に undefined を受けた証拠ではない。 [src/xtal/xtal_array.cpp:272–359](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L272-L359) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal)

**2. Map の欠落と偽を分ける。** Map::op_at は値か default_value_（初期 undefined）を返す。`m.default_value=7` は setter 呼び出しで、未登録キーすべてを挿入することではない。pairs/keys/values は異なる反復モード。キーが必要なら values だけを取ってあとから順序で推測しない。 [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:394–423](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L423)

**3. 即時か遅延か。** collect/map と select/filter は別名同士。take(n≤0) は EmptyIterator でなく null、正数なら Fiber が個数到達で break。find は最初の一致で戻り、inject は init から畳み込み、with_prev の最初の前値は undefined。3項目目をいつ取得したか等は最終配列でなく副作用の目印で調べる。 [src/xtal/xtal_bind.cpp:1758–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1818) · [src/xtal/xtal_bind.cpp:1886–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1911)

**4. 構文を移す前に順位を復元。** parser は loop/catch、三項、論理 OR/AND、ビット OR/XOR/AND、比較（is/in）、シフト、加減・連結、乗除余り、前置、添字/送信/呼出/範囲、成員/名前空間、once を区別する。enum だけで文脈や空白検査が消えるわけではない。括弧で区切って照合し、負例16で見た目の罠を確認する。 [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044)

**5. 規則は照合結果ではない。** decl() は後で .body を与える節点を作り、再帰文法を表せる。全体一致には bos/eos。scan は一致列、cap は名前付き捕捉、node/leaf は木。受理例にはよく似た拒否例、とくに末尾の余分な文字（abc/abcd）を添える。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2208–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2208-L2357)

**6. 登録通りの綴りを優先。** ハーネスは test 前置名でなく name#Test を使う。XPEG の旧綴りは `degit`。自然な英語に「修正」すると意味が変わる。大小文字・誤記・古い例は parser、binder、実測出力で確認する。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [test/exec.xtal:42–63](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L42-L63)

**7. 値・メソッド・クラスの観察を分離。** x.y は getter、x::y は取得、x.y=0 は setter、x.?y() の欠落は undefined になり得る。まず公開名と可視性、次に呼び出しを確認。private C++ 成員だけでは公開 API でない。07と第11章のホストを比べ VM／native アクセサを分離する。 [doc/doc.cpp:937–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L937-L982) · [src/xtal/xtal_bind.cpp:186–208](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L208)

**8. ビルド条件とテスト発見を考慮。** #ifndef XTAL_NO_THREAD 内の定義が現在の実行ファイルに現れるとは限らない。コメントアウトした Xdef_method や //assert は検証にならない。空ファイルはケースでなく、直接反射は祖先や遅延登録を含まない。原コード表・直接列挙・合格挙動を分けた理由である。

**9. 結果を読む前に反証可能な予測を置く。** 「4値を2枠に受けると末2値を捨てる」「最終 yield で死ぬ」「pthread とリンクすれば Thread がある」は各々小例一つで棄却できる。誤った仮説、固定版、実際の stdout/stderr を回帰例として残し、次の人に長い会話を再構成させない。


[目次](README.md)
