# Fibers, exceptions and resumable control flow

**English** · [日本語](ja/08-fiber-exception.md) · [繁體中文](zh-TW/08-fiber-exception.md)

### Pause a function and send a value back

A Fiber remembers where it stopped, so you can call it again to resume it. Read these calls in order: the first supplies an ordinary argument; the second gives a value back to the suspended `yield`.
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5: start with x = 4 and yield x + 1
println(f(7));       // 14: resume the previous yield with 7 and yield again
println(f.is_alive); // true: the Fiber is paused, not done
f();                 // resume once more to finish
println(f.is_alive); // false
```
This is Probe 09. `yield 5` hands the value `5` to the caller; it does not wait five seconds or frames. The Fiber only continues if something resumes it. Arguments to the first call and values passed to a paused `yield` are separate; the author also tests sending `(20,40)` back into a yield. The scheduling example shows one host's policy for choosing when to resume, not a clock defined by the language. An older example uses `is_finished`, but r483's observed API here is `is_alive`. [test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) · [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|State or event|Observation|
|---|---|
|Created, not entered|The upstream test sees is_alive true; body output has not happened.|
|Suspended at yield|Position, locals and the value exchange with the caller are preserved until resume.|
|After the last yield, before the next call|It is still alive. Seeing the last expected item does not mean the Fiber has finished; resume it once more for the return.|
|Normal return or early termination|It is not an ongoing data source. halt, reset and block_break are separate operations/events.|
|Failure|An error before versus after the first yield can surface in different invocations; upstream separates except0 and except.|

### Fiber is not Thread
A Fiber can be called like a function and read like an iterator, without starting an operating-system thread. Its related types are `Fun` and `Iterator`; you can consume it with `each` or with a block. The registrations for `Thread` and `Mutex` only run when `XTAL_NO_THREAD` is not defined, and the default header defines it. Linking pthread and setting pthread TLS flags is not sufficient to expose `Thread`: Probe 28 and two failed author tests show the result. A separate thread-enabled build was not validated in this edition. [src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) · [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### What runs when an exception is thrown?
Use `throw` to report an exception, `catch` to handle it, and `finally` for cleanup as control leaves a block. In Probe 10 an inner `try` throws a string. Its `finally` adds `F` before the outer `catch` adds `C`, so the output is `FC`. The manual includes normal exit, `break`, `continue`, `return` and `throw` as cleanup paths; `test_except` tests combinations. `Exception` provides a message and backtrace. A `CompileError` occurs while compiling code, even if an already-running script calls `compile` and catches that error. A `RuntimeError` occurs during execution. A catch expression can produce an alternative value, unlike a catch statement. [doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) · [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) · [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**Debugging:** if a name is missing, check the host services and build flags before investigating call frames. If the message catalog was not loaded, `XRE1021` may look cryptic; it does not mean a timeout. Unhandled errors can appear on standard error even with exit code 0, so keep standard output, standard error and the exit code together.


[Contents](README.md)
