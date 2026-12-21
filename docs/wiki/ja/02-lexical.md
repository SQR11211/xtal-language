# 文字から式へ：識別子・リテラル・演算子

[English](../02-lexical.md) · **日本語** · [繁體中文](../zh-TW/02-lexical.md)

### 名前、コメント、予約語
コメントには、行末までの `//` と `#!`、範囲を囲む `/* … */` の三通りがある。`#` 単独はコメントではなく、第 06 章で扱うセカンダリキーや protected の印にも使う。名前には文字、数字、下線を使えるが、先頭に数字は置けない。また、先頭の下線はインスタンス変数を表す特別な用法がある。作者の文書には、適切な文字コードで日本語名を使えるとある。予約語も `.` や `::` の直後ならメンバー名に使える場合があるが、`obj.class` が書けるからといって `class: 3;` が定義として有効になるわけではない。 [doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

*予約語* は、構文解析より前の段階で字句解析器が特別な意味を与える語である。r483 の表には `if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private` が並ぶ。古いマニュアルは `current_context` を予約語としているが、r483 では組み込み関数として登録している。`debug` も予約語の範囲に入らない。字句解析器が見る文字列 ID の範囲は、先頭を含み、終端は含まない。 [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) · [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### リテラル：値をそのまま書く
|表記|意味|注意点|
|---|---|---|
|`12`、`0x10`、`0b1010`|いずれも整数である。`1_000` のような桁区切りも作者の文書にある。|接頭辞で進法を選ぶのであって、文字列にはならない。プローブ 14 では 16 進数と 2 進数を足して `26` になる。|
|`3.5`、`2.0e-3`、`255f`|浮動小数点、指数表記、f/F 接尾辞。|末尾の点とメンバーアクセスを混同しない。全機種で同じビット幅とは限らない。|
|`"a\nb"`、`%[a[b]c]`|どちらも変更できない文字列である。パーセント形式では、対になった区切りを入れ子にできる。|一文字でも文字列である。`s ~= t` は既存の文字列のバイトをその場で変更する操作ではない。|
|`%f[%(n)d:%(s)s]`|位置・名前付きの値を取れるフォーマットオブジェクト。|生成後に呼び出す。プローブ 14 の出力は `2:abc`。`%t` は Text であり結合ではない。|
|`[]`、`[:]`|空の Array、空の Map。|`(a,b)` は多値。`iter[]` のような後置変換とも別物である。|
出典：[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) · [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)



三つのリテラル表記を一緒に試す。これはプローブ 14 の三つの文である。

```xtal
println(0b1010 + 0x10);
println(%f[%(n)d:%(s)s](s:"abc",n:2));
println("ab" ~ "c");
```

表示は順に 26、2:abc、abc になる。進法を表す接頭辞、書式の引数、文字列の連結の違いが出力から分かる。

### 演算子を読む三つの問い
1. **どの演算が先か。** 呼び出し、メンバーアクセス、添字、範囲は乗除算より先にまとまり、乗除算は加減算より先にまとまる。シフト、比較、ビット演算、論理演算にも段階がある。作者の表から優先順位と結合規則（同じ優先順位の演算をどうまとめるか）が分かるが、構文解析の例外まで網羅してはいない。 [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **空白の置き方でエラーになるか。** なる。`10 + 5*6` と `10+5*6` は既定のまとまり方に合うが、`10+5 * 6` では加算が先にまとまるように見える。プローブ 16 では、終了コードが 0 でも `XCE1028` が出る。意図を明示するには括弧を使うとよい。他の言語向けの整形ツールで空白を変えると、Xtal が式を受理しなくなることがある。
3. **演算子がメソッドを呼ぶことはあるか。** 多くの演算子はメンバーとセカンダリキーを探して、対応する `op_*` を選ぶ。一方、同一性や短絡評価は普通のメソッド呼び出しとは別である。`==` は値を比較し、`===` は同一性を調べ、`is` はクラスの関係、`in` は要素の所属を調べる。値の間に置く `~` は連結だが、値の前に置いたときの役割は対象によって変わる。`>>` と `>>>` も区別する。 [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&` と `||` は真偽値ではなく、元の値を返す場合がある。プローブ 35 の `0 || f()` は、`0` が真として扱われるため `0` を返し、`false && f()` は `f` を呼ばない。`once` が記憶するのはコード中の一つの位置で得た結果であり、関数呼び出し全体ではない。プローブ 15 は同じ変更可能な配列を二回返す。一方の参照を通して変えると、もう一方からも変更が見える。空白の有無によって `once(a)+b` と `once (a)+b` の意味も異なる。 [doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
