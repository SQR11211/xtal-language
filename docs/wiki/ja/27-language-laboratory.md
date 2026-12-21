# 言語ラボ：r483 の構文と動作を正確に捉える

[English](../27-language-laboratory.md) · **日本語** · [繁體中文](../zh-TW/27-language-laboratory.md)

[コース](23-start-course.md)の後で進むか、必要なときに実験を引くとよい。もっともらしい規則も短いプログラムで反証できる。**実行確認**は固定した r483 でリンク先を実行した結果、**ソース**は観測に関係する実装を示す。**未検証**の動作は、別の版やビルド構成も含めて保証しない。

## 自分で定義していない名前：filelocal、this、callee

入れ子のブロックや関数の外側を**トップレベル**と呼ぶ。次の例のその位置では `filelocal` がスコープのオブジェクトを指し、`this===filelocal` が真になる。継承する `println` にも届く。内側のブロックでは `x` で新しい値の 7 を、`filelocal::x` と明示すれば 12 を読む。ここで確認するのはトップレベルの動作であり、いつでも `this` がファイルを指すという意味ではない。メソッドの受け手になったり、関数が定義時の `this` を保持したりする。

[実行用ファイル](../course/lab-filelocal.xtal)

```xtal
x: 12;
println(this === filelocal);
println(filelocal::println === println);
{
    x: 7;
    println(x);
    println(filelocal::x);
}
```

期待される出力：

```text
true
true
7
12
```

`callee` は実行中の関数そのものを指し、呼び出し元ではない。例では、小さな数を渡して同じ関数を終了条件まで繰り返し呼ぶ**再帰**に使い、`5 × 4 × 3 × 2 × 1` を求める。`fun answer{…}` では定義の空括弧を省略できるが、呼び出しは `answer()` と書く。ラムダでも明示的な return を含むブロックを書ける。`dofun{…}` は関数を作って直ちに呼ぶ。`do` や `xtal` などは予約されているが、予約語が登録されているだけでは、実行可能な文が実装済みとは言えない。

[実行用ファイル](../course/lab-callable.xtal)

```xtal
fun answer{ return 42; }
println(answer());
f: |a,b|{ return a+b; }
println(f(10,20));
recur: fun(n){ return n<=1 ? 1 : n*callee(n-1); };
println(recur(5));
value: dofun{ return 5; };
println(value);
```

期待される出力：

```text
42
30
120
5
```

