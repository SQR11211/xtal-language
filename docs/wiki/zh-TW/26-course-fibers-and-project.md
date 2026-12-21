# 第 6–7 課：暫停、處理錯誤並完成小作品

[English](../26-course-fibers-and-project.md) · [日本語](../ja/26-course-fibers-and-project.md) · **繁體中文**

請先完成[函式與物件](25-course-functions-and-objects.md)。這裡透過短程式分清楚兩件事：函式可以停在某個位置再繼續；程式也可以辨識壞輸入，而不是默默忽略錯誤。之後把學到的東西組成活動統計工具，再跑三個互相獨立的檢查。

## 第 6 課：先跑一段，暫停，再接著跑

**Fiber** 是可以呼叫、也會記住暫停位置的值。第一次呼叫從本體開頭跑，`yield 10` 把 10 交給呼叫端，然後暫停本體。第二次呼叫從那裡接下去，拿到 20。此時 `is_alive` 還是 `true`，因為只停在最後一個 yield，還沒走到結尾。再呼叫一次跑完本體，`is_alive` 才變成假。這裡沒有計時器，Fiber 也不會自己在背景執行。

[可執行腳本](../course/06-fiber.xtal)

```xtal
next_goal: fiber(){
    yield 10;
    yield 20;
}
println(next_goal());
println(next_goal());
println(next_goal.is_alive);
next_goal();
println(next_goal.is_alive);
```

預期輸出：

```text
10
20
true
false
```

### 練習與解答：多加一次暫停

新增第三個 yield，送出 30。按順序印出三個值，再多恢復一次，用 `is_alive` 確認已經結束。只加 yield、不加呼叫，程式不會自己跑到那裡。看解答時可以數一數總共呼叫了幾次。

[可執行腳本](../course/06-exercise.xtal)

```xtal
next_goal: fiber(){
    yield 10;
    yield 20;
    yield 30;
}
println(next_goal());
println(next_goal());
println(next_goal());
next_goal();
println(next_goal.is_alive);
```

預期輸出：

```text
10
20
30
false
```

### 處理不合理的輸入，讓後面的程式能繼續

**例外**會中斷正常的回傳流程，改為回報失敗資訊。下方函式只接受零以上的分鐘數，負數會走到 `throw`，就不會執行正常的回傳。呼叫端把可能出錯的地方放進 `try`，再用 `catch(e)` 接住例外。範例只印出它的訊息，不印整條呼叫堆疊；後面傳入 5 的呼叫仍正常執行。這是在明確決定怎麼處理壞資料，不是要把所有錯誤都接住後丟掉。

[可執行腳本](../course/06-errors.xtal)

```xtal
fun checked_minutes(n){
    if(n < 0){
        throw "minutes must not be negative";
    }
    return n;
}
try{
    println(checked_minutes(-5));
}catch(e){
    println(e.message);
}
println(checked_minutes(5));
```

預期輸出：

```text
minutes must not be negative
5
```

## 第 7 課：完成每週活動時間統計

這個工具接受一份分鐘數清單和可省略的每日目標。第一個函式算兩個結果：總分鐘數，以及達標天數。第二個函式負責顯示。把兩個工作分開，就能不管排版地測試計算。建議先從最下面的三個 `show` 往上看：它們依序提供一般資料、空資料、以及有錯誤的一週。搞清楚輸入後，再按執行順序追 `weekly_stats` 本體。

- **一般輸入：** `[15,25,20]` 的總和是 60。25 和 20 都達到目標 20，所以天數是 2。

- **空輸入：** 不會執行迴圈本體，直接回傳保持在零的兩個計數值。

- **不合法輸入：** 遇到負數，在印摘要之前就丟出例外；這次呼叫改為印出錯誤訊息。只跑一般資料，即使結果正確，也沒檢查到另外兩條路。

