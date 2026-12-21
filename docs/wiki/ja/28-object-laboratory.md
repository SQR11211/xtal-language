# オブジェクトラボ：フィールド、継承、動的な名前、変更

[English](../28-object-laboratory.md) · **日本語** · [繁體中文](../zh-TW/28-object-laboratory.md)

[第 5 課](25-course-functions-and-objects.md)では分数を保持するクラスを一つ作った。ここでは名前が公開されていない場合、二つのクラスに同じ名前のメソッドがある場合、既存オブジェクトを変える処理と変数の値を置き換える処理を調べる。表記は[第 06 章](06-object.md)、実行して比べる例はこの章にある。

## フィールドの初期値と、引数を必要とするコンストラクタ

クラス本体の `_n: 2;` はインスタンスごとのフィールドを 2 に初期化する。`initialize` は生成時に呼ばれるため、クラスに渡した引数をフィールド値にできる。外部から下線付きのフィールド名を直接書かない。最初の例では getter `n` と setter `set_n(v)` を手で定義し、`g.n += 5` が両方を通る。プロパティを再度読む前に回数を調べると、このケースの getter は一回で、新しい値は 7 になる。あらゆる添字や受け手の式の評価順まで確認したわけではない。

[実行用ファイル](../course/lab-field-setter.xtal)

```xtal
class Gauge{
    _n: 2;
    + _reads:0;
    n{ ++_reads; return _n; }
    set_n(v){ _n=v; }
}
g:Gauge();
g.n += 5;
println(g.reads);
println(g.n);
```

期待される出力：

```text
1
7
```

派生クラスの初期化を見ただけで、基底クラスの処理まで自動で実行すると考えない。次の例では `B.initialize` が現在のインスタンスに対して `A::initialize(v)` を明示的に呼ぶ。上書きした `val` も `A::val()` を先に呼び、結果に 3 を足す。5 から始めると 9 になる。ここでは意図的にクラスを指定している。普通の `this.val()` は実際のクラスを相手に送信する。[プローブ A01](../advanced/A01-lexical-virtual.xtal) ではその違いが分かる。

[実行用ファイル](../course/lab-direct-parent.xtal)

```xtal
class A{
    + _v;
    initialize(v){ _v=v; }
    val{ return _v+1; }
}
class B(A){
    initialize(v){ A::initialize(v); }
    val{ return A::val()+3; }
}
println(B(5).val);
```

期待される出力：

```text
9
```

出典：[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:999–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L999-L1058)

## 可視性と、直接の基底クラスが二つある場合の衝突

`public`（`+`）は外部から使えるメンバーを指定する。下の例では派生クラスのメソッドから `protected`、定義したクラスのメソッドから `private` のメンバーを呼ぶ。同じ呼び出しを外から行う二つの失敗例では `XRE1017` が出る。下線付きの生フィールドには別の制約がある。見える範囲はそれを定義したクラス本体であり、派生クラスや後から追加したメソッドが `_v` と書いて直接使うことはできない。読み書きで権限を変えるなら、別々のアクセサを公開する。

[実行用ファイル](../course/lab-protected-private.xtal)

```xtal
class A{
    protected hidden{ return 3; }
    private secret{ return 4; }
    read_secret{ return this.secret; }
}
class B(A){ read_hidden{ return this.hidden; } }
println(B().read_hidden);
println(A().read_secret);
```

期待される出力：

```text
3
4
```

`C(A,B)` と `D(B,A)` は同じ二つの直接の基底クラスを逆順に指定する。`C` のインスタンスは両方の型検査に通り、それぞれから別のメソッドを呼べる。この単純な同名衝突では `C().both` は `B`、`D().both` は `A` を表示する。ひし形の継承はここで検証していないため、Python や C++ の探索順を借りた一般公式にはしない。どの実装を使うか決めたいときはクラス名を明示する。

[実行用ファイル](../course/lab-two-bases.xtal)

```xtal
class A{ left{ return 11; } both{ return "A"; }}
class B{ right{ return 22; } both{ return "B"; }}
class C(A,B){}
class D(B,A){}
c:C();
println(c is A);
println(c is B);
println(c.left);
println(c.right);
println(c.both);
println(D().both);
```

期待される出力：

```text
true
true
11
22
B
A
```

- **失敗例：** [外から protected](../course/lab-protected-denied.xtal) と [外から private](../course/lab-private-denied.xtal) は `XRE1017`、[外から生フィールド](../course/lab-raw-field-denied.xtal) は `XCE1002`、[後から追加したメソッドで元のフィールドを読む](../course/lab-late-raw-field-denied.xtal) と [派生クラスで基底フィールドを読む](../course/lab-inherited-slot-denied.xtal) は `XCE1023` になる。

出典：[doc/doc.cpp:892–934](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L892-L934) · [src/xtal/xtal_class.cpp:254–277](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L254-L277) · [src/xtal/xtal_class.cpp:574–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L574-L608)

## 計算した名前でメンバーを追加し、取り出す

