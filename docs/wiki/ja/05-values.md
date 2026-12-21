# 実例：多値戻りは Array ではない

[English](../05-values.md) · **日本語** · [繁體中文](../zh-TW/05-values.md)

**規則：** 生成した個数と呼び出し側の受け取り枠は別である。r483 の `VMachine::adjust_values3` が個数を調整し、必要なら末尾 Values を展開／生成する。余りは単に捨てず、不足は null ではない。 [src/xtal/xtal_vmachine.cpp:411–492](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_vmachine.cpp#L411-L492) · [test/test_multiple_values.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_multiple_values.xtal)

```xtal
f: fun(){ return 5, 8, 13, 21; }
a,b: f();
println(a);             // 5
println(b is Values);   // true
println(b.size);        // 3
println(b[0]);          // 8
println(b[2]);          // 21
```

01を行ごとにしたもの。括弧付きの表示から推測せず、`is Values`・添字・サイズを調べる。Values は Iterator を継承し size・添字・比較・文字列化を持つが、可変長 Array と同じではない。 [src/xtal/xtal_bind.cpp:137–151](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L137-L151)

|生成数と受け取り枠|r483 の処理|根拠|
|---|---|---|
|同数|調整しない。一時変数なしで同時代入による交換ができる。|02、作者の swap。|
|生成数が非ゼロの枠数を上回る|先頭の各値は保持し、残りを末尾枠にまとめる。元の末尾 Values は尾部として利用できる。|01、27、VM L435以降。|
|不足、末尾が Values でない|残りは null や false でなく undefined。|02。|
|不足、末尾は Values|尾の先頭を順に広げ、余った尾は必要なら Values のまま保持し、尽きた後を undefined で埋める。|27、VM L455以降。|
|枠が0|調整処理が戻るだけで、関数の実行を省く意味ではない。|VM L419以降、原コード。|
|生成0、枠あり|枠を undefined で埋める。return のない全構文が必ずこの分岐に来ると推定しない。|VM L424以降、原コード。|

27は `3,(5,7,11)` を a,b,c に受け、3、5、および7と11を含む Values を得た。展開するのは**最後の値の尾**であり、入れ子の容器すべてを再帰的に平坦化するのではない。`[a,b]` は集合、`(a,b)` は多値、`f(...args)` は引数展開。

### 旧版との差と検証範囲
0.9.9.0 のテストは5値を2枠に受けた尾を Array リテラルと比較する。r483 は括弧の多値と比較し、今回のプローブで Values 型を直接確認した。比較一致だけでは旧型は同定できない。旧 VM の adjust_result が作るのは C++ 上 Array 派生の **MultiValue** で、単なる Array ではない。旧版の判定は原コードに基づき、0.9.9.0 を今回実行したわけではない。 [0.9.9.0 の adjust_result](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_vmachine.cpp#L2944-L2992) · [旧クラス宣言](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/src/xtal/xtal_array.h#L291-L305) · [0.9.9.0 テスト](https://github.com/SQR11211/xtal-language/blob/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8/test/test_multiple_values.xtal)

再実装では生成列と呼び出し側の要求個数を持ち、両者を調整する境界で各場合を試す。Python の tuple、Lua の多値や JavaScript の配列は比喩にすぎず、Xtal の規則の代わりにはならない。


[目次](README.md)