出典：[src/xtal/xtal_parser.cpp:983–1009](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L983-L1009) · [src/xtal/xtal_stringspace.h:34–73](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_stringspace.h#L34-L73) · [doc/doc.cpp:364–398](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L364-L398)

## リテラル：エスケープ、パーセントの区切り、翻訳

バックスラッシュは**エスケープシーケンス**の始まりになる。r483 の文字列読み取り処理は `\n`（改行）、`\r`（復帰）、`\t`（水平タブ）、`\f`（改ページ）、`\b`（後退）、`\\`（バックスラッシュ）、`\"`（引用符）を認識する。それ以外ではバックスラッシュと次の文字が残る。`\v` の例は `a`、バックスラッシュ、`v`、`b` の文字コードを出し、垂直タブにはならない。この点は古い文書と違う。UTF-8 で日本語の名前 `あいう` を使う例は 100 を表示するが、全コードや Unicode の端のケースを確認したわけではない。小数の指数表記は `5.0e-2` と書けば 0.05 になる。

[実行用ファイル](../course/lab-escape-v.xtal)

```xtal
s:"a\vb";
s{ println(it.ascii); }
```

期待される出力：

```text
97
92
118
98
```

[実行用ファイル](../course/lab-literal-utf8.xtal)

```xtal
あいう:100;
println(あいう);
println(5.0e-2);
```

期待される出力：

```text
100
0.05
```

`%`、`%f`、`%t` の直後では、対応する `()`、`<>`、`{}`、`[]` を入れ子にできる。同じ記号で開閉する場合の許可リストは ``! ? " & # ' | : ^ + - * / @ $ . = ~ ` ;`` である。記号なら何でも使えるわけではなく、`%_abc_` は `XCE1017` になる。普通の `%[…]` は文字列を作る。`%f[…]` も別の公開 Format 型ではなく文字列で、普通の `"%d"` も書式として呼び出せる。`%d%%` は数値の後ろにパーセント記号を一つ付ける。

`%t[hello]` は翻訳済みの文字列ではなく、翻訳キーを保持する `Text` を作る。例ではキー `hello` に `Hi %(who)s` が対応する表を設定する。`who:"Ada"` を渡して Text を呼ぶと `Hi Ada` になる。空の表に置き換えると、同じ Text がキーの `hello` を返す。次回の呼び出しで翻訳表の変更を反映したいならキーを保持しておく。Array と Map のリテラルには末尾のカンマや異なる型の値も書ける。二つ目のテストの `5` のように Map キーは文字列でなくてもよい。

[実行用ファイル](../course/lab-format.xtal)

```xtal
fmt: %f[%d%%];
println(fmt is String);
println(fmt(7));
println("%d"(7));
println(%[a[b]c]);
t: %t[hello];
println(t is Text);
assign_text_map(["hello":"Hi %(who)s"]);
println(t(who:"Ada"));
assign_text_map([:]);
println(t());
```

期待される出力：

```text
true
7%
7
a[b]c
true
Hi Ada
hello
```

[実行用ファイル](../course/lab-initializers.xtal)

```xtal
a:["x",2,3.5,];
m:["one":1,5:"five",];
println(a[0]);
println(a[1]);
println(m[5]);
```

期待される出力：

```text
x
2
five
```

出典：[src/xtal/xtal_parser.cpp:667–723](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L667-L723) · [src/xtal/xtal_parser.cpp:933–970](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L933-L970) · [src/xtal/xtal_codebuilder2.cpp:496–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L496-L505) · [src/xtal/xtal_text.cpp:275–289](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_text.cpp#L275-L289)

## 条件と引数の中に書けるもの

`if(v: expr)` は条件の内側で `v` を定義して調べる。実行例では 0 は真で、null の場合は `else` でも `v` が使える。この定義が外側に名前を残すわけではない。古いチュートリアルにある `while(v: expr)` は r483 では受理されない。変数を先に定義し、`while` の条件で調べ、必要な場所でループ内から更新する。`if(x=1)` も代入が比較でなく文なので拒否される。条件式 `condition ? a:b` は選ばれた側だけ評価する。表示する関数を入れたテストで、反対側が呼ばれないことを確認した。

[実行用ファイル](../course/lab-if-scope.xtal)

```xtal
if(v:0){ println(v); }
if(v:null){ println(false); }else{ println(v===null); }
```

期待される出力：

```text
0
true
```

[実行用ファイル](../course/lab-if-ternary.xtal)

```xtal
fn:fun(){ println("not chosen"); return 1; };
println(true ? 7 : fn());
println(false ? fn() : 8);
```

期待される出力：

```text
7
8
```

`switch` の case は内容の等価性でなく同一性で照合する。次の例の最初の候補では、`a` と同じ内容でも別の配列を作るので一致しない。次の候補は同じオブジェクトなので一致する。浮動小数点数の `4.0` と整数の `4` も一致しない。一致した case の後は次の case にそのまま入らず、case 内の `break` は外側のループを抜ける場合がある。一方、`f() catch(e) "fallback"` は関数が例外を投げたときに代替値を返す式である。`throw` 自体は文であり、括弧で包んで式にすることはできない。

[実行用ファイル](../course/lab-switch-identity.xtal)

```xtal
a:[1];
switch(a){ case([1]){ println("equal copy"); } case(a){ println("same object"); }}
switch(4){ case(4.0){ println("float"); } case(4){ println("int"); }}
for(i:0; i<2; ++i){ switch(i){ case(0){ break; }} println("loop body end"); }
println("after loop");
```

期待される出力：

```text
same object
int
after loop
```

[実行用ファイル](../course/lab-catch-expression.xtal)

```xtal
f:fun(){ throw "not ready"; };
x:f() catch(e) "fallback";
println(x);
```

期待される出力：

```text
fallback
```

既定引数にも境界がある。`fun(x:4)` で明示的に `undefined` を渡すと既定値が使われ、`null` は値として残る。位置引数をすべて名前だけで渡せるとは限らない。`fun(x,y:4)` に `f(x:11)` と渡すと、このビルドでは `XRE1006` が出る。先頭を位置引数で渡す成功例と比べよう。`Arguments` と引数の展開は[第 04 章](04-call.md)にある。

[実行用ファイル](../course/lab-named-default.xtal)

```xtal
f:fun(x:4) x;
println(f(undefined));
println(f(null)===null);
```

期待される出力：

```text
4
true
```

出典：[src/xtal/xtal_parser.cpp:1277–1389](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1277-L1389) · [doc/doc.cpp:1292–1297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1292-L1297) · [doc/doc.cpp:1352–1357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1352-L1357) · [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492)

## ループ：first_step を頼れる条件

`first_step` は、二個目以降でだけ区切りを出したいときに使える。検証した条件付き `for`、`while`、Array ブロックは初回が真、その後が偽だった。条件部分を省略した `for` は別である。コンパイラは条件の経路でだけ真偽値の更新を出す。最初の例で他のループに続けた無条件ループは `null`、単独で実行した無条件ループは `undefined` になった。その書き方ではどちらの値にも頼らず、必要なら自分でフラグを定義し更新する。

[実行用ファイル](../course/lab-first-step.xtal)

```xtal
for(i:0; i<3; ++i){ println(first_step); }
i:0;
while(i<2){ println(first_step); ++i; }
[3,4]{ println(first_step); }
for(j:0;;++j){ println(first_step); if(j>=1){ break; } }
```

期待される出力：

```text
true
false
false
true
false
true
false
null
null
```

[実行用ファイル](../course/lab-first-step-alone.xtal)

```xtal
for(i:0;;++i){
    println(first_step);
    println(first_step===undefined);
    println(first_step===null);
    if(i>=1){ break; }
}
```

期待される出力：

```text
undefined
true
false
undefined
true
false
```

値を渡さない `yield` も使える。二つの Fiber は値を交換せず制御だけを返せる。この例は交互に呼ぶので、呼び出し順だけで出力を説明できる。時間の単位や OS スレッドはない。作者のスケジューラの例はホスト側の設計であり、公平さや組み込みのスケジューラが保証されてはいない。

[実行用ファイル](../course/lab-fiber-cooperation.xtal)

```xtal
a:fiber{ println("a1"); yield; println("a2"); };
b:fiber{ println("b1"); yield; println("b2"); };
a(); b(); a(); b();
println(a.is_alive);
println(b.is_alive);
```

期待される出力：

```text
a1
b1
a2
b2
false
false
```

出典：[src/xtal/xtal_codebuilder2.cpp:1142–1168](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L1142-L1168) · [doc/doc.cpp:742–842](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L742-L842) · [test/test_fiber.xtal:1–76](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal#L1-L76)

## 更新文と、受理されない演算子の綴り

前置の `++i` と後置の `i++` は、この例の文の位置で変数を更新する。`println(++i)` のような C 風の値を作る式にはならない。複合代入のテストは `+= -= *= /= %= &= |= ^= <<= >>>=` と連結の代入 `~=` を実行する。`>>=` がないのは、r483 の字句解析器が `>>` と `>>>=` を単一トークンにする一方、二つの不等号と等号を一緒にしないためである。試した `>>=` は `XCE1001` になる。普通の変数なら `i = i >> count` を使う。プロパティや添字を長い式に書き換えるときは、受け手や getter を評価する回数も確認する。

[実行用ファイル](../course/lab-assignment.xtal)

```xtal
i:1;
++i;
println(i);
j:1;
j++;
println(j);
```

期待される出力：

```text
2
2
```

[実行用ファイル](../course/lab-compound.xtal)

```xtal
i:12; i+=2; println(i);
i-=1; println(i);
i*=2; println(i);
i/=2; println(i);
i%=5; println(i);
i&=1; println(i);
i|=4; println(i);
i^=2; println(i);
i<<=1; println(i);
i>>>=1; println(i);
i = i >> 1; println(i);
s:"x"; s~="y"; println(s);
```

期待される出力：

```text
14
13
26
13
3
1
5
7
14
7
3
xy
```

- **失敗例を試す：** [if 内の代入](../course/lab-if-not-assign.xtal)、[while 条件内の定義](../course/lab-while-no-definition.xtal)、[式内でのインクリメント](../course/lab-assignment-no-expression.xtal) は `XCE1002`、[符号付き右シフトの複合代入](../course/lab-shift-assignment.xtal) は `XCE1001`、[未対応の区切り文字](../course/lab-format-bad-delimiter.xtal) は `XCE1017`、[位置引数が不足する呼び出し](../course/lab-named-required.xtal) は `XRE1006` になる。いずれも標準出力は空で、このビルドの通常 CLI は終了コード 0 を返す。

出典：[src/xtal/xtal_parser.cpp:487–505](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L487-L505) · [src/xtal/xtal_parser.cpp:1435–1561](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1435-L1561) · [doc/doc.cpp:1077–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1077-L1275)

[Wiki の目次](README.md)