名前を計算する部分を括弧で囲む。空の `A` を定義した後、`A::(k):method{…}` は `k` の値を名前としてメソッドを追加する。`A().(k)` はその名前に送信し、`A::(k)()` はメソッドを取り出してから呼ぶ。例の二つのオプション形式は、名前がなければ `undefined` を返す。一方、既にあるメソッドが例外を投げたときは、オプション送信だけではその例外を捕まえない。[プローブ A03](../advanced/A03-optional-errors.xtal) を参照。

[実行用ファイル](../course/lab-computed-name.xtal)

```xtal
class A{}
k:"value";
A::(k):method{ return 12; };
println(A().(k));
println(A::(k)());
println(A().?("missing")===undefined);
println(A::?("missing")===undefined);
```

期待される出力：

```text
12
12
true
true
```

普通のクラスで、既にあるメンバーを `A::v:…` で追加し直すと、[重複の例](../course/lab-duplicate-member.xtal)は `XRE1011` になる。別の `global` オブジェクトには上書き経路があり、[同じグローバル名を二度定義](../course/lab-global-replace.xtal)すると 34 が読める。通常のクラスと `Class::overwrite` やリロードを混同しない。下の singleton では、そのオブジェクト自身がクラスである。メッセージを送っても、メンバーを取得してから呼んでもメソッドを実行でき、名前の接頭辞以上のものだと分かる。

[実行用ファイル](../course/lab-singleton.xtal)

```xtal
s:singleton{ f{ return 13; } };
println(s.class===s);
println(s.f);
println(s::f());
```

期待される出力：

```text
true
13
13
```

出典：[doc/doc.cpp:1692–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1808) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

## 定義時に保持する this と、呼び出し側が渡す受け手

次の二つの呼び出し可能な値は両方とも `this.n` を読む。`fun` は受け手が `a` のときに定義され、その文脈を保持する。`method` はこの例で `b.transfer` の中から `m()` と呼ぶと `b` を受け手に持つ。出力は 4 と 9 になる。同じオブジェクトから取得した値でも、別の場所で呼んだときの動作は一致するとは限らない。

[実行用ファイル](../course/lab-fetched-this.xtal)

```xtal
class Meter{
    + _n;
    get_fun{ return fun{ return this.n; }; }
    get_method{ return method{ return this.n; }; }
    transfer(m){ return m(); }
}
a:Meter(); a.n=4;
b:Meter(); b.n=9;
println(b.transfer(a.get_fun));
println(b.transfer(a.get_method));
```

期待される出力：

```text
4
9
```

波括弧で終わる定義の直後にも注意する。このビルドでは[括弧なしのクラス例](../course/lab-tail-call.xtal)は `before` だけを表示し、診断なしで終了コード 0 になる。[括弧で囲んだ例](../course/lab-grouped-call.xtal)は `before`、`ran`、`after` を表示する。クラス式に続けてメンバーを呼び出すなら、クラス式を括弧で囲む。この一例から、すべての関数や別の構文解析器の動作を決めつけない。

出典：[doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744) · [doc/doc.cpp:844–863](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L844-L863)

## 変更か置き換えか：別の参照から確かめる

別名とは同じオブジェクトを指す別の名前である。複合代入の前に残し、後で両方を読む。最初の例の `op_add_assign#Int` は新しいオブジェクトを返す。`n+=3` は `n` に新しい値を入れ、`saved` は元を指したままなので 7 と 4 が出る。次の例では元のフィールドを更新して `this` を返すので、どちらも 7 になる。組み込み型の比較例の `~=` では Array が伸びる一方、別名で保存した文字列は変わらない。これらは測った場合の規則で、`=` の付いた演算が必ず受け手を変更するわけではない。

[実行用ファイル](../course/lab-custom-rebind.xtal)

```xtal
class Num{ + _v; initialize(v){ _v=v; }}
Num::op_add_assign#Int:method(i){ return Num(this.v+i); };
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

期待される出力：

```text
7
4
```

[実行用ファイル](../course/lab-custom-mutate.xtal)

```xtal
class Num{
    + _v;
    initialize(v){ _v=v; }
    op_add_assign#Int(i){ _v+=i; return this; }
}
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

期待される出力：

```text
7
7
```

添字代入は別の規則である。例の `op_set_at#Int` は値を保存して 99 を返すが、`c[0]=8` はその戻り値で `c` を置き換えない。`c===prior` は真のままで、添字の読み取りは 8 を返す。古い演算子表では再代入のように読めるため、実行例で区別した。変換の `iter[]` は要素を Array に集め、`iter[:]` は対を Map に集める。[変換プローブ](../course/lab-array-map-conversion.xtal) は二つの形式から `[1, 2, 3]` と `7` を表示する。

[実行用ファイル](../course/lab-index-setter.xtal)

```xtal
class C{
    + _v;
    op_set_at#Int(i,v){ _v=v; return 99; }
    op_at#Int(i){ return _v; }
}
c:C();
prior:c;
c[0]=8;
println(c===prior);
println(c[0]);
```

期待される出力：

```text
true
8
```

出典：[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_array.cpp:348–368](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L348-L368)

[Wiki の目次](README.md)
