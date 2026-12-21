# Fibers, exceptions and resumable control flow

**English** · [日本語](ja/08-fiber-exception.md) · [繁體中文](zh-TW/08-fiber-exception.md)

### Yield has two directions
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5: enter the fiber and yield the first value
println(f(7));       // 14: previous yield receives 7, then the next one suspends
println(f.is_alive); // true: suspended at last yield, not returned
f();                 // run through the end
println(f.is_alive); // false
```
Probe 09: `yield 5` does not wait five seconds or frames. Without another resume the fiber will not progress. The first invocation’s formal arguments and values sent back into a suspended yield are different channels; upstream also tests sending (20,40). Its scheduler example illustrates a host policy, not a language timebase. The old illustrative is_finished is not r483’s observed is_alive interface. [test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) · [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|State or event|Observation|
|---|---|
|Created, not entered|The upstream test sees is_alive true; body output has not happened.|
|Suspended at yield|Position, locals and the value exchange with the caller are preserved until resume.|
|After last yield, before resume|Still alive; emitting the last expected item is not permission to destroy it.|
|Normal return or early termination|It is not an ongoing data source. halt, reset and block_break are separate operations/events.|
|Failure|An error before versus after the first yield can surface in different invocations; upstream separates except0 and except.|

### Fiber is not Thread
Fiber relates to both Fun and Iterator and can be consumed with each or a block without an OS thread. Registration of Thread/Mutex is under `#ifndef XTAL_NO_THREAD`, and the default header defines it. pthread TLS flags/linkage alone do not expose Thread in this CLI: probe 28 and two failed upstream thread cases illustrate the boundary. A separately enabled threaded build was not tested here. [src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) · [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### throw、catch、finally
In 10 an inner try throws a string. Its finally appends F, then the outer catch appends C: output FC. The manual includes normal exit, break, continue, return and throw among finally cleanup paths; test_except covers combinations. Exception exposes message/backtrace. Distinguish CompileError from RuntimeError after execution starts. A catch expression can yield an alternative value; it is not the same as a catch statement. [doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) · [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) · [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**Debugging:** on a missing name, check host services/build options before frames. An unloaded message catalog does not make XRE1021 a timeout. Unhandled errors may be printed to stderr with exit 0; record all three channels, not solely exit status.


[Contents](README.md)
