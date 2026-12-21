# 第 2–3 課：名稱、判斷與重複

[English](../24-course-values-and-loops.md) · [日本語](../ja/24-course-values-and-loops.md) · **繁體中文**

請先完成[第一支程式](23-start-course.md)。每個範例另存成一支 `.xtal`，在專案最上層用 `bin/xtal.exe filename.xtal` 執行，把 `filename.xtal` 換成實際的檔名。最後的統計工具會記錄分鐘數；我們先從一個數字開始，再練習把整份清單加起來。

## 第 2 課：保存一個值，再用條件做選擇

名稱讓你之後還能找到一個值。`steps: 4` 定義名稱並把 `4` 放進去；`steps = steps + 3` 讀出舊值、加上 `3`，再寫回原本的名稱。比較最後兩行：有引號的內容保持原樣，是文字；沒有引號的 `2 + 3` 會被算成結果。**表示式**會產生值，**陳述式**則指示程式採取動作，例如定義或更新名稱。

[可執行腳本](../course/02-values.xtal)

```xtal
name: "Ada";
steps: 4;
steps = steps + 3;
println(name);
println(steps);
println("2 + 3");
println(2 + 3);
```

預期輸出：

```text
Ada
7
2 + 3
5
```

`if` 先檢查**條件**，再挑要跑哪個區塊。區塊是一組寫在大括號裡的陳述式。`minutes >= 20` 問的是數值有沒有到 20。為真就跑第一個區塊，否則跑 `else`。把 `25` 改成 `15`，可以檢查另一條路。在 Xtal 裡，`=` 改值，`==` 比較值；不要用 `if(minutes = 20)` 想在判斷時順便賦值。

[可執行腳本](../course/02-branch.xtal)

```xtal
minutes: 25;
if(minutes >= 20){
    println("goal reached");
}else{
    println("keep going");
}
```

預期輸出：

```text
goal reached
```

### 練習與解答：還差幾分鐘？

假設活動了 15 分鐘，目標是 20 分鐘，把 `keep going` 改成印出還差的分鐘數。請定義名稱 `goal`，不要在兩個地方都寫死 `20`。也別忘了檢查邊界：剛好 20 分鐘就算達標。解答用 15 分鐘，所以會印出差額。

[可執行腳本](../course/02-exercise.xtal)

```xtal
minutes: 15;
goal: 20;
if(minutes >= goal){
    println("goal reached");
}else{
    println(goal - minutes);
}
```

預期輸出：

```text
5
```

## 第 3 課：重複執行並累計

`while` 每次進區塊之前都會檢查條件。先設 `i: 1`，問 `i <= 3` 是否成立。成立就印出目前的值，再加一。數到 4 時條件變成假，所以不會印 4。更新數值要寫在區塊裡；在這個例子中，若沒更新，程式會一直遇到同一個條件，迴圈不會停止。

[可執行腳本](../course/03-while.xtal)

```xtal
i: 1;
while(i <= 3){
    println(i);
    ++i;
}
```

預期輸出：

```text
1
2
3
```

`for` 的括號有三部分，從左往右看。`i: 1` 設定起點。每圈開始前，用 `i <= 4` 判斷要不要進區塊。跑完區塊，用 `++i` 加一，再回頭檢查條件。`total += i` 把目前的值加到迴圈外定義的變數。可以用紙筆追：`i` 依序是 1、2、3、4，累計值依序是 1、3、6、10。`i` 到 5 時條件不成立，因此離開迴圈後只印一次總和。

[可執行腳本](../course/03-loop.xtal)

```xtal
total: 0;
for(i: 1; i <= 4; ++i){
    total += i;
}
println(total);
```

預期輸出：

```text
10
```

空陣列寫成 `[]`，`push_back(...)` 把一個元素加在尾端。**索引**是表示位置的編號，第一個位置是 0，第二個是 1。`minutes[0]` 讀出第一個值，`minutes[0] = 20` 則替換該值，不會增加項目數。用 `size` 查看項目數；若有兩個項目，索引 2 已經超出末端，不是第二個元素。

[可執行腳本](../course/03-array-edit.xtal)

```xtal
minutes: [];
minutes.push_back(15);
minutes.push_back(25);
println(minutes[0]);
minutes[0] = 20;
println(minutes[0]);
println(minutes.size);
```

預期輸出：

```text
15
20
2
```

若迴圈沒在預期時停止，可在這個 Linux 終端機按 Ctrl+C 停止程式，檢查條件與更新，再試一次。它不一定是當掉，也可能只是照指令一直重複。

如果資料本來就是一份分鐘清單，不必手動數索引。中括號建立有順序的容器 **Array**，也就是陣列。接在 `minutes` 後的區塊會對每個元素跑一次。`|n|` 替目前的元素取一個區域名稱，所以 `n` 依序是 15、25、20。`total` 定義在區塊外，迴圈跑完還能印出；若把 `total: 0` 放進區塊，每處理一項就會重新歸零。

[可執行腳本](../course/03-array-loop.xtal)

```xtal
minutes: [15, 25, 20];
total: 0;
minutes{ |n|
    total += n;
}
println(total);
```

預期輸出：

```text
60
```

### 練習與解答：數一數達標天數

沿用相同輸入，但不要加總分鐘數，改成數有幾項至少 20 分鐘。把判斷放進迴圈，只有條件成立才把次數加一。看答案前想想尾端剛好 20 的那項算不算。也可以把陣列改成空的再驗證一次，計數應保持 0。

[可執行腳本](../course/03-exercise.xtal)

```xtal
minutes: [15, 25, 20];
count: 0;
minutes{ |n|
    if(n >= 20){
        ++count;
    }
}
println(count);
```

預期輸出：

```text
2
```

[接著學函式與物件](25-course-functions-and-objects.md)。要查作用域、條件真假與迴圈的確切規則，見[第 03 章](03-state-control.md)。

[Wiki 目錄](README.md)
