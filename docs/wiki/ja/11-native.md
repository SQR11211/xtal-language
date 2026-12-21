# C++ 組み込み：初期化から呼べるネイティブクラスまで

[English](../11-native.md) · **日本語** · [繁體中文](../zh-TW/11-native.md)

### 実際に動かした最小ホスト
添付の C++ と Xtal の入力を参照。WikiMeter の n と add は C++ が持つ。スクリプトは40で生成、2を加算、プロパティに9を書いて再読する。stdout は42と9の2行のみ、stderr 空、終了値0。C++→VM の初期化・生成と Xtal→C++ のメソッド・欄アクセスは確認できるが、他ホストの寿命管理までは保証しない。 [wiki_meter.cpp](../native/wiki_meter.cpp) · [interop.xtal](../native/interop.xtal)

第14章に従い原コードのルートで静的ライブラリを作り、W に**共有 Wiki ルートの絶対パス**を設定してから下記を実行する。
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```

### ホスト側の責任
1. **サービス設定。** C stdio、POSIX ファイルシステム、UTF8ChCodeLib を作り、そのポインタを Setting に渡して初期化。uninitialize まで生存させる。Windows の作者例は別の実装を使い、移植は単なるクラス名置換ではない。 [doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) · [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **型を公開。** XTAL_PREBIND(WikiMeter) の Xregister(Lib) は所属先、Xdef_ctor1(int) はコンストラクタ。XTAL_BIND(WikiMeter) の Xdef_var(n) と Xdef_method(add) が欄・メソッドを公開する。本例は cpp_class<WikiMeter>() を明示。C++ 宣言だけでは lib::WikiMeter は公開されない。 [doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) · [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **呼ぶ・取る・変換する。** AnyPtr は言語値、call はその値の呼び出し、send はレシーバへの送信、send2 は次キー付き、member は成員取得。Xid は名前を intern。to_i/to_s は変換で型確認ではない。表示が似るだけで決めず ptr_cast<T> の結果を検査する。 [doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) · [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **エラーと解放。** XTAL_CATCH_EXCEPT(e) は VM の例外状態を検査し、C++ try/catch の単純な翻訳ではない。このホストは既定 CLI と違いエラーを非ゼロ終了値に変える。AnyPtr/CodePtr を持つスコープを先に抜け、環境解体後までホスト参照を残さない。
5. **多値と所有権。** 要求結果数と取り出し箇所を確認し、Values の尾を勝手に vector にしない。SmartPtr、xnew、独自管理方式があるが、すべての生ポインタを Xtal に解放させられるわけではない。所有者を決める。 [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### 意図した対象外
GUI・通信・音声・ゲームループは使わず、エンジン変更や巨集切替で失敗も隠していない。原版の拡張が実働する最小証拠である。新規バインディングは名前解決、型／値、失敗経路を検査する。C++ シンボルが見つかっただけでは native 側の存在しか示さない。


[目次](README.md)