呼叫 `weekly_stats(minutes, goal: goal)` 時，`minutes` 按位置傳遞。冒號左邊的 `goal` 是被呼叫函式的參數名；右邊的 `goal` 是 `show` 手上目前的值。這不是把值寫回外層。顯示結果時，`total.to_s` 把整數轉成字串；`"total: " ~ total.to_s` 再把標籤與這個字串串起來。這些範例假設陣列的每項都是分鐘數值，刻意只測負數，不是任意文字或其他無效資料的完整驗證。

[可執行腳本](../course/07-capstone.xtal)

```xtal
fun weekly_stats(minutes, goal: 20){
    total: 0;
    reached: 0;
    minutes{ |n|
        if(n < 0){
            throw "minutes must not be negative";
        }
        total += n;
        if(n >= goal){
            ++reached;
        }
    }
    return total, reached;
}
fun show(minutes, goal: 20){
    try{
        total,reached: weekly_stats(minutes, goal: goal);
        println("total: " ~ total.to_s);
        println("days at goal: " ~ reached.to_s);
    }catch(e){
        println(e.message);
    }
}
show([15,25,20]);
show([]);
show([10,-1,30]);
```

預期輸出：

```text
total: 60
days at goal: 2
total: 0
days at goal: 0
minutes must not be negative
```

### 練習與解答：不靠顯示函式，直接測計算

呼叫 `weekly_stats([15,25,20], goal: 25)`，把兩個結果接起來。不用 `show`，直接分行印總和與天數。先預測提高目標後哪個值會改變。解答會呼叫原本的計算函式，不會把整段迴圈再抄一次。

[可執行腳本](../course/07-exercise.xtal)

```xtal
fun weekly_stats(minutes, goal: 20){
    total: 0;
    reached: 0;
    minutes{ |n|
        if(n < 0){
            throw "minutes must not be negative";
        }
        total += n;
        if(n >= goal){
            ++reached;
        }
    }
    return total, reached;
}
total,reached: weekly_stats([15,25,20], goal: 25);
println(total);
println(reached);
```

預期輸出：

```text
60
1
```

### 下一步：執行時提供輸入

目前的分鐘數是寫在腳本裡的。要讓使用者不用每次改原始碼就能提供輸入，把下方的程式碼存成 `activity.xtal`，再跑下面兩條指令。在這種不加選項的執行方式下，Xtal 的內建陣列 `argv` 在索引 0 放腳本檔名，索引 1 才是第一個由你提供的值。`argv.size < 2` 就代表沒有輸入標籤。終端機中 `evening walk` 外的引號負責把兩個字合成一個引數，引號本身不會進到值裡。這個例子只收文字標籤，並不是能剖析與驗證任意時間資料的程式。

[可執行腳本](../course/07-arguments.xtal)

```xtal
if(argv.size < 2){
    println("give an activity name");
}else{
    println("track: " ~ argv[1]);
}
```

預期輸出：

```text
give an activity name
```

```sh
bin/xtal.exe activity.xtal
bin/xtal.exe activity.xtal "evening walk"
```

第一條指令印出 `give an activity name`，第二條印出 `track: evening walk`。練習時將引號內的片語換成 `walk`，先預測再執行；解答是 `track: walk`。來源：[gcc/xtal.cpp:50–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L50-L64)。

## 接下來可以做什麼

現在你可以從輸入一路說明腳本怎麼得到輸出、試著改需求，再選一般、空白與失敗案例驗證。可以換一組分鐘數或改預設目標，先寫下預測再執行。[語言實驗](27-language-laboratory.md)補語法的邊界，[物件實驗](28-object-laboratory.md)深入說明呼叫、欄位與繼承。[C++ 路線](29-native-value-boundary.md)是選讀，才需要能讀短的 C++ 程式、會用編譯器，並理解指標及物件生命週期。一路寫到這裡的 Xtal 腳本並不需要 C++ 知識。 等你想從檔案讀分鐘數、而非寫死在腳本裡，可接著讀[串流與檔案作用域](09-io-module.md)。

[Wiki 目錄](README.md)
