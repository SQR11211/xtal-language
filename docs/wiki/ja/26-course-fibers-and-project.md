# 第 6〜7 課：実行を中断し、エラーを扱い、小さな作品を完成させる

[English](../26-course-fibers-and-project.md) · **日本語** · [繁體中文](../zh-TW/26-course-fibers-and-project.md)

[関数とオブジェクト](25-course-functions-and-objects.md)を終えてから進む。短いプログラムで、関数を途中で止めて再開することと、不正な入力を検出して明示的に扱うことを分けて学ぶ。その後で活動時間を集計するプログラムを組み合わせ、独立した三つのケースを試す。

## 第 6 課：少し実行し、止めて、再開する

**Fiber** は、停止した場所を覚えている呼び出し可能な値である。下の例では最初の呼び出しが本体の先頭から始まる。`yield 10` が 10 を呼び出し側へ返して停止し、二回目の呼び出しでその続きから始まり 20 を受け取る。その時点では最後の yield で止まっているだけなので、`is_alive` は真である。もう一度呼ぶと本体の終わりまで進み、`is_alive` が偽になる。時間を待つ処理や自動で裏で動く処理はない。

[実行用ファイル](../course/06-fiber.xtal)

```xtal
next_goal: fiber(){
    yield 10;
    yield 20;
}
println(next_goal());
println(next_goal());
println(next_goal.is_alive);
next_goal();
println(next_goal.is_alive);
```

期待される出力：

```text
10
20
true
false
```

### 練習と解答：停止点を一つ増やす

30 を渡す三つ目の yield を追加する。三つの値を順に表示し、さらにもう一度再開して Fiber が終了したことを確認する。yield を足すだけで再開する呼び出しを増やさなければ、そこまで実行されない。解答で呼び出し回数を数えてみよう。

[実行用ファイル](../course/06-exercise.xtal)

```xtal
next_goal: fiber(){
    yield 10;
    yield 20;
    yield 30;
}
println(next_goal());
println(next_goal());
println(next_goal());
next_goal();
println(next_goal.is_alive);
```

期待される出力：

```text
10
20
30
false
```

### 不正な値を処理して、その後もプログラムを続ける

**例外**は、通常の戻り値の経路を中断し、失敗の情報を伝える仕組みである。下の関数は 0 以上の活動時間（分）だけを受け付ける。負の値なら `throw` に進み、通常の return は実行しない。呼び出し側は失敗しうるところを `try` に入れる。`catch(e)` は例外を受け取り、ここでは呼び出し履歴全体ではなくメッセージだけを表示する。その後、5 の呼び出しは通常どおり実行される。不正な入力への対応を選んだ例であり、あらゆるエラーを握りつぶす方法ではない。

[実行用ファイル](../course/06-errors.xtal)

```xtal
fun checked_minutes(n){
    if(n < 0){
        throw "minutes must not be negative";
    }
    return n;
}
try{
    println(checked_minutes(-5));
}catch(e){
    println(e.message);
}
println(checked_minutes(5));
```

期待される出力：

```text
minutes must not be negative
5
```

## 第 7 課：一週間の活動時間を集計する

集計ツールは記録した活動時間（分）の配列と、省略できる一日の目標を受け取る。最初の関数は分単位の合計時間と目標に届いた日数を返す。次の関数は結果を表示する。役割を分けると、表示形式に関係なく計算だけをテストできる。まず末尾の三つの `show` から読み、普通の週、空の週、不正な記録を含む週が渡ると分かってから、`weekly_stats` の実行順を追う。

- **通常の入力：** `[15,25,20]` の合計は 60。25 と 20 はどちらも目標の 20 に届くので、日数は 2。

- **空の入力：** イテレータの本体には入らない。二つの初期値が 0 のまま返る。

- **不正な入力：** 負の値に達すると要約表示の前に例外が発生する。その呼び出しは代わりにメッセージを表示する。通常例一つでは、ほかの二つの経路を確認できない。

