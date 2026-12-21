# ゼロから学ぶ Xtal：最初のプログラムを動かす

[English](../23-start-course.md) · **日本語** · [繁體中文](../zh-TW/23-start-course.md)

ほかのプログラミング言語を知っている必要はない。このコースでは、活動時間の小さな集計プログラムを少しずつ作る。出力例は作者の Xtal 1.1.0.0（SVN r483）で確認しており、練習には実行できる解答がある。初めてなら順に進もう。リファレンスは詳しく知りたいときに引くためのもので、先に読む必要はない。

## どの環境で進めるか

**Linux：** Linux の端末で先に進もう。この手順は Linux x86-64 の Debian 13 と GCC で確認した。

**Windows：** Windows 11 または対象バージョンの Windows 10 では、[Microsoft の WSL インストール手順](https://learn.microsoft.com/en-us/windows/wsl/install)に従う。WSL（Windows Subsystem for Linux）を使うと、Windows の中で Linux 環境を動かせる。設定と必要な再起動が済んだら、スタートメニューから Ubuntu などインストールした Linux ディストリビューションを開く。初回にユーザー登録を求められたら、その画面で設定を終える。このコースの Linux コマンドは、PowerShell やコマンドプロンプトではなく、その Linux 端末で実行する。

**macOS：** Linux が動く別のマシンか、Linux の仮想マシン（VM）を使い、Linux 内でコマンドを実行する。本書が記録したのは Linux x86-64 での実行結果であり、Windows でのネイティブ実行、WSL、macOS でのネイティブ実行、macOS 上の VM では検証していない。

## 入力の前に：エディタ、端末、作業ディレクトリ

**テキストエディタ**は入力した文字を保存する。文書作成ソフトの形式ではなく、プレーンテキストを使う。**端末**は入力や貼り付けをしたコマンドを実行する。スクリプトは `hello.xtal` などの名前で保存し、エディタが勝手に `.txt` を足していないか確認する。**作業ディレクトリ**は相対パスの起点になるフォルダである。Linux では `pwd` で現在の場所を表示し、`ls` でファイルを一覧できる。`cd xtal-r483` はフォルダを移るコマンドで、スクリプトには書かない。

## 空のフォルダから Linux 用の実行環境を用意する

端末を開く。次のコマンドは道具を一つずつ調べ、見つかれば場所を、なければ `missing:` と名前を表示する。Git はリポジトリを取得し、make がビルド手順を実行し、g++ が C++ をコンパイルする。ar、ranlib、strip はライブラリや実行ファイルを扱う。また、ビルドはシステムの POSIX スレッドライブラリにリンクする。Python 3 は自動検証を選ぶときまで不要である。

```sh
for tool in git make g++ ar ranlib strip; do command -v "$tool" || printf 'missing: %s\n' "$tool"; done
```

**Debian 13** または **Ubuntu 24.04** で道具が不足していれば、以下のコマンドでインストールできる。`sudo` を使える管理権限が必要で、既に揃っているなら実行しない。他の Linux では、そのディストリビューションのパッケージ名を使う。Debian の [build-essential](https://packages.debian.org/trixie/build-essential) はコンパイラとビルドに必要なもの、[binutils](https://packages.debian.org/trixie/binutils) はバイナリ用のツールを提供する。任意の検証も実行するなら、同じパッケージ管理ツールで `python3` を入れる。これはパッケージの案内であり、別の環境にインストールして試したという意味ではない。

```sh
sudo apt update
sudo apt install git build-essential binutils
```

新しい作業フォルダを選ぶ。ここではホームフォルダ（`$HOME`）の中に `xtal-learning` を作る。同名のフォルダに既に `xtal-r483` があるなら、上書きせず別の作業フォルダ名を使う。コピーするのは行の中身だけで、端末のプロンプト、Markdown の囲み、表示された結果は入力しない。途中でエラーが出たら、次へ進む前に解決する。最後の `-v` はビルドした実行ファイルの版を表示する。

```sh
mkdir -p "$HOME/xtal-learning"
cd "$HOME/xtal-learning"
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
make -C gcc -j4 xtal
bin/xtal.exe -v
```

版の確認が成功すれば最後に `xtal 1.1.0.0` と出る。`xtal-r483` にとどまり、そこに UTF-8 のプレーンテキストで自分のスクリプトを作る。作者の古いソースだけのチェックアウトにはこのコースの例はない。最初はこの Web ページのコードをコピーすればよく、作者のテストもまだ不要である。例のファイルや自動検証を手元に置きたい場合は、公開版の Wiki を別のフォルダへ取得し、そちらは古いソース版に切り替えない。

```sh
git clone https://github.com/SQR11211/xtal-language.git ../xtal-course-docs
W="$(cd ../xtal-course-docs/docs/wiki && pwd)"
python3 "$W/verify_curriculum.py" "$PWD/bin/xtal.exe"
```

この任意の手順は `xtal-r483` の中で始め、Wiki をソースの隣に置く。`W` はその場所を記憶する。このコースをブラウザで読むだけなら飛ばしてよい。作者のテストランナーまで含めた再現は[第 14 章](14-verification.md)にある。手順は Linux で確認した。このビルドの拡張子が `.exe` でも Wine は不要である。

## 第 1 課：二行を表示する

Xtal のコード部分をチェックアウトの最上位にある `hello.xtal` へ写して保存し、端末で `bin/xtal.exe hello.xtal` を実行する。Markdown の囲みや期待される出力は、ファイルに書かない。引用符で囲んだ部分は **文字列**、つまりテキストを保持する値である。`println(...)` は組み込み関数の呼び出しで、括弧に渡した値を表示して改行する。二つ目の呼び出しでは、先に `2 + 3` を計算してから結果を渡す。ここでのセミコロンは各文の終わりを示す。

[実行用ファイル](../course/01-hello.xtal)

```xtal
println("Hello, Xtal!");
println(2 + 3);
```

期待される出力：

```text
Hello, Xtal!
5
```

### わざと失敗させて読み解く

下のコードを別のファイルに保存し、同様に実行する。つづりの間違いは意図的である。通常の出力はなく、診断に `XRE1021` と `prnitln` が現れる。r483 の CLI では、この場合も終了コードが 0 のことがある。正常なファイルと名前を見比べて `println` に直す。ファイルが見つからないという診断なら、Xtal を書き換える前に `pwd` と `ls` を確認する。古い出力が残るなら、実行したファイルを本当に保存したかを見る。 診断は**標準エラー出力**（stderr）、通常の表示は**標準出力**（stdout）に出る。端末では両方が同じ画面に見える。修正したファイルを再実行すると、診断なしで標準出力に `This name is misspelled` の一行が出る。

[実行用ファイル](../course/01-bad-name.xtal)

```xtal
prnitln("This name is misspelled");
```

### 練習と解答

新しいスクリプトで `My first Xtal program` を表示し、その後に 7 と 4 の積を表示する。呼び出しは二回使い、掛け算は引用符で囲まない。実行前に二行を予想し、自分で書いてから解答と比べる。

[実行用ファイル](../course/01-exercise.xtal)

```xtal
println("My first Xtal program");
println(7 * 4);
```

期待される出力：

```text
My first Xtal program
28
```

## 次に進む場所

- [第 2〜3 課：値に名前を付け、条件で分け、処理を繰り返す](24-course-values-and-loops.md)。

- [第 4〜5 課：関数、戻り値、オブジェクト](25-course-functions-and-objects.md)。

- [第 6〜7 課：中断、エラー処理、集計ツールの完成](26-course-fibers-and-project.md)。

この道筋は、自分で小さなスクリプトを書き、問題を調べられるようにするためのものだ。終えたら、技術ラボとリファレンスで境界条件や C++ への組み込みを学べる。共通のファイルを一括で試す場合は[教材の検証ツール](../verify_curriculum.py)を使う。

[Wiki の目次](README.md)
