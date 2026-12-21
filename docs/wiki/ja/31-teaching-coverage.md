# カバレッジガイド：作者の文書から実習へ

[English](../31-teaching-coverage.md) · **日本語** · [繁體中文](../zh-TW/31-teaching-coverage.md)

作者の Doxygen の言語・組み込み文書から、この本の説明や実行例にたどるための表である。索引にリンクがあることと、使い方を説明することは違う。最後の列で**実行確認**、**ソースで確認**、**未検証**を分ける。対象は r483 であり、特定のゲームに搭載された版ではない。

順に学ぶなら[第 23〜26 章](23-start-course.md)から始める。用語や確認結果を引くなら[第 15 章](15-coverage.md)、[作者の項目索引](18-upstream.md)、[プローブ](19-probes.md)、[精密リファレンス](22-precision.md)を使う。作者の日本語見出しは第 18 章で検索できる。古い例と実行結果が異なれば、固定した GitHub の行へ進む。

## 言語文書（doc.cpp）

|作者の区分|この Wiki で学べる場所|確認できた範囲|
|---|---|---|
|[doc/doc.cpp:1–114](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1-L114) 概要と特徴|[01](01-orientation.md)、[11](11-native.md)、[12](12-vm.md)、[15](15-coverage.md)、[23](23-start-course.md)|CLI と特定のホスト例を実行。VM の層はソースで確認。任意の複数 VM、構成、ホストは未検証。|
|[doc/doc.cpp:115–197](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L115-L197) 初めてのスクリプトから短い構文例まで|[23](23-start-course.md) → [24](24-course-values-and-loops.md) → [25](25-course-functions-and-objects.md)|保存・ビルド・実行、値、配列編集、条件、ループ、関数、ラムダ、独立したオブジェクトを実習。|
|[doc/doc.cpp:200–398](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L200-L398) 字句、スコープ、特別な名前|[02](02-lexical.md)、[03](03-state-control.md)、[27](27-language-laboratory.md)|UTF-8 の名前、最上位の filelocal/this、callee の再帰を実行。予約語表と字句解析器はソース。全エンコーディングや予約語ごとの構文は未検証。|
|[doc/doc.cpp:400–544](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L400-L544) リテラル|[02](02-lexical.md)、[27](27-language-laboratory.md)|進法、指数の例、書式 String、Text の翻訳表、入れ子の区切り、無効な区切り、保持される `\v`、混合型のリテラルを実行。区切りとエスケープの全分岐はソース。|
|[doc/doc.cpp:546–842](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L842) 関数類と Fiber|[04](04-call.md)、[08](08-fiber-exception.md)、[25](25-course-functions-and-objects.md)、[26](26-course-fibers-and-project.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|名前付き・無名関数、ブロック式ラムダ、既定値と位置引数不足、fun/method の受け手、`dofun`、双方向 yield、二つの Fiber、終了時点を実行。ホストのスケジューリングは未検証。|
|[doc/doc.cpp:844–1075](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L844-L1075) 波括弧の境界、クラス、フィールド、継承|[06](06-object.md)、[22](22-precision.md)、[28](28-object-laboratory.md)|括弧の有無を一例で比較し、手書きのアクセサ、protected/private のエラー、明示的な親の初期化と呼び出し、二基底の直接衝突を実行。複雑な継承全般の探索順は未検証。|
|[doc/doc.cpp:1077–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1077-L1275) 代入と演算子|[05](05-values.md)、[22](22-precision.md)、[24](24-course-values-and-loops.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|交換、更新、トークン表記の違い、オーバーロードの受け手、変更と置換、添字 setter の戻り値を検証。全基本型と算術の境界は未検証。|
|[doc/doc.cpp:1277–1494](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1277-L1494) 分岐と反復|[03](03-state-control.md)、[07](07-collections.md)、[24](24-course-values-and-loops.md)、[27](27-language-laboratory.md)|条件での定義、while 内の定義の拒否、switch の同一性と break、ループ、first_step の違いを実行。ブロック規約の順序はソース。反復中の任意の変更は未検証。|
|[doc/doc.cpp:1495–1947](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1495-L1947) 式、アクセス、変換、優先順位|[02](02-lexical.md)、[06](06-object.md)、[07](07-collections.md)、[22](22-precision.md)、[27](27-language-laboratory.md)、[28](28-object-laboratory.md)|範囲と変換の例、動的な名前、オプションの欠落、条件式、once の空白差を実行。演算の分類と優先順位はソースも参照する。|
|[doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) 例外と後処理|[08](08-fiber-exception.md)、[13](13-debug.md)、[26](26-course-fibers-and-project.md)、[27](27-language-laboratory.md)、[30](30-native-bindings-and-code.md)|入れ子の finally、捕捉後の継続、catch 式、実行中のコンパイル、C++ 側で段階を分ける処理を実行。例外経路の全網羅ではない。|

## 組み込み文書（usedoc.cpp）

|作者の区分|この Wiki で学べる場所|確認できた範囲|
|---|---|---|
|[doc/usedoc.cpp:19–126](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L19-L126) 初期化、ロード、例外|[11](11-native.md)、[29](29-native-value-boundary.md)、[30](30-native-bindings-and-code.md)|Linux の初期化、ファイル実行、二種類の失敗段階を実行。サービスの既定値と終了処理はソース。元の Windows 例は未検証。|
|[doc/usedoc.cpp:128–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L128-L225) メモリ上のコンパイル、AnyPtr、キャスト、管理下の生成|[29](29-native-value-boundary.md)、[30](30-native-bindings-and-code.md)|コンパイルの成功/失敗、整数・浮動小数点・文字列、型検査の失敗、組み込み型・独自型の xnew を実行。所有の境界はソース。任意の解放処理や GC 負荷は未検証。|
|[doc/usedoc.cpp:227–297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L297) 呼び出し、送信、反復、メンバーと添字|[29](29-native-value-boundary.md)|位置・名前付き呼び出し、send/send2、欠けたメンバー、Xfor/Xfor2、添字を実行。C++ の Array 直接アクセスの前提はソース。無効な添字は渡さない。|
|[doc/usedoc.cpp:299–459](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L299-L459) ファイルの戻り値、コンストラクタ、ネイティブ継承|[11](11-native.md)、[30](30-native-bindings-and-code.md)|明示/暗黙のトップレベル結果、既定と名前付きの生成、親メソッド、子/親への検査付きキャストを実行。あらゆるホスト ABI は未検証。|
|[doc/usedoc.cpp:461–479](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L479) バイトコードの生成と Code の実行|[09](09-io-module.md)、[12](12-vm.md)、[30](30-native-bindings-and-code.md)|同じビルドで自分が生成した Code を往復実行。外部ファイル、版やプラットフォームをまたぐ直列化は未検証。|

## 網羅性を調べても、完全性の証明とは混同しない

[教材の検証ツール](../verify_curriculum.py)には r483 のインタプリタのパスを渡す。共通の実習やラボを実行して出力と期待する診断コードを比較する。通常の CLI はデバッグ用の処理を飛ばせるので、`assert` だけを証拠にしない。C++ ラボは、静的ライブラリを作った後で固定チェックアウトの場所を [C++ 検証ツール](../verify_native_curriculum.py)へ渡して試す。既存の検証と命令索引は変えていない。列挙した動作を学んで再現するための拡充で、Qt GUI、Windows、任意のホスト API、全エンコーディング、スレッド有効のビルドまで合格したわけではない。

[Wiki の目次](README.md)
