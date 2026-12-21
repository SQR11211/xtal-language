# Functions, methods, lambdas and argument contracts

**English** · [日本語](ja/04-call.md) · [繁體中文](zh-TW/04-call.md)

### Tell a value apart from a call
|Syntax|What actually happens|
|---|---|
|`x: f;`|This gives the function a new name without running it. To run a free function with no arguments, write `f()`.|
|`o.m`|This sends a message with no arguments to `o`. If that method reads a property, its body can still change state.|
|`o::m`|Fetch the member itself instead of sending a message. If callable, invoke it with parentheses.|
|`f: fun(x) x+1;`|Expression body returns the expression; use explicit return for a desired result from a brace body.|
|`o.?m()`|If the method is missing, the result is `undefined` (Probe 25). If it exists and throws an error, the optional form does not hide that error.|
Source: [doc/doc.cpp:546–596](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L596) · [doc/doc.cpp:1692–1771](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1771)

### Who supplies this?
`this` is the object a call is working with. A `fun` retains the `this` from where it was defined. If a method returns `fun{ return this.n; }` and you later call it without an object prefix, it still reads the original object's `n`: Probe 34 prints `11`. A `method` takes its receiver from the call, so `obj.m()` supplies `obj`. In a class, `m(x){…}` is short for a method; `m: fun…` does not get the same binding. A Fiber captures `this` like `fun` but can pause. `callee` is the callable itself, not the code that called it. [doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744)

### Positional, named, default and forwarded arguments
Arguments are the values you give a callable; parameters are the names in its definition. With `f: fun(x,y:4,z:3) x*100+y*10+z`, `f(1,z:8,y:2)` returns `128` because the named arguments match their parameters by name, not by order. `f(1)` uses the defaults and returns `143` (Probe 05). In `fun(a,...rest)`, `rest` is an `Arguments` object holding the remaining positional and named inputs. `rest[0]` and `rest["named"]` read different parts. `f(rest)` passes one object; `f(...rest)` spreads the arguments back out (Probe 36 returns `9` and `4`). Several arguments and a single `Values` argument are not generally interchangeable. [test/test_fun.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fun.xtal) · [src/xtal/xtal_bind.cpp:462–496](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L462-L496)

A lambda is a small anonymous function written here as `|a,b| expr`. Its inputs follow rules much like multiple assignment, not the default or named parameter matching of `fun`. Probe 32 passes `(5,6)` to `l` and gets `11`. With `v:|a| a`, `v(3,9) is Values` is true. The manual says that lambdas cannot declare defaults or keyword parameters. One old comment does not agree with `5+6`; trust the runnable result over the comment. [doc/doc.cpp:645–666](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L645-L666)

### Component boundaries
A function is a value you can store, return, or pass to an iterator to use on each item. In a `select` / `map` pipeline, `|v| v*3` may run only when someone reads from the pipeline. Likewise, the name of a host callback, a function handed to another component to run later, does not tell you when it runs, how many results are expected, or whether it can call back into the same component. When tracing a call, identify who supplies `this`, who asks for results, and who keeps the callable alive.


[Contents](README.md)
