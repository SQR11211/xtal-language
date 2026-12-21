# 関数、メソッド、ラムダと引数の契約

[English](../04-call.md) · **日本語** · [繁體中文](../zh-TW/04-call.md)

### 似て見える五つの形
|構文|実際に起きること|
|---|---|
|`x: f;`|f を取得するだけ。通常の引数なし関数の呼び出しは `f()`。|
|`o.m`|o に引数なしのメッセージを送る。プロパティを読むだけでも副作用があり得る。|
|`o::m`|メッセージ送信ではなく成員自体の取得。呼べる値なら続けて括弧で呼ぶ。|
|`f: fun(x) x+1;`|式形式は式の値を返す。波括弧の本体で返したい値は return で指定。|
|`o.?m()`|対象メソッドがなければ undefined（25）。あらゆる実行時エラーを抑える構文ではない。|
[doc/doc.cpp:546–596](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L596) [doc/doc.cpp:1692–1771](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1771)

### this は誰が決めるか
`fun` は定義時の this を捕捉する。メソッドから `fun{ return this.n; }` を返して単独で呼んでも元オブジェクトの n を得る（34：11）。`method` は呼び出し時にレシーバを受け、`obj.m()` なら obj。クラス内 `m(x){…}` はメソッドの略で、`m: fun…` と束縛は同じでない。Fiber は fun 同様 this を捕捉しつつ中断できる。callee は呼ばれているもの自身で、呼び出し元ではない。 [doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744)

### 位置・名前付き・既定・転送引数
`fun(x,y:4,z:3) x*100+y*10+z` に `f(1,z:8,y:2)` なら128、`f(1)` は143（05）。名前で仮引数に対応するので順序によらない。`fun(a,...rest)` は残りの位置・名前付き引数を Arguments に保存。`rest[0]` と `rest["named"]` は別の部分を取る。`f(rest)` は容器を1引数として渡し、`f(...rest)` は展開する（36：9、4）。複数引数と Values 一つは一般に交換できない。 [test/test_fun.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fun.xtal) · [src/xtal/xtal_bind.cpp:462–496](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L462-L496)

ラムダ `|a,b| expr` は多重代入に似た規則で受け、fun の既定・名前付き照合とは異なる。32で `l((5,6))` の和は11、`v:|a| a` の `v(3,9) is Values` は真。原稿はラムダの既定・キーワード引数宣言を認めていない。古い例の 5+6 の注釈は計算と合わないので、注釈でなく実測を使う。 [doc/doc.cpp:645–666](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L645-L666)

### コンポーネント境界
関数は値として保持・返却でき、反復の変換にも渡せる。select/map 内の `|v| v*3` は後で実行され得る。ホストコールバックの名前だけでは呼び出し時刻、必要結果数、再入可能性は分からない。this を供給する側、必要な戻り値数を決める側、生存期間の所有者を区別する。


[目次](README.md)
