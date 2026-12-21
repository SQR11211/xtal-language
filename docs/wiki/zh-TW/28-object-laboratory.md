# 物件實驗：欄位、繼承、動態名稱與修改

[English](../28-object-laboratory.md) · [日本語](../ja/28-object-laboratory.md) · **繁體中文**

[第 5 課](25-course-functions-and-objects.md)介紹了用來存分鐘數的類別。這裡要看名稱未公開時會怎樣、兩個類別供應同名方法時選誰，以及改已有的物件跟替換變數裡的值有何差別。寫法可查[第 06 章](06-object.md)，本章則用可以實跑的完整程式比對。

## 欄位可有預設值，需要引數時再用建構方法

在類別本體寫 `_n: 2;`，會把每個物件的欄位設為 2。如果初始化需要外面送進來的引數，可寫 `initialize`；它在建立執行個體時執行。類別外不要直接寫帶底線的欄位。第一個例子自訂讀取方法 `n` 和寫入方法 `set_n(v)`，而 `g.n += 5` 會經過兩者。我們在再次讀屬性之前先看讀取次數：此次 getter 只跑一次，新值是 7。這不代表每種自訂索引或接收者表示式的求值順序都已驗證。

[可執行腳本](../course/lab-field-setter.xtal)

```xtal
class Gauge{
    _n: 2;
    + _reads:0;
    n{ ++_reads; return _n; }
    set_n(v){ _n=v; }
}
g:Gauge();
g.n += 5;
println(g.reads);
println(g.n);
```

預期輸出：

```text
1
7
```

看到子類別的初始化，不要猜基底類別的準備工作會自動跑。下例的 `B.initialize` 明確以 `A::initialize(v)` 初始化目前的物件，覆寫的 `val` 也先呼叫 `A::val()`，再加三。以 5 起算會得到 9。這裡刻意用類別指定方法；普通的 `this.val()` 會依物件實際所屬的類別送出呼叫。[探針 A01](../advanced/A01-lexical-virtual.xtal) 可對照定義位置的呼叫與實際接收者的呼叫。

[可執行腳本](../course/lab-direct-parent.xtal)

```xtal
class A{
    + _v;
    initialize(v){ _v=v; }
    val{ return _v+1; }
}
class B(A){
    initialize(v){ A::initialize(v); }
    val{ return A::val()+3; }
}
println(B(5).val);
```

預期輸出：

```text
9
```

來源：[doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:999–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L999-L1058)

## 存取權限與雙基底類別的實測同名衝突

`public`（`+`）讓外部程式能用成員。下方測試從子類別的方法呼叫 `protected` 成員，從定義所在類別的方法呼叫 `private` 成員。另有兩個從外面呼叫的負例，都報 `XRE1017`。原始底線欄位又有另一層限制：可見範圍由定義它的類別本體決定。子類別和事後加進去的方法不能直接用 `_v` 讀原欄位。讀寫權限要不同時，可自行公開兩個分開的存取方法。

[可執行腳本](../course/lab-protected-private.xtal)

```xtal
class A{
    protected hidden{ return 3; }
    private secret{ return 4; }
    read_secret{ return this.secret; }
}
class B(A){ read_hidden{ return this.hidden; } }
println(B().read_hidden);
println(A().read_secret);
```

預期輸出：

```text
3
4
```

`C(A,B)` 和 `D(B,A)` 都有相同的兩個直接基底類別，只是排列相反。`C` 同時通過兩個型別檢查，也能呼叫分別來自兩個基底的不同方法。這個簡單的同名衝突中，`C().both` 印出 `B`，`D().both` 印出 `A`。這裡沒有測菱形繼承，不要套用 Python 或 C++ 的查找順序加以推廣。若有意選指定的實作，可明寫類別名稱來避免歧義。

[可執行腳本](../course/lab-two-bases.xtal)

```xtal
class A{ left{ return 11; } both{ return "A"; }}
class B{ right{ return 22; } both{ return "B"; }}
class C(A,B){}
class D(B,A){}
c:C();
println(c is A);
println(c is B);
println(c.left);
println(c.right);
println(c.both);
println(D().both);
```

預期輸出：

```text
true
true
11
22
B
A
```

- **失敗檢查：** [外部存取 protected](../course/lab-protected-denied.xtal) 和[外部存取 private](../course/lab-private-denied.xtal) 報 `XRE1017`；[外部直接讀原始欄位](../course/lab-raw-field-denied.xtal) 報 `XCE1002`；[後加方法讀欄位](../course/lab-late-raw-field-denied.xtal) 與[子類別直接讀基底欄位](../course/lab-inherited-slot-denied.xtal) 報 `XCE1023`。

來源：[doc/doc.cpp:892–934](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L892-L934) · [src/xtal/xtal_class.cpp:254–277](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L254-L277) · [src/xtal/xtal_class.cpp:574–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L574-L608)

## 用算出來的名稱新增、取出成員

