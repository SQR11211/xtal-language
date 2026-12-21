# Lessons 4–5: give work a name, then model a little state

**English** · [日本語](ja/25-course-functions-and-objects.md) · [繁體中文](zh-TW/25-course-functions-and-objects.md)

In [lessons 2–3](24-course-values-and-loops.md) the script could choose a branch and count items. Now give a reusable name to a calculation. Later, put the running total and its operations together in one object. Keep testing one operation at a time.

## Lesson 4: functions accept inputs and return results

A function is a reusable piece of work. `fun reached(...)` defines one named `reached`. The names in its parentheses are **parameters**. At a call site like `reached(15)`, the concrete number `15` is an **argument**. The colon in `goal: 20` in the definition gives `goal` a default. The caller can use `goal: 10` to name that optional argument explicitly. The function returns a true/false value; the outer `println` prints it. Simply writing the function's name takes the function as a value without running it. To run it with no arguments, use empty parentheses where its definition allows that call.

[Source script](course/04-functions.xtal)

```xtal
fun reached(minutes, goal: 20){
    return minutes >= goal;
}
println(reached(15));
println(reached(15, goal: 10));
```

Expected output:

```text
false
true
```

An Xtal function can return more than one value. Here `return 3, 60;` gives the caller two results, and `count,total: summary()` names them in order. This example deliberately matches the two result slots. If the counts differ, read the verified rules in [chapter 05](05-values.md): missing slots and extra values do not behave as ordinary array indexing.

[Source script](course/04-returns.xtal)

```xtal
fun summary(){
    return 3, 60;
}
count,total: summary();
println(count);
println(total);
```

Expected output:

```text
3
60
```

You can also update several names at once. In `left,right = right,left`, Xtal reads both old values before writing new ones. This switches the values without a temporary name. Two ordinary statements `left = right; right = left;` would instead copy the original right-hand value into both names.

[Source script](course/04-swap.xtal)

```xtal
left: 5;
right: 8;
left,right = right,left;
println(left);
println(right);
```

Expected output:

```text
8
5
```

A **lambda** is a compact way to write a function value. In `double: |n| n*2;`, the bars enclose the input name and the expression after them is the result. The lambda has no name of its own, but `double` is a name we use to refer to it. The call prints 12. The bars in a block from lesson 3 instead name an item supplied by the iterator. Similar punctuation can have a different job in context.

[Source script](course/04-lambda.xtal)

```xtal
double: |n| n*2;
println(double(6));
```

Expected output:

```text
12
```

### Exercise and answer: turn the branch into a function

Write `missing(minutes, goal: 20)` so it returns how many minutes are missing, or zero if the goal is met. Do not print inside the function. Instead, print the returned values for 15 and 25. When you reach the first `return` in a call, that invocation ends; the code below it in the same invocation will not run.

[Source script](course/04-exercise.xtal)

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

Expected output:

```text
5
0
```

## Lesson 5: find values by key and group methods into objects

An Array is measured by position; a Map uses keys you supply. `[:]` creates an empty Map. `week["Mon"] = 15` associates `"Mon"` with `15`. Reading the same key finds its value. Reading `"Sun"` in this example finds no entry, so the standard Map default is `undefined`. We use `=== undefined` explicitly here rather than assuming a missing entry is the same as the Boolean `false`. A Map can have its default changed; [chapter 07](07-collections.md) shows that separately.

[Source script](course/05-map.xtal)

```xtal
week: [:];
week["Mon"] = 15;
week["Tue"] = 25;
println(week["Mon"]);
println(week["Sun"] === undefined);
```

Expected output:

```text
15
true
```

A **class** is a definition that describes how to make objects with the same operations. Every call to `Tracker()` creates a particular object, or **instance**. Each instance can keep its own `_minutes` field. The `+` marker on this field makes a readable/writable property named `minutes`; call it from outside without the underscore. Inside the method, `_minutes` is the stored field. First give this tracker a starting value through `t.minutes = 0`, then call `t.add(15)`. The result is 15 and the change stays in the object; adding 25 gives 40. A later chapter shows how to move setup into a constructor named `initialize`.

[Source script](course/05-class.xtal)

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

Expected output:

```text
15
40
40
```

### Exercise and answer: test two different trackers

Create two trackers, set both totals to zero, then add 15 to the first and 5 to the second. Print both totals. In the answer there are two calls to `Tracker()`. If you replace `b: Tracker()` with `b: a`, you give one object two names instead of making another object. Predict what happens before you try that change.

[Source script](course/05-exercise.xtal)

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

Expected output:

```text
15
5
```

[Continue with Fibers, errors and the project](26-course-fibers-and-project.md). Read [chapter 04](04-call.md) when you want exact argument rules, or [chapter 06](06-object.md) when you need the detailed member-lookup rules.

[Wiki contents](README.md)
