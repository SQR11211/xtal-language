# 再現手順、結果、版差、検証の限界

[English](../14-verification.md) · **日本語** · [繁體中文](../zh-TW/14-verification.md)

### ゼロからビルドして再試験
以下の手順は Linux の端末で実行する。Git、GNU make、g++、ar、ranlib、strip、pthread が必要で、検証スクリプトには Python 3 を使う。この本では Linux x86-64 と g++ 14.2.0（Debian 14.2.0-19）を使った。古いオブジェクトやプリコンパイル済みヘッダが混ざらないよう、新規のチェックアウトから始める。出所が分からない昔の実行ファイルは使わない。
```sh
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach 7507f5c57a9eda6b51cacb955bf9a57ff9600b4f
git rev-parse HEAD
git diff --exit-code e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3 HEAD -- src gcc test vc9
W="$PWD/docs/wiki"
make -C gcc -j4 xtal
bin/xtal.exe -v
make -C gcc ../bin/test.exe
(cd gcc && ../bin/test.exe) > upstream.log 2>&1
python3 "$W/verify.py" "$PWD/bin/xtal.exe"
```
コミットが二つあるのは、Wiki の検証スクリプトを含む固定版が `7507f5c…`、本書で原ソースの出典に使うミラーの版が `e26c24b…` だからである。ソース、ビルド、テストの指定ディレクトリは一致するので、上の `git diff` は何も表示しないはずだ。`W` は共通の `docs/wiki` を指す。作者のランナーは `../test` を読むため `gcc/` から起動し、出力を `upstream.log` に保存する。ビルドでは `gcc/` にオブジェクト、`lib/libxtal.a` に静的ライブラリ、`bin/` に実行ファイルを作り、プリコンパイル済みヘッダも生成する。旧い日本語エンコーディングなどの警告は出たが、結果を変えるためのソース修正や警告抑止は行っていない。 [gcc/Makefile:1–56](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/Makefile#L1-L56) · [gcc/test.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp)

### 実際の検証結果
- 再ビルドしたインタプリタを `-v` で実行すると `xtal 1.1.0.0` と表示される。言語の動作を変えるパッチは当てていない。Google Code との比較は来歴の記録にある。
- 保存した初回の実行では、作者のランナーが **27 ファイルすべて**で `run_file` に入り、終了コードは 0 でも **成功 142、失敗 3** だった。ファイルによっては実行可能な `#Test` がなく、ファイル数とケース数は異なる。`test_thread.test` と `.mee` は `Thread` を使えずに失敗した。`test_eval.set_local_var` では `eval("a = 1;")` の付近で `XRE1021` が出た。原因は未確定で、コンパイラの版の問題だと分かったわけではない。全出力とファイル索引も参照できる。 [test/test_thread.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_thread.xtal) · [test/test_eval.xtal:137–144](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_eval.xtal#L137-L144)
- 作者のランナーにはファイル単位と名前付きケース単位、二段階の例外処理がある。ファイル側は `_fail` を増やさずにエラーを表示でき、ケース側は `_fail` を増やす。通常の CLI も、エラーを表示しながら終了コードが 0 の場合がある。プローブ 16、17、28、33 ではわざとエラーを起こす。予想した診断が出れば合格であり、何も出ないことが合格条件ではない。 [test/exec.xtal:21–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L21-L35) · [test/exec.xtal:53–84](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L53-L84)
- Wiki の検証ツールはプローブごとに新しいプロセスを起動し、標準出力、標準エラーまたは診断、終了コードを確認する。意図的に失敗させる例には途中までの出力も JSON に記録している。第 11 章の C++ の例は別の検証で、作者の成功 142 件には含めない。
- 証拠強度は異なる。Windows/VC9、Qt GUI、スレッド有効、0.9.x の実行は未検証で、任意のホストバインディングも含め合格扱いしない。

### ファイル名だけで版を決めない
この本の例は 1.1.0.0 を対象にする。固定した 0.9.9.0 のソースには異なる多値返却のテストがあり、0.9.4.4 はアーカイブのラベルである。旧版はいずれもここでは再ビルドしていない。ZIP の名前から定数、構文、ハードウェアでの挙動は分からない。結果を比べるときはブランチ、コミット、実際のビルド、正確な入力を残せば、どの版の例かを混同せずに済む。 [固定版 0.9.9.0](https://github.com/SQR11211/xtal-language/tree/2d3bae2584acd3bd0c1ddf03f71a78d200db8cc8) · [0.9.4.4 スナップショット](https://github.com/SQR11211/xtal-language/tree/b288eedc0a32a7c942a00536ac8cc82f66650e88)

**この確認で分かること：** 本書から言語、ライブラリの登録、C++ との境界、VM、デバッガの根拠と再現手順をたどれる。失敗と未検証の箇所も残している。すべての入力やホスト構成で動作を証明したわけではない。固定した版で反例が一つ出れば説明を見直す必要があり、別の版の結果にはその版を明記する。


**再現性の補足。** 142/3 は最初に保存した1回であり固定値ではない。同一実行ファイルの追加10回はいずれも27ファイルを読み0終了し、6回が143/2、4回が142/3。Thread 不在の2件は毎回失敗し、eval.set_local_var は間欠的に失敗した。変動の原因は未確定。[各回と出力ハッシュ](../evidence/repeat-upstream.tsv)。

追加の精密検証 A01–A07 は独立した7件すべてが期待出力に一致した。第22章と `python3 "$W/verify.py" "$PWD/bin/xtal.exe" --advanced` を参照。

[目次](README.md)