把算名稱的部分放在括號裡。定義空類別 `A` 後，`A::(k):method{…}` 用 `k` 的值當名稱新增方法。`A().(k)` 按這個名稱送出呼叫；`A::(k)()` 則先取出方法，再明確呼叫。範例中的兩種選用寫法找不到名稱時會給 `undefined`。若方法存在卻丟出例外，選用語法不會替你捕捉，見[探針 A03](../advanced/A03-optional-errors.xtal)。

[可執行腳本](../course/lab-computed-name.xtal)

```xtal
class A{}
k:"value";
A::(k):method{ return 12; };
println(A().(k));
println(A::(k)());
println(A().?("missing")===undefined);
println(A::?("missing")===undefined);
```

預期輸出：

```text
12
12
true
true
```

在一般類別用 `A::v:…` 重複新增成員，[同名成員範例](../course/lab-duplicate-member.xtal)會報 `XRE1011`。獨立的 `global` 物件有另一條覆寫路徑，[兩次指定同一個全域名稱](../course/lab-global-replace.xtal)後讀到的是 34。一般類別不等於 `Class::overwrite` 或重新載入。下方的 singleton 是它自己的類別，可直接送出方法呼叫，也能先取得方法再呼叫，不只是名字前綴。

[可執行腳本](../course/lab-singleton.xtal)

```xtal
s:singleton{ f{ return 13; } };
println(s.class===s);
println(s.f);
println(s::f());
```

預期輸出：

```text
true
13
13
```

來源：[doc/doc.cpp:1692–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1808) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

## 定義時保留的 this 與呼叫時提供的接收者

下一個範例的兩個可呼叫物件都會讀 `this.n`。`fun` 在接收者為 `a` 時定義，會保留該環境。`method` 在這個例子從 `b.transfer` 裡用沒有物件前綴的 `m()` 呼叫，會收到 `b` 作為接收者。因此印出 4 和 9。即使兩者都取自同一個物件，之後在其他地方呼叫，行為也不保證相同。

[可執行腳本](../course/lab-fetched-this.xtal)

```xtal
class Meter{
    + _n;
    get_fun{ return fun{ return this.n; }; }
    get_method{ return method{ return this.n; }; }
    transfer(m){ return m(); }
}
a:Meter(); a.n=4;
b:Meter(); b.n=9;
println(b.transfer(a.get_fun));
println(b.transfer(a.get_method));
```

預期輸出：

```text
4
9
```

以大括號收尾的定義也有類似陷阱。在這個建置，[沒分組的類別範例](../course/lab-tail-call.xtal)只印出 `before`，沒報錯，結束碼也是 0；[加括號分組的範例](../course/lab-grouped-call.xtal)會依序印出 `before`、`ran`、`after`。類別表示式後面要直接呼叫成員時，請把類別表示式用括號包起來。不要把這次結果推廣到所有無括號函式或其他版本剖析器。

來源：[doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744) · [doc/doc.cpp:844–863](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L844-L863)

## 修改原物件，還是替換值？用另一個參照確認

別名是指住同一個物件的另一個名稱。複合賦值前先保存別名，之後兩邊都讀來看。第一個例子的 `op_add_assign#Int` 回傳新物件，`n+=3` 把新物件放進 `n`，`saved` 仍指著舊物件，因此看到 7 和 4。第二個例子改原欄位並回傳 `this`，兩邊都看到 7。另有內建型別比對：`~=` 會讓 Array 增長，但保存舊字串的名稱看到的內容不變。這是測到的行為，不是有 `=` 的運算子都會修改接收者。

[可執行腳本](../course/lab-custom-rebind.xtal)

```xtal
class Num{ + _v; initialize(v){ _v=v; }}
Num::op_add_assign#Int:method(i){ return Num(this.v+i); };
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

預期輸出：

```text
7
4
```

[可執行腳本](../course/lab-custom-mutate.xtal)

```xtal
class Num{
    + _v;
    initialize(v){ _v=v; }
    op_add_assign#Int(i){ _v+=i; return this; }
}
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

預期輸出：

```text
7
7
```

索引寫入的規則不同：下例的 `op_set_at#Int` 存好值後回傳 99，但 `c[0]=8` 不會用這個回傳值替換 `c`。`c===prior` 仍為真，讀索引則為 8。原作者的運算子表看起來像會重新賦值，但這個探針用身分比較抓出差異。轉換方面，`iter[]` 把元素收進 Array，`iter[:]` 把配對收進 Map。[轉換探針](../course/lab-array-map-conversion.xtal) 分別印出 `[1, 2, 3]` 和 `7`。

[可執行腳本](../course/lab-index-setter.xtal)

```xtal
class C{
    + _v;
    op_set_at#Int(i,v){ _v=v; return 99; }
    op_at#Int(i){ return _v; }
}
c:C();
prior:c;
c[0]=8;
println(c===prior);
println(c[0]);
```

預期輸出：

```text
true
8
```

來源：[doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_array.cpp:348–368](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L348-L368)

[Wiki 目錄](README.md)
