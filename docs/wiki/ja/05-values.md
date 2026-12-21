# 実例：多値戻りは Array ではない

[English](../05-values.md) · **日本語** · [繁體中文](../zh-TW/05-values.md)

関数は値を一つだけでなく複数返せる。下の例では四つ返すが、受け取る変数は `a` と `b` の二つである。Xtal は `a` に `5` を入れ、残りを `Values` オブジェクトにまとめて `b` に入れる。逆に個数が足りないときは、末尾の `Values` を展開するか、足りない場所を `null` ではなく `undefined` で補う。r483 では VM の `VMachine::adjust_values3` がこの調整をする。 [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) · [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

これはプローブ 01 の手順を一行ずつにしたものである。出力の括弧から型を推測する代わりに、`is Values` で型を確認し、`size` と二つの添字も読む。`Values` は `Iterator` を継承し、反復できるほか、個数、添字、等価比較、文字列への変換を持つ。しかし、サイズを変えられる `Array` ではない。 [src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|生成数と受け取り枠|r483 の処理|根拠|
|---|---|---|
|同数|調整しない。一時変数なしで同時代入による交換ができる。|プローブ 02、作者の swap。|
|生成数が非ゼロの枠数を上回る|先頭の各値は保持し、残りを末尾枠にまとめる。元の末尾 Values は尾部として利用できる。|プローブ 01、プローブ 27、VM L435以降。|
|不足、末尾が Values でない|残りは null や false でなく undefined。|プローブ 02。|
|不足、末尾は Values|尾の先頭を順に広げ、余った尾は必要なら Values のまま保持し、尽きた後を undefined で埋める。|プローブ 27、VM L455以降。|
|枠が0|調整処理が戻るだけで、関数の実行を省く意味ではない。|VM L419以降、原コード。|
|生成0、枠あり|枠を undefined で埋める。return のない全構文が必ずこの分岐に来ると推定しない。|VM L424以降、原コード。|

プローブ 27 は `3,(5,7,11)` を `a,b,c` で受け取る。それぞれ `3`、`5`、そして `7` と `11` が入った `Values` になる。調整するのは*最後*の値にある残りの部分で、入れ子のコンテナを何でも平らにするわけではない。似た表記でも、`[a,b]` はコレクションを作り、`(a,b)` は複数の値を表し、`f(...args)` は引数を展開して渡す。

### 旧版との差と検証範囲
0.9.9.0 のテストでは五つの戻り値を二つの変数で受け取り、末尾を Array リテラルと比較する。r483 のテストでは代わりに括弧で囲んだ多値式を比較に使い、プローブ 01 では `Values` かどうかを直接確認する。等価比較だけでは旧版の型は特定できない。旧 VM の `adjust_result` が作る `MultiValue` は、C++ で `Array` を継承するクラスであり、単なる Array とは異なる。これは旧ソースからの確認で、0.9.9.0 自体をここで動かしたわけではない。 [0.9.9.0 の adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) · [旧クラス宣言](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305) · [0.9.9.0 テスト](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal)

処理系でこの動作を再現するときは、関数が返した値の並びと呼び出し側が要求した個数の両方を持つ。二つを合わせる地点にテストを置くと、どこで差が出るか分かりやすい。Python のタプル、Lua の戻り値、JavaScript の配列は理解の手がかりにはなるが、Xtal の規則の代わりにはならない。


[目次](README.md)
