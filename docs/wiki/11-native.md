# Embedding in C++: from initialization to a callable native class

**English** · [日本語](ja/11-native.md) · [繁體中文](zh-TW/11-native.md)

### A minimal host that actually ran
Hosting Xtal means writing an application that starts the runtime and gives scripts access to selected C++ features. This example exposes a type called `WikiMeter` with a stored number `n` and a method `add`. The Xtal script constructs it with `40`, adds `2`, writes `9` to `n` and reads it back. It prints `42` and `9` on separate lines, with no standard error and exit code 0. We have thereby checked startup and construction on the C++ side and property access and calls from Xtal. We have not checked ownership and lifetime rules for other hosts. [wiki_meter.cpp](native/wiki_meter.cpp) · [interop.xtal](native/interop.xtal)

Build the static library with the commands in [chapter 14](14-verification.md), then stay in the checkout root. `W` points at the shared Wiki folder, not its language subfolder. If you used that chapter’s combined checkout, `W="$PWD/docs/wiki"` already points to the right place. The command below links the example against the library you just built.
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```



Here is the script the sample host runs. Read it in order: construct, add, set, and read.

```xtal
m:lib::WikiMeter(40);
println(m.add(2));
m.n=9;
println(m.n);
```

Run it with the sample host, not an ordinary CLI without the WikiMeter binding.

### Host responsibilities
1. **Provide the services this example uses.** For I/O, file access and character encoding, the example creates C stdio, POSIX filesystem and `UTF8ChCodeLib` objects, puts their pointers in `Setting` and initializes the runtime. Those objects must remain available until `uninitialize`. The Windows example supplies different services, rather than just renaming these classes. [doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) · [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **Register the C++ type so scripts can see it.** In `XTAL_PREBIND(WikiMeter)`, `Xregister(Lib)` selects the namespace and `Xdef_ctor1(int)` exposes the constructor with one integer argument. In `XTAL_BIND(WikiMeter)`, `Xdef_var(n)` exposes a property and `Xdef_method(add)` exposes a method. The example explicitly calls `cpp_class<WikiMeter>()`. Merely defining the C++ class does not give scripts the name `lib::WikiMeter`. [doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) · [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **Choose whether to call or retrieve a value.** `AnyPtr` holds an Xtal value. `call` invokes a callable, `send` targets a receiver, `send2` includes a secondary key, and `member` retrieves the member. `Xid` interns a name, giving the runtime a reusable identifier. `to_i` and `to_s` convert values; they do not identify the starting type. Check `ptr_cast<T>` rather than guessing from how the value prints. [doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) · [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **Report failures and shut down in order.** `XTAL_CATCH_EXCEPT(e)` checks for a VM exception. It is not a direct translation of C++ `try` / `catch`. This example reports a failing exit code when it finds one, unlike the ordinary CLI in the same situation. Leave scopes holding `AnyPtr` and `CodePtr` before `uninitialize`, so those host references do not outlive the environment they belong to.
5. **Decide who owns results and how many to take.** For multiple returns, count the requested result slots and check how the caller extracts them. A trailing `Values` is not automatically a C++ vector. `SmartPtr`, `xnew` and custom ownership strategies are available. A raw pointer is not necessarily safe for Xtal to delete; document who releases each object. [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### Deliberate exclusions
This test does not open a GUI, network connection, audio device, or game loop. It does not change the engine or hide author-test failures with a build switch. It shows how to extend original Xtal with one native type. When you add a new binding, check that the script can find the name, receives the expected value and type, and fails as expected on bad input. A C++ symbol only tells you that the native code has that name.


[Contents](README.md)
