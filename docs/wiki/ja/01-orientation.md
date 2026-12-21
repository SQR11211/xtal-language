# バージョン、根拠、最初のプログラム

[English](../01-orientation.md) · **日本語** · [繁體中文](../zh-TW/01-orientation.md)

本書で扱うのは Tatsunori Ishibashi が C++ で実装した、組み込み用の動的スクリプト言語 Xtal である。Crystal ではなく、ゲームのホスト API や個々の移植版を言語仕様とはしない。スクリプトを書きたい読者はクラス・反復まで順に読み、他の処理系を検証したい場合は第5章の多値実験から Fiber、VM、検証へ進むとよい。

### 「最新版」とは何か
現存する Google Code trunk の最終スナップショットは r483（2013-11-14）、整理版 main は `e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3`。定数は 1,1,0,0 で、このコミットからビルドした CLI の出力も `xtal 1.1.0.0` である。SVN は出所、定数と実行結果は版番号を裏付ける別々の証拠である。Git に取り込んだ日はリリース日ではない。0.9.x の挙動は明示した箇所だけを比較する。 [README.md:1–16](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/README.md#L1-L16) · [src/xtal/xtal_utility.h:15–21](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_utility.h#L15-L21) · [Google Code 原プロジェクト](https://code.google.com/archive/p/xtal-language/)

### 証拠の読み分け
- **実測**：明記した作者テストまたは番号付きプローブを、このビルドと入力で実行した。全バージョンの保証ではない。
- **原コード**：固定版の分岐、登録、テスト期待値。メソッドの存在だけで全環境の実行成功とはしない。
- **作者文書**：Doxygen 原稿であり、実装より古い記述もあり得る。相違は相違として示し、実測扱いしない。
- **未検証**：該当環境または根拠が足りない。言語全体を扱うことと全入力での正しさは別であり、反例も記録する。

### 最短の編集・実行手順
`hello.xtal` に `println("Hello, Xtal");` と書き、ルートで `bin/xtal.exe hello.xtal` を実行する。Linux でもこの名前で、Wine は不要。println は組み込み関数、`"text".p` はレシーバを返すメソッド送信であり、副作用まで同じとは限らない。stdout・stderr・終了値の三つを保存し、「落ちなかった」だけで合格にしない。古いバイナリは同梱せず、第14章の手順で構築する。

```xtal
notes: [2, 5, 8];
total: 0;
notes{ |n| total += n; }
println(total); // 15：定義、ブロック、呼び出しをまとめて見る
```

ここではコロンで局所名を定義し、Array に値を持たせ、ブロックで消費してから合計を出力する。ゲームの更新周期、時間単位、描画 API は不要。テキスト .xtal、Code オブジェクト、直列化、GUI デバッガ、ホストメソッドを別の層として扱う。 [doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) · [gcc/xtal.cpp:41–106](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L41-L106)


[目次](README.md)