`weekly_stats(minutes, goal: goal)` は外側の `minutes` を位置で渡す。コロンの左の `goal` は呼び出される関数の仮引数名、右は `show` が持つ現在の `goal` の値である。外側への代入ではない。表示では `total.to_s` が整数を文字列へ変え、`"total: " ~ total.to_s` がラベルを前に付ける。配列の要素は活動時間（分）を表す数値だと仮定する。負の値を確認する例であり、任意の文字列など、すべての不正入力は扱っていない。

[実行用ファイル](../course/07-capstone.xtal)

```xtal
fun weekly_stats(minutes, goal: 20){
    total: 0;
    reached: 0;
    minutes{ |n|
        if(n < 0){
            throw "minutes must not be negative";
        }
        total += n;
        if(n >= goal){
            ++reached;
        }
    }
    return total, reached;
}
fun show(minutes, goal: 20){
    try{
        total,reached: weekly_stats(minutes, goal: goal);
        println("total: " ~ total.to_s);
        println("days at goal: " ~ reached.to_s);
    }catch(e){
        println(e.message);
    }
}
show([15,25,20]);
show([]);
show([10,-1,30]);
```

期待される出力：

```text
total: 60
days at goal: 2
total: 0
days at goal: 0
minutes must not be negative
```

### 練習と解答：表示を通さず計算を試す

`weekly_stats([15,25,20], goal: 25)` を呼び、二つの値を受け取る。`show` を使わず、合計と日数だけを一行ずつ表示する。目標を上げるとどちらが変わるか予想してから動かす。解答ではループを複製せず、同じ計算を呼び出す。

[実行用ファイル](../course/07-exercise.xtal)

```xtal
fun weekly_stats(minutes, goal: 20){
    total: 0;
    reached: 0;
    minutes{ |n|
        if(n < 0){
            throw "minutes must not be negative";
        }
        total += n;
        if(n >= goal){
            ++reached;
        }
    }
    return total, reached;
}
total,reached: weekly_stats([15,25,20], goal: 25);
println(total);
println(reached);
```

期待される出力：

```text
60
1
```

### 次の一歩：起動時に値を渡す

これまでは活動時間（分）をスクリプトに書いた。毎回コードを書き換えずに値を渡すには、下のブロックを `activity.xtal` として保存し、二つのコマンドを試す。この例のようにフラグを付けない場合、組み込みの Array `argv` の添字 0 はスクリプトのファイル名で、添字 1 に最初の入力値が入る。`argv.size < 2` ならラベルがない。シェルの `evening walk` を囲む引用符は二語を一つの引数にするためで、値には含まれない。ここでは文字ラベルだけを受け取り、任意の時間データの解析や検証は行わない。

[実行用ファイル](../course/07-arguments.xtal)

```xtal
if(argv.size < 2){
    println("give an activity name");
}else{
    println("track: " ~ argv[1]);
}
```

期待される出力：

```text
give an activity name
```

```sh
bin/xtal.exe activity.xtal
bin/xtal.exe activity.xtal "evening walk"
```

最初は `give an activity name`、二番目は `track: evening walk` と表示する。練習として引用符付きの語句を `walk` に変えて予想する。解答は `track: walk` である。出典：[gcc/xtal.cpp:50–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L50-L64)。

## この先でできること

入力から出力まで説明でき、要件を変更するときは通常・空・失敗の例を選んで確かめられるようになった。活動時間（分）の一覧を変えたり、既定の目標を変えたりして、実行前に予想を書いてみよう。[言語ラボ](27-language-laboratory.md)では構文の境界を、[オブジェクトラボ](28-object-laboratory.md)では呼び出し、フィールド、継承を詳しく扱う。[C++ コース](29-native-value-boundary.md)は任意で、短い C++ の読み方、コンパイラ、ポインタとオブジェクトの寿命の理解が前提である。ここまでの Xtal スクリプトには C++ の知識は要らない。 活動時間の数値をスクリプトに直接書くのではなくファイルから読みたくなったら、[ストリームとファイルの範囲](09-io-module.md)へ進める。

[Wiki の目次](README.md)
