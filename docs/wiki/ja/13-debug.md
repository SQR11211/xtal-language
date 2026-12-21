# デバッグ、対話ツール、よくある誤診

[English](../13-debug.md) · **日本語** · [繁體中文](../zh-TW/13-debug.md)

### 三つの名称と異なる役割
|入口|用途|本書の確認|
|---|---|---|
|gcc/xtal.cpp の xtal.exe|バッチ実行、-v、文字コード選択。|無改変ソースからビルド・実行。|
|gcc/ix.cpp と ixmake|行番号つき対話プロンプトから単位を読み、eval_compile と VM eval。|入口の原コードを確認し、再実行可能なバッチの代用にはしていない。|
|debugger/ の Qt プロジェクト|プロジェクト、ソース、ブレークポイント、スタック、式パネル。別ホストがデータを送る。|原稿と原コードのみ。Qt4 ビルド・サービス起動・各 OS の UI は未実測。|
[gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

debugger/readme.txt は日本語 CP932/Shift-JIS。文字化けを破損と誤診しない。原例ではホストで Debugger を作って attach し、定期的に update する。通常 CLI を起動しただけではステップ実行できない。欠落資源も記録され、現代 Qt 対応を実測なしに宣言しない。スクリプト hook（breakpoint/call/return/throw/assert）と HookInfo の fun/lineno/file_name/exception は GUI とは別の層。 [src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### 一つの最小実験で層を切り分ける
|症状|最初の確認|例|
|---|---|---|
|無出力でプロセス成功|stderr の CompileError・ファイル指定・デバッグ設定。|16は構文エラーでも0終了。assert だけでは不十分。|
|配列に見える|is Values、size、添字、受け取り枠を変えて調べる。|01、27。|
|Fiber が一回余分に生きる|最後の yield 後が合法状態か、各呼び出しと is_alive を記録。|09。|
|C++ にある型名が消える|Xregister、マクロ、別名、スコープ。|この構成では Method/Thread を名前解決できないが native 概念が存在しない意味ではない。|
|いつも成功終了|stdout/stderr と各テストの出現回数。|ファイル単位のエラーは総失敗数に入らない場合がある。第14章。|
|変数更新が不安定、別スコープで失敗|ビルド・デバッグコンパイルと filelocal/局所/閉包を記録し eval を縮める。|記録回で set_local_var が失敗しても eval 全体が使えないわけではない。|

### 不具合を記録する最低項目
固定コミット・フラグ・最小入力・作者テスト／文書による期待値・実際の stdout/stderr/終了値・純 CLI で再現するかを記録する。「未再現」はホストが正しい証明ではない。章の参照先は原資料で、別の AI の説明を仕様扱いしない。


**再現性の補足。** 142/3 は最初に保存した1回であり固定値ではない。同一実行ファイルの追加10回はいずれも27ファイルを読み0終了し、6回が143/2、4回が142/3。Thread 不在の2件は毎回失敗し、eval.set_local_var は間欠的に失敗した。変動の原因は未確定。[各回と出力ハッシュ](../evidence/repeat-upstream.tsv)。

[目次](README.md)
