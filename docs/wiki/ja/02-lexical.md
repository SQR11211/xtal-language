# 文字から式へ：識別子・リテラル・演算子

[English](../02-lexical.md) · **日本語** · [繁體中文](../zh-TW/02-lexical.md)

### 名前、コメント、予約語
コメントは `//` から行末、`/* … */`、または `#!` の1行。単独の `#` は一般コメントではなく、セカンダリキーや protected の略記にも使う。名前には文字・数字・下線を使えるが、数字からは始められず、先頭の下線はインスタンス変数に関係する。文字コードが合えば日本語名も使えると原稿にある。`.／::` の直後は予約語も成員名になり、`obj.class` が正しくても `class: 3;` は不可。 [doc/doc.cpp:200–240](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L240)

r483 の予約語表は `if for else fun method do while continue break fiber yield return once null undefined false true xtal try catch finally throw class callee this dofun is in assert nobreak switch case default singleton public protected private`。旧文書の `current_context` はこの版では組み込み関数として登録され、`debug` もこの予約語範囲にない。字句解析器は文字列 ID の半開区間を走査する。 [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [src/xtal/xtal_parser.cpp:53–68](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L53-L68) · [src/xtal/xtal_bind.cpp:1249–1265](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1265)

### リテラル
|表記|意味|注意点|
|---|---|---|
|`12`、`0x10`、`0b1010`|整数。`1_000` の桁区切りも記載されている。|接頭辞は基数を表し文字列ではない。14では16進と2進の和が26。|
|`3.5`、`2.0e-3`、`255f`|浮動小数点、指数表記、f/F 接尾辞。|末尾の点と成員アクセスを混同しない。全機種で同じビット幅とは限らない。|
|`"a\nb"`、`%[a[b]c]`|不変文字列と、入れ子にできる対の区切り。|1文字も文字列で表す。`s ~= t` は元の文字列のバイトを書き換える操作ではない。|
|`%f[%(n)d:%(s)s]`|位置・名前付きの値を取れるフォーマットオブジェクト。|生成後に呼び出す。14の出力は `2:abc`。`%t` は Text であり結合ではない。|
|`[]`、`[:]`|空の Array、空の Map。|`(a,b)` は多値。`iter[]` のような後置変換とも別物である。|
[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) [src/xtal/xtal_bind.cpp:591–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L591-L608)

### 演算子を読む三つの問い
1. **どれが強く結合するか。** 呼び出し、成員、添字、範囲は乗除より強く、乗除は加減より強い。シフト・比較・ビット・論理も階層が異なる。作者の優先順位・結合性の表は便利だが、例外を含む完全な形式文法ではない。 [doc/doc.cpp:1880–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1880-L1947)
2. **空白で不正になるか。** なる。`10 + 5*6` と `10+5*6` は優先関係に合うが、`10+5 * 6` は加算が先に見える。16は終了値0でも `XCE1028`。混合式には括弧を使い、他言語用フォーマッタを無条件にかけない。
3. **多相ディスパッチするか。** `==` は比較、`===` は同一性、`is` はクラス関係、`in` は所属を見る。中置 `~` は連結で前置とは異なる。`>>` と `>>>` も区別する。多くは `op_*` と次キーで分派するが、同一性や短絡は通常メソッドではない。 [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [doc/doc.cpp:1603–1690](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1603-L1690)

`&&` と `||` は真偽値に限らずオペランドを返す。35では 0 が真なので `0 || f()` は 0、`false && f()` でも f は呼ばれない。`once` はその式位置の初回結果を保持するだけで関数全体の呼び出し禁止ではない。15では同一の可変配列を2回返し、一方からの変更が他方にも見える。`once(a)+b` と `once (a)+b` も範囲が変わり得る。 [doc/doc.cpp:1839–1879](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1839-L1879)


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
