# デバッグ、対話ツール、よくある誤診

[English](../13-debug.md) · **日本語** · [繁體中文](../zh-TW/13-debug.md)

### 問題に合った道具を選ぶ
|入口|用途|本書の確認|
|---|---|---|
|`gcc/xtal.cpp` から作る `xtal.exe`|ファイルからスクリプトを実行する。`-v` は版を表示し、文字コードもオプションで選べる。|**実行確認。** 無改変のソースからビルドし、実行した。|
|`gcc/ix.cpp` と `ixmake` ターゲット|番号付きのプロンプトで一まとまりの入力を読み、`eval_compile` と VM の評価を通す対話ツールである。|**ソース確認。** 同じプローブファイルを繰り返す検証の代わりには使っていない。|
|`debugger/` にある Qt プロジェクト|プロジェクト、ソース、ブレークポイント、呼び出し履歴、式を表示する。デバッグ情報は別のホストから送る。|**ソース確認。** Qt4 の GUI、接続待ち受け、複数環境での動作は未検証である。|
出典：[gcc/xtal.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp) · [gcc/ix.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/ix.cpp) · [debugger/debugger.pro](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/debugger.pro) · [debugger/readme.txt](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/debugger/readme.txt)

`debugger/readme.txt` の表示が崩れたら、日本語の CP932 / Shift-JIS として開き直す。readme の例では、ホストが `Debugger` を作成して接続し、`update` を定期的に呼ぶ。ふつうの CLI でファイルを実行しただけではステップ実行にならない。アーカイブには欠けたリソースがあり、現行の Qt で GUI が動くとは確認されていない。スクリプト側のフックはブレークポイント、呼び出し、return、throw、アサーションなどのイベントに反応する。`HookInfo` の `fun`、`lineno`、`file_name`、`exception` はイベントについて伝える情報であり、GUI の機能とは分けて考える。 [src/xtal/xtal_bind.cpp:730–783](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L730-L783)

### 一つの最小実験で層を切り分ける
|症状|最初の確認|例|
|---|---|---|
|無出力でプロセス成功|stderr の CompileError・ファイル指定・デバッグ設定。|プローブ 16は構文エラーでも0終了。assert だけでは不十分。|
|配列に見える|is Values、size、添字、受け取り枠を変えて調べる。|プローブ 01、プローブ 27。|
|Fiber が一回余分に生きる|最後の yield 後が合法状態か、各呼び出しと is_alive を記録。|プローブ 09。|
|C++ にある型名が消える|Xregister、マクロ、別名、スコープ。|この構成では Method/Thread を名前解決できないが native 概念が存在しない意味ではない。|
|いつも成功終了|stdout/stderr と各テストの出現回数。|ファイル単位のエラーは総失敗数に入らない場合がある。第14章。|
|変数更新が不安定、別スコープで失敗|ビルド・デバッグコンパイルと filelocal/局所/閉包を記録し eval を縮める。|記録回で set_local_var が失敗しても eval 全体が使えないわけではない。|

### 不具合を記録する最低項目
よい不具合報告は他の人がそのまま再現できる。固定コミット、ビルドフラグ、最小の入力、根拠付きの期待値、実際の標準出力・標準エラー・終了コードを書く。ホストなしの CLI でも起きるかを添えると切り分けやすい。再現しなかったからといってホストの正しさは決まらない。説明を仕様として引用するのではなく、章からたどれる作者のテストやマニュアルを出典にする。


**再現性の補足。** 142/3 は最初に保存した1回であり固定値ではない。同一実行ファイルの追加10回はいずれも27ファイルを読み0終了し、6回が143/2、4回が142/3。Thread 不在の2件は毎回失敗し、eval.set_local_var は間欠的に失敗した。変動の原因は未確定。[各回と出力ハッシュ](../evidence/repeat-upstream.tsv)。

[目次](README.md)
