# Lessons 6–7: pause, handle errors and finish a small project

**English** · [日本語](ja/26-course-fibers-and-project.md) · [繁體中文](zh-TW/26-course-fibers-and-project.md)

Start here after [functions and objects](25-course-functions-and-objects.md). This part uses short programs to separate two ideas: a function can pause and resume, and a program can recognize bad input without ignoring the failure. Then you will assemble the activity tracker and run three independent checks on it.

## Lesson 6: run a little, pause, and resume

A **Fiber** is a callable that remembers where it stopped. In the program below, the first call starts at the top of the body. `yield 10` gives 10 to the caller and pauses the body. The second call resumes it after that point and gets 20. The next check is `true` because the body is paused at the last yield, not finished. One more call lets the body reach its end and `is_alive` turns false. There is no timer and nothing runs in the background by itself.

[Source script](course/06-fiber.xtal)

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

Expected output:

```text
10
20
true
false
```

### Exercise and answer: add one more pause

Add a third yield for 30. Print all three values in order, and after another resume prove that the Fiber has finished. Merely adding the third yield without adding a resume is not enough. The answer lets you count exactly how many calls are made.

[Source script](course/06-exercise.xtal)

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

Expected output:

```text
10
20
30
false
```

### Handle a bad value without losing the rest of the program

An **exception** is a way to interrupt the usual result path with failure information. The function below accepts minutes only if they are non-negative. A negative number reaches `throw`, so the normal return is skipped. The caller places the possibly failing call in `try`. Its `catch(e)` handles the exception and chooses to print just its message, rather than the whole backtrace. The subsequent call with 5 runs normally. This is a deliberate decision about bad data; it is not a rule to catch and discard every error.

[Source script](course/06-errors.xtal)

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

Expected output:

```text
minutes must not be negative
5
```

## Lesson 7: build the weekly activity tracker

The tracker takes a list of recorded minutes and an optional daily goal. Its first function computes two results: total minutes and number of days at or above the goal. The second function handles presentation. This separation lets you test the calculation without depending on print formatting. Read the script from bottom to top first: the three `show` calls supply an ordinary week, an empty week, and an invalid week. Then trace the parts of `weekly_stats` in execution order.

- **Normal input:** `[15,25,20]` sums to 60. Both 25 and 20 meet the goal of 20, so the count is 2.

- **Empty input:** the iterator does not enter the body. The two initial counters stay zero and are returned.

- **Invalid input:** the negative entry throws before the summary is printed. That call prints the diagnostic message instead. A true result for the ordinary week alone would not test either of the other paths.

The call `weekly_stats(minutes, goal: goal)` passes the outer name `minutes` by position. To the left of the colon `goal` is the callee's parameter name; to the right is the current value of `goal` in `show`. This is not an assignment to the outer name. For display, `total.to_s` converts the integer to a String, and `"total: " ~ total.to_s` joins that String to the label. The examples assume the array entries are numbers of minutes. The negative test checks numbers below zero, not arbitrary text or other invalid input.

[Source script](course/07-capstone.xtal)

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

Expected output:

```text
total: 60
days at goal: 2
total: 0
days at goal: 0
minutes must not be negative
```

### Exercise and answer: test the calculation directly

Call `weekly_stats([15,25,20], goal: 25)` and bind both results. Print the plain total and count separately, without `show`. Predict which value should change when you raise the goal. The answer deliberately calls the same calculation rather than copying its loop into new code.

[Source script](course/07-exercise.xtal)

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

Expected output:

```text
60
1
```

### Next step: give the program an input at launch

So far the minutes lived in the script. To start accepting an input without changing the source every time, save the next block as `activity.xtal` and run the two commands below. With these flag-free calls, Xtal's built-in Array `argv` holds the script filename at index 0 and the first value you provide at index 1. There is no label when `argv.size < 2`. The shell quotes around `evening walk` group two words into one argument; the quotes are not part of the value. This example accepts a text label, not a program that parses and verifies arbitrary time data.

[Source script](course/07-arguments.xtal)

```xtal
if(argv.size < 2){
    println("give an activity name");
}else{
    println("track: " ~ argv[1]);
}
```

Expected output:

```text
give an activity name
```

```sh
bin/xtal.exe activity.xtal
bin/xtal.exe activity.xtal "evening walk"
```

The first command prints `give an activity name`. The second prints `track: evening walk`. As an exercise, replace the quoted phrase with `walk` and predict the line: the answer is `track: walk`. Source: [gcc/xtal.cpp:50–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L50-L64).

## What you can do next

You can now explain a script from its input to its output, change a requirement, and choose normal, empty and failing cases to verify the change. Try supplying another list of minutes or moving the default goal, and write down a prediction before running. The [language laboratory](27-language-laboratory.md) explains the edges of the syntax. The [object laboratory](28-object-laboratory.md) covers calls, fields and inheritance in depth. The [C++ track](29-native-value-boundary.md) is optional; it assumes you can read a small C++ program, use a compiler and recognize pointers and object lifetimes. There is no C++ prerequisite for writing the Xtal scripts taught here. When you are ready to read numbers from a file instead of writing them into the script, start with [streams and file scope](09-io-module.md).

[Wiki contents](README.md)
