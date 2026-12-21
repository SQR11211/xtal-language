# 第 4〜5 課：処理に名前を付け、状態を持つ

[English](../25-course-functions-and-objects.md) · **日本語** · [繁體中文](../zh-TW/25-course-functions-and-objects.md)

[第 2〜3 課](24-course-values-and-loops.md)では条件を選んで要素を数えた。ここでは計算を繰り返し使えるように名前を付け、次に合計とその操作を一つのオブジェクトにまとめる。一度に一つの操作を確かめながら進める。

## 第 4 課：関数は引数を受け、結果を返す

関数は繰り返し使える処理である。`fun reached(...)` で `reached` という名前の関数を定義する。定義の括弧内にある名前が**仮引数**で、`reached(15)` の `15` のように呼び出す側が渡す値を**引数**と呼ぶ。定義の `goal: 20` は既定値を指定する。呼び出し側は `goal: 10` として、その省略可能な引数を名前で渡せる。関数は真偽値を返し、外側の `println` が表示する。名前だけを書けば関数という値を取り出し、実行はしない。引数を取らない呼び出しが許されていれば、空の括弧を付けて呼ぶ。

[実行用ファイル](../course/04-functions.xtal)

```xtal
fun reached(minutes, goal: 20){
    return minutes >= goal;
}
println(reached(15));
println(reached(15, goal: 10));
```

期待される出力：

```text
false
true
```

Xtal の関数は複数の値を返せる。`return 3, 60;` は二つを渡し、`count,total: summary()` は同じ順番で名前を付ける。この例では受け取り先を二つに揃えた。個数が違う場合の規則は[第 05 章](05-values.md)で確認する。不足や余りを普通の配列の添字と同じだと考えない。

[実行用ファイル](../course/04-returns.xtal)

```xtal
fun summary(){
    return 3, 60;
}
count,total: summary();
println(count);
println(total);
```

期待される出力：

```text
3
60
```

既存の名前を一度に複数更新することもできる。`left,right = right,left` は、最初に右側の古い値を両方読んでから書き込むので、一時変数なしで交換できる。普通の代入を二回 `left = right; right = left;` と実行すると、もとの右側の値が両方に入る。

[実行用ファイル](../course/04-swap.xtal)

```xtal
left: 5;
right: 8;
left,right = right,left;
println(left);
println(right);
```

期待される出力：

```text
8
5
```

**ラムダ**は、関数という値を短く書く方法である。`double: |n| n*2;` では縦棒の中が入力の名前で、その後の式が結果になる。ラムダ自体に名前はないが、`double` がその値を指す。呼び出すと 12 を表示する。第 3 課のブロックで見た縦棒は、イテレータが渡す一要素の名前を指定する。同じ記号でも位置で役割が変わる。

[実行用ファイル](../course/04-lambda.xtal)

```xtal
double: |n| n*2;
println(double(6));
```

期待される出力：

```text
12
```

### 練習と解答：条件分岐を関数にする

`missing(minutes, goal: 20)` を書き、不足分を返すようにする。すでに目標を達成していれば 0 を返す。関数の中では表示せず、15 と 25 を渡した結果を呼び出し側で表示する。一回の呼び出しの途中で `return` に到達すると、その呼び出しは終わり、残りの文は実行しない。

[実行用ファイル](../course/04-exercise.xtal)

```xtal
fun missing(minutes, goal: 20){
    if(minutes >= goal){
        return 0;
    }
    return goal - minutes;
}
println(missing(15));
println(missing(25));
```

期待される出力：

```text
5
0
```

## 第 5 課：キーで値を引き、オブジェクトに操作をまとめる

Array は位置で読み、Map は自分で指定したキーから読む。`[:]` で空の Map を作り、`week["Mon"] = 15` で `"Mon"` に `15` を対応させる。同じキーを読むと値が取れる。この例には `"Sun"` がないので、Map の初期の既定値 `undefined` が返る。ここでは値がない場合と真偽値の `false` を混同せず、`=== undefined` を明示的に使う。Map の既定値は変更できる。その例は[第 07 章](07-collections.md)にある。

[実行用ファイル](../course/05-map.xtal)

```xtal
week: [:];
week["Mon"] = 15;
week["Tue"] = 25;
println(week["Mon"]);
println(week["Sun"] === undefined);
```

期待される出力：

```text
15
true
```

**クラス**は、同じ操作を持つオブジェクトの作り方を記した定義である。`Tracker()` を呼ぶたびに個別の**インスタンス**ができ、それぞれが `_minutes` を持つ。このフィールドの `+` は外から読み書きする `minutes` というプロパティを公開する。外では下線を付けない。メソッド内の `_minutes` は実際に値を保持するフィールドである。まず `t.minutes = 0` で初期値を入れ、`t.add(15)` を呼ぶと 15 が返り、変更がオブジェクトに残る。続けて 25 を足すと 40 になる。後の章では準備処理を `initialize` というコンストラクタへ移す。

[実行用ファイル](../course/05-class.xtal)

```xtal
class Tracker{
    + _minutes;
    add(n){
        _minutes += n;
        return _minutes;
    }
}
t: Tracker();
t.minutes = 0;
println(t.add(15));
println(t.add(25));
println(t.minutes);
```

期待される出力：

```text
15
40
40
```

### 練習と解答：二つの別の集計器を試す

集計器を二つ作って両方の合計を 0 にし、一つ目に 15、二つ目に 5 を足す。両方の合計を表示する。解答は `Tracker()` を二回呼ぶ。`b: Tracker()` を `b: a` に変えると、別のオブジェクトを作るのではなく、一つに二つの名前を付けることになる。その変更を試す前に、出力を予想してみよう。

[実行用ファイル](../course/05-exercise.xtal)

```xtal
class Tracker{
    + _minutes;
    add(n){
        _minutes += n;
        return _minutes;
    }
}
a: Tracker();
b: Tracker();
a.minutes = 0;
b.minutes = 0;
a.add(15);
b.add(5);
println(a.minutes);
println(b.minutes);
```

期待される出力：

```text
15
5
```

[Fiber、エラー、集計プロジェクトへ進む](26-course-fibers-and-project.md)。引数の詳しい規則は[第 04 章](04-call.md)、メンバーの検索は[第 06 章](06-object.md)で確認できる。

[Wiki の目次](README.md)
