# 組み込みオブジェクト案内：目的に合うメソッド群を探す

[English](../21-type-guide.md) · **日本語** · [繁體中文](../zh-TW/21-type-guide.md)

宣言索引の前に使う意味の案内。以下 .foo はレシーバへの引数なし送信、::foo は名前空間／クラス成員を表す。同名でも対象や引数契約が同じとは限らない。

### 型取得、比較、変換
- **Any / Bool / Null / Undefined。** o.class と o.get_class はクラス、o.object_name は名前、o.p は観察出力でキャストではない。== は型に依る比較、=== は同一性。Null の each や空配列／Map 変換が undefined にも同じとは限らない。 [src/xtal/xtal_bind.cpp:186–220](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L220) · [src/xtal/xtal_bind.cpp:1297–1335](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1297-L1335)
- **Int / Float。** to_i/to_f/to_s は変換先。Int の f/F も float 変換の別名。times は埋め込みスクリプトにあり、原生表だけで不在としない。Range::CLOSED 等は端点を表し時間単位ではない。 [src/xtal/xtal_bind.cpp:225–309](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L225-L309)
- **String / Text。** String は intern/is_interned、is_ch、ascii、length、data_size、cat を持ち、match/scan/split の一部はスクリプト実装。Text は対訳のための文字列化・直列化入口を持つ。翻訳切替時期を考えずすべて表示済み String に置き換えない。 [src/xtal/xtal_bind.cpp:153–184](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L153-L184) · [src/xtal/xtal_bind.cpp:590–602](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L590-L602)

### 集合：キーの有無と変更の有無を分ける
- **Array。** push_front/push_back/insert は追加、pop_front/pop_back/erase は除去、front/back は読むだけ。resize/upsize/downsize は長さ変更、size/length は照会。slice は部分取得、splice はさらに除去。join(sep) は文字列、clone は新容器。整数 op_call による a(i) が全型の添字略記という意味ではない。 [src/xtal/xtal_bind.cpp:328–378](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L328-L378) · [src/xtal/xtal_array.cpp:283–357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L283-L357)
- **Map / Set。** Map は op_at と op_call を持ち、欠落時は default_value（初期 undefined）。assign/append/op_cat_assign と新規物を返す op_cat を区別する。Set は Map 派生でも each を再定義し、列挙で常に (key,value) が来るとは限らない。 [src/xtal/xtal_bind.cpp:394–434](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L434) · [src/xtal/xtal_map.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp)
- **Arguments。** length/size、ordered_arguments、named_arguments、pairs/each。添字 [key] は Int と String で別に分派。ラッパーでは名前を保持し、f(...args) を ordered_arguments の配列ひとつで置換しない。 [src/xtal/xtal_bind.cpp:459–490](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L459-L490)
- **Iterator / Iterable。** map=collect、filter=select、with_index/with_prev/zip/chain/take/cycle、畳み込みの inject、検索の find。ホスト移植では順序、早期離脱、後始末、遅延を保つ。空・1要素だけの結果では不十分。 [src/xtal/xtal_bind.cpp:1690–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1911)

### 実行、反射、エラー
- **Fun / Lambda / Fiber と NativeFun / NativeMethod。** 前者は言語の呼出対象、後者は C++ に橋渡し。呼べることと引数照合・this・実行状態の同一性は別。Fiber は is_alive/halt/reset を持つ Iterator。通常の fun はスケジューラではない。 [src/xtal/xtal_bind.cpp:434–462](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L434-L462) · [src/xtal/xtal_bind.cpp:597–609](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L597-L609)
- **Frame / Class / Code。** Frame は members/outer、Class は inherited_classes/is_inherited/overwrite と次キー指定可能な find_near_member、Code は filelocal/inspect。直接列挙、祖先探索、呼び得る全挙動は別の観察である。 [src/xtal/xtal_bind.cpp:493–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L493-L553)
- **Exception。** message/backtrace/append_backtrace を持ち、RuntimeError、CompileError、ArgumentError、IOError、YieldError 等を区別する。エラーは型・コード・段階を記録。負例16は構文、33は範囲外アクセス時。 [src/xtal/xtal_bind.cpp:802–909](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L909)

### 入出力、数学、パターン照合
- **Stream。** 文字は get_s/get_s_all/put_s/print/println/printf、位置・状態は seek/tell/size/eos、転送は pour/pour_all、保存は serialize/deserialize。get_u16be 等は端序を指定し、close と flush は別の責任。MemoryStream は resize を持ち、StringStream、FileStream、圧縮ラッパーは各々異なる構築条件がある。 [src/xtal/xtal_bind.cpp:610–727](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L727)
- **math。** 数値の特殊化があり、max/min の比較や random_range の境界を Python/C の仕様で補わない。math::PI/E は登録部分の浮動小数定数。 [src/xtal/xtal_bind.cpp:929–1101](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L929-L1101)
- **xpeg。** Element は規則の節点、Executor は入力を消費する状態で、captures、prefix/suffix、errors、tree、peek/read、bos/eos を調べられる。Executor と一致文字列は別物で走査はカーソルを進める。StreamExecutor/IteratorExecutor は別の入力元を扱う。 [src/xtal/xtal_bind.cpp:1120–1227](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1120-L1227) · [src/xtal/xtal_xpeg.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_xpeg.cpp)
- **debug / filesystem。** デバッグ hook には設定・解除・有効化・状態確認があり、filesystem は open、entries、is_directory を提供する。ともにホストの責任を含み、GUI の存在も書き込み可能性も保証しない。 [src/xtal/xtal_bind.cpp:731–782](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L731-L782) · [src/xtal/xtal_bind.cpp:902–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L902-L925)

不在に見えたら16で直接登録と別名、次に Xemb 定義・継承／委譲・ビルド条件・作者テストを確認し、最後に最短の実呼び出しで検証する。一度の反射に出なかっただけでは不在の証明にならない。


[詳細規則・反例・根拠](22-precision.md)

[目次](README.md)
