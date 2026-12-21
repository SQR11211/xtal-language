# 第 4–5 課：替處理取名，再把資料與行為放在一起

[English](../25-course-functions-and-objects.md) · [日本語](../ja/25-course-functions-and-objects.md) · **繁體中文**

在[第 2–3 課](24-course-values-and-loops.md)，腳本已經能做判斷並數出符合條件的項目。接著替一個可以重複使用的計算取名字，再把總和與操作它的方法放進同一個物件。請一次只測一項行為。

## 第 4 課：函式接收引數、回傳結果

函式是一段可以反覆使用的處理。`fun reached(...)` 定義名為 `reached` 的函式。定義括號裡的名稱是**參數**，呼叫端實際交給它的值，例如 `reached(15)` 裡的 `15`，是**引數**。定義中的 `goal: 20` 提供預設值，呼叫端可以用 `goal: 10` 明確指定這個選用引數。函式回傳代表真假的值，外面的 `println` 才把它印出來。只寫函式名稱是取出函式本身，不會執行。若函式允許不帶引數呼叫，才用空括號執行。

[可執行腳本](../course/04-functions.xtal)

```xtal
fun reached(minutes, goal: 20){
    return minutes >= goal;
}
println(reached(15));
println(reached(15, goal: 10));
```

預期輸出：

```text
false
true
```

Xtal 函式可以回傳不只一個值。`return 3, 60;` 交出兩個結果，`count,total: summary()` 依序替它們取名。這裡故意讓回傳值和接收變數都是兩個。如果數量不一樣，請查[第 05 章](05-values.md)的驗證規則；缺值和多出的值不等同普通的陣列索引。

[可執行腳本](../course/04-returns.xtal)

```xtal
fun summary(){
    return 3, 60;
}
count,total: summary();
println(count);
println(total);
```

預期輸出：

```text
3
60
```

也能同時更新多個名稱。`left,right = right,left` 會先讀出右邊兩個舊值，再開始寫入，所以不用暫存變數就能交換。如果分成兩句 `left = right; right = left;`，原本右邊的值最後會被複製到兩個名稱。

[可執行腳本](../course/04-swap.xtal)

```xtal
left: 5;
right: 8;
left,right = right,left;
println(left);
println(right);
```

預期輸出：

```text
8
5
```

**Lambda** 是簡短寫出函式值的方式。`double: |n| n*2;` 裡的直線包住輸入名稱，後面的表示式就是結果。Lambda 本身沒有名字，`double` 是我們用來指向它的名稱。呼叫會印出 12。第 3 課的區塊也有直線，但那裡是替迭代器送來的元素取名。同一種符號，出現的位置不同，用途也不同。

[可執行腳本](../course/04-lambda.xtal)

```xtal
double: |n| n*2;
println(double(6));
```

預期輸出：

```text
12
```

### 練習與解答：把條件判斷包進函式

撰寫 `missing(minutes, goal: 20)`，回傳還差幾分鐘；若已經達標則回傳零。函式裡不要印東西，改在外面印出傳入 15 與 25 各自的回傳值。一輪呼叫碰到 `return` 就會結束，該次呼叫不會再跑下方的陳述式。

[可執行腳本](../course/04-exercise.xtal)

```xtal
fun missing(minutes, goal: 20){
    if(minutes >= goal){
        return 0;
    }
    return goal - minutes;
}
println(missing(15));
println(missing(25));
```

預期輸出：

```text
5
0
```

## 第 5 課：用鍵查值，並把相關方法放進物件

Array 按位置查值，Map 則按你提供的鍵查值。`[:]` 建立空 Map，`week["Mon"] = 15` 把鍵 `"Mon"` 和值 `15` 關聯起來。用同一個鍵就可以讀回。這個例子沒有存 `"Sun"`，所以會得到 Map 原本的缺鍵預設值 `undefined`。這裡明確用 `=== undefined` 檢查，不把缺少項目和布林值 `false` 當成同一件事。Map 的預設值可以改，細節見[第 07 章](07-collections.md)。

[可執行腳本](../course/05-map.xtal)

```xtal
week: [:];
week["Mon"] = 15;
week["Tue"] = 25;
println(week["Mon"]);
println(week["Sun"] === undefined);
```

預期輸出：

```text
15
true
```

**類別**說明怎麼建立一群有同樣操作的物件。每次呼叫 `Tracker()` 會得到一個獨立物件，也就是**執行個體**，各自可以存自己的 `_minutes` 欄位。欄位前的 `+` 公開可讀寫的屬性 `minutes`，從外面使用不加底線；方法裡的 `_minutes` 才是實際儲存資料的欄位。先用 `t.minutes = 0` 設好起點，再呼叫 `t.add(15)`，它回傳 15，修改後的值也留在物件裡。再加 25 就變成 40。後面會示範把準備工作移進名為 `initialize` 的建構方法。

[可執行腳本](../course/05-class.xtal)

```xtal
class Tracker{
    + _minutes;
    add(n){
        _minutes += n;
        return _minutes;
    }
}
t: Tracker();
t.minutes = 0;
println(t.add(15));
println(t.add(25));
println(t.minutes);
```

預期輸出：

```text
15
40
40
```

### 練習與解答：確認兩個計數器彼此獨立

建立兩個計數器，都先把總和設為零。第一個加 15，第二個加 5，最後分別印出總和。解答呼叫 `Tracker()` 兩次。若把 `b: Tracker()` 換成 `b: a`，是給同一個物件兩個名稱，不是建立另一個物件。改之前先猜猜結果。

[可執行腳本](../course/05-exercise.xtal)

```xtal
class Tracker{
    + _minutes;
    add(n){
        _minutes += n;
        return _minutes;
    }
}
a: Tracker();
b: Tracker();
a.minutes = 0;
b.minutes = 0;
a.add(15);
b.add(5);
println(a.minutes);
println(b.minutes);
```

預期輸出：

```text
15
5
```

[接著學 Fiber、錯誤處理與小作品](26-course-fibers-and-project.md)。想查精確的引數規則見[第 04 章](04-call.md)，需要詳細的成員查找規則見[第 06 章](06-object.md)。

[Wiki 目錄](README.md)
