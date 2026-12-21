# 再現手順、結果、版差、検証の限界

[English](../14-verification.md) · **日本語** · [繁體中文](../zh-TW/14-verification.md)

### ゼロからビルドして再試験
Git、GNU make、g++、ar、ranlib、strip、pthread と Python 3（比較器のみ）が必要。実測は Linux x86-64、g++ 14.2.0（Debian 14.2.0-19）。過去の事前コンパイルヘッダや生成物が混ざらない独立チェックアウトを使い、出所不明の旧バイナリは実行しない。
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
git rev-parse HEAD
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
W は**共有 docs/wiki ルートの絶対パス**。作者テストは ../test 前提なので gcc/ から実行する。Makefile は gcc/ のオブジェクト、lib/libxtal.a、bin/、事前コンパイルヘッダを書くため、独立コピーが必要。旧日本語の文字コードを含む警告は出たが、表示をきれいにする目的の改変・抑制はしていない。 [gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) · [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### 実際の検証結果
- インタプリタ -v は `xtal 1.1.0.0`。意味的パッチなしで再ビルド。Google Code 原本との比較は来歴記録を参照。
- 作者ランナーの記録回は **27/27ファイルが run_file に入り、142成功・3失敗・終了値0**。実行 #Test のないファイルもあり、ファイル数＝ケース数ではない。test_thread の test/mee は Thread 不在、test_eval.set_local_var は `eval("a = 1;")` で XRE1021。根因は未確定で、コンパイラの版が原因とは断定できない。生ログとファイルごとの出所を添付した。 [test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) · [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- ファイル単位の catch は表示しても _fail を加算しない場合があり、個別ケースの catch は加算する。通常 CLI もエラー表示で0終了し得る。負例16/17/28/33は無エラーではなく所定診断が出て合格。 [test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) · [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- 独自検証は作者ハーネスと独立。各プローブを別プロセスで起動し、stdout の完全一致、stderr または指定診断、終了値を確認する。負例の途中までの出力も JSON に記載。第11章の C++ 例は作者の142件に足さない。
- 証拠強度は異なる。Windows/VC9、Qt GUI、スレッド有効、0.9.x の実行は未検証で、任意のホストバインディングも含め合格扱いしない。

### ファイル名だけで版を決めない
本書の対象は1.1.0.0。固定 0.9.9.0 では多値テストの比較対象が異なり、0.9.4.4 はアーカイブブランチのラベル。ZIP 名だけで定数・構文・環境の同一性を推測しない。両旧版は再ビルドせず、報告にはブランチ、コミット、実ビルド、検証入力を明示する。 [固定版 0.9.9.0](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8) · [0.9.4.4 スナップショット](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)

**完了の意味：** r483 の主要な言語機構、標準ライブラリ登録、native 境界、VM、デバッガ、再現根拠を辿れる文書にした。未実測・失敗も明記。全入力・全バックエンドの形式証明でなく、「完全理解」は一つの反例・版違いで崩れる。


**再現性の補足。** 142/3 は最初に保存した1回であり固定値ではない。同一実行ファイルの追加10回はいずれも27ファイルを読み0終了し、6回が143/2、4回が142/3。Thread 不在の2件は毎回失敗し、eval.set_local_var は間欠的に失敗した。変動の原因は未確定。[各回と出力ハッシュ](../evidence/repeat-upstream.tsv)。

追加の精密検証 A01–A07 は独立した7件すべてが期待出力に一致した。第22章と `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` を参照。

[目次](README.md)
