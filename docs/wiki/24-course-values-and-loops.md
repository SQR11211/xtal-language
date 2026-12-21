# Lessons 2–3: names, decisions and repetition

**English** · [日本語](ja/24-course-values-and-loops.md) · [繁體中文](zh-TW/24-course-values-and-loops.md)

Continue after [your first program](23-start-course.md). Save each program in its own `.xtal` file and run `bin/xtal.exe filename.xtal` from the checkout root, replacing `filename.xtal` with its real name. The time tracker will count minutes. Start with one number and then learn to add a whole list.

## Lesson 2: store a value, then choose a branch

A name is the way you refer to a value later. `steps: 4` defines a name and gives it the value `4`. `steps = steps + 3` reads the old value, adds `3` and updates that same name. Compare the last two lines: text within quotes stays text, whereas `2 + 3` without quotes is an expression the interpreter calculates. An **expression** produces a value; a **statement** tells the program to do something, such as defining or updating a name.

[Source script](course/02-values.xtal)

```xtal
name: "Ada";
steps: 4;
steps = steps + 3;
println(name);
println(steps);
println("2 + 3");
println(2 + 3);
```

Expected output:

```text
Ada
7
2 + 3
5
```

An `if` checks a **condition** before choosing which block to run. A block is the group of statements between braces. Here `minutes >= 20` asks whether the number is at least 20. If it is true, Xtal uses the first block; otherwise it uses the `else` block. Changing the input from `25` to `15` lets you check the other branch. In Xtal, `=` updates a name; `==` compares values. Do not try to combine an update with a condition by writing `if(minutes = 20)`.

[Source script](course/02-branch.xtal)

```xtal
minutes: 25;
if(minutes >= 20){
    println("goal reached");
}else{
    println("keep going");
}
```

Expected output:

```text
goal reached
```

### Exercise and answer: how many minutes are missing?

Given 15 minutes and a goal of 20, print the missing minutes instead of `keep going`. Define a name `goal` instead of writing `20` in two places. Check the boundary: 20 minutes should already count as success. The answer starts with 15 so it prints the shortfall.

[Source script](course/02-exercise.xtal)

```xtal
minutes: 15;
goal: 20;
if(minutes >= goal){
    println("goal reached");
}else{
    println(goal - minutes);
}
```

Expected output:

```text
5
```

## Lesson 3: repeat and keep a running total

A `while` loop checks its condition every time before entering the body. Begin with `i: 1` and ask whether `i <= 3`. If true, print the value and add one. At 4 the answer is false, so the loop stops without printing 4. The update belongs in the body; without it this example would keep seeing the same condition and would not finish.

[Source script](course/03-while.xtal)

```xtal
i: 1;
while(i <= 3){
    println(i);
    ++i;
}
```

Expected output:

```text
1
2
3
```

Read the three parts of the `for` header from left to right. `i: 1` sets the starting value. Before each pass, `i <= 4` decides whether to run the body. After the body, `++i` adds one and the condition is checked again. `total += i` adds the current value to the variable that lives outside the loop. To trace it on paper, write the values of `i` as 1, 2, 3, 4 and the new totals as 1, 3, 6, 10. The condition becomes false at 5, so the last call prints the total once.

[Source script](course/03-loop.xtal)

```xtal
total: 0;
for(i: 1; i <= 4; ++i){
    total += i;
}
println(total);
```

Expected output:

```text
10
```

An empty Array is `[]`. Add an item at the back with `push_back(...)`. An **index** is a numeric position; the first item is at index 0 and the second at 1. A read like `minutes[0]` retrieves the first value; writing `minutes[0] = 20` replaces it without growing the array. Check `size` to see how many items there are. When size is two, index 2 is past the end, not the second element.

[Source script](course/03-array-edit.xtal)

```xtal
minutes: [];
minutes.push_back(15);
minutes.push_back(25);
println(minutes[0]);
minutes[0] = 20;
println(minutes[0]);
println(minutes.size);
```

Expected output:

```text
15
20
2
```

If a loop does not end when you expect, on this Linux terminal press Ctrl+C to stop the running program, then look at the condition and update before trying again. The program has not necessarily crashed; it may be following the instructions forever.

For a list of recorded minutes, you do not need to count indices manually. Square brackets create an **Array**, an ordered collection. The block following `minutes` runs once per item. `|n|` gives the current item a local name: here `n` is 15, then 25, then 20. `total` is outside that block so you can print it after the loop. If you define `total: 0` inside the block instead, you reset it separately for each item.

[Source script](course/03-array-loop.xtal)

```xtal
minutes: [15, 25, 20];
total: 0;
minutes{ |n|
    total += n;
}
println(total);
```

Expected output:

```text
60
```

### Exercise and answer: count qualifying days

Use the same input list, but count entries with at least 20 minutes instead of summing all minutes. Put a condition inside the loop and increment the count only inside that condition. Before looking at the answer, work out whether the last entry (exactly 20) is counted. For a second check, make the array empty; the count should stay zero.

[Source script](course/03-exercise.xtal)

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

Expected output:

```text
2
```

[Continue with functions and objects](25-course-functions-and-objects.md). If you want exact scope, truth and loop rules, see [chapter 03](03-state-control.md).

[Wiki contents](README.md)
