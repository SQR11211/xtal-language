# C++ track I: values, ownership and calls across the boundary

**English** · [日本語](ja/29-native-value-boundary.md) · [繁體中文](zh-TW/29-native-value-boundary.md)

This track is optional. The [Xtal course](23-start-course.md) needs no C++. Here you will read a small C++ application, so you should be able to recognize a pointer, an object lifetime, basic function calls and how the compiler links a library. The [first embedding example](11-native.md) uses one type. This lab takes the next step: treat *hosting* as a boundary with distinct checks on each side.

## Run the complete example

Use an unmodified r483 checkout and build its static library with `make -C gcc -j4 xtal` as in [chapter 14](14-verification.md). Install the same Linux prerequisites before building. Set `W` to the absolute directory containing these Wiki files; the checkout of the original source and the checkout containing this documentation can be separate. The checker compiles and links [the native host](native/course_contracts.cpp) and runs it with [one trusted script](native/course_return.xtal). It saves its own bytecode in a temporary directory, reads only that new file, and checks [the exact output](native/course_native_expected.txt). It does not execute an old download or accept a user-supplied bytecode blob.

```sh
python3 "$W/verify_native_curriculum.py" "$PWD"
```

The second command argument is the source checkout directory. Run from there if you use `$PWD`. The verifier prints the host’s observed output and confirms the exit code and empty standard error. If it reports an unexpected phase, the fixture stops before treating a failed compile, call or cast as a good result. The Linux x86-64 GCC build is Run; Windows, other encodings and a thread-enabled host are not validated by this fixture.

## Start and stop the runtime without dangling references

`Setting` already defaults to empty thread, input/output and filesystem services, a C standard allocator and UTF-8 character handling. The native fixture chooses working C stdio and POSIX filesystem services and explicitly supplies UTF-8. Those service objects must remain alive through `uninitialize()`. Notice the call to `exercise(...)` in `main`: its local `AnyPtr`, `CodePtr` and stream handles leave scope before the runtime shuts down. Giving a script a C++ pointer or a stream interface does not transfer ownership by magic. If the host needs no filesystem, it need not supply a working one merely to evaluate an in-memory expression.

`bind_error_message()` installs a message catalog; it does not enable errors or make an invalid script valid. The fixture uses the UTF-8 Japanese message header, so a diagnostic may contain localized text. Keep the stable failure code or class and the stage of the operation, not just the rendered sentence. After `compile(...)` or `call(...)`, `XTAL_CATCH_EXCEPT(error)` checks the VM's pending error. This is not a native C++ exception handler. The fixture treats unexpected errors as nonzero host exits, even though the ordinary r483 CLI may exit 0 after printing an error.

Source: [doc/usedoc.cpp:27–126](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L126) · [src/xtal/xtal_environment.cpp:509–529](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L509-L529) · [gcc/xtal.cpp:68–104](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L104)

## AnyPtr, converting a value, and checking its actual type

`AnyPtr` is Xtal's generic smart handle (an alias of `SmartPtr<Any>`), not just a C++ pointer to arbitrary memory. The fixture initializes it from an integer, a floating-point value, and a string literal through `Xs(...)`. `to_i()`, `to_f()` and `to_s()` ask Xtal to **convert** a value. Some conversions can call language methods and set an exception; check the result and the exception independently. Converting a value to a string is not a test of whether it started as a String.

If you need a specific existing type, use `ptr_cast<T>`. It checks compatibility and returns an empty typed handle when the check fails. In this example a String cast keeps `north` available, while the same cast of the integer returns an empty handle. The declaration returns a const reference; copying it into a local `StringPtr` is appropriate when you will keep it. Hold that StringPtr while using `c_str()`. The raw `const char_t*` views the string’s storage; saving it does not keep the string alive. Use `unchecked_ptr_cast<T>` only if you have already established the true type and lifetime; it deliberately performs no check.

```cpp
    AnyPtr integer = 9;
    AnyPtr floating = 2.5f;
    AnyPtr original_text = Xs("north");
    StringPtr rendered = original_text->to_s();
    StringPtr checked_text = ptr_cast<String>(original_text);
    StringPtr wrong_type = ptr_cast<String>(integer);
    std::printf("types:%d,%.1f,%s,%s,%s\n", (int)integer->to_i(), (double)floating->to_f(),
            rendered->c_str(), checked_text ? "string" : "absent", wrong_type ? "string" : "absent");
```

Source: [doc/usedoc.cpp:144–201](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L201) · [src/xtal/xtal_cast.h:151–174](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_cast.h#L151-L174)

## Managed construction, indexing, and iteration

`xnew<T>(...)` constructs an Xtal-managed object and returns `SmartPtr<T>`. The fixture builds an Array of size two with `xnew<Array>(2)`, sets its two positions, and then uses `push_back` to add a third. The host does not call `delete` for that handle. It does need to release its smart handles before teardown. Owning raw storage with a custom deleter is a different policy; study the author’s example and the behavior of the type before adopting one.

C++ `Array::at` and `set_at` require the caller to ensure `0 <= index < size`. They call the underlying accessors, which contain assertions, not a release-mode error contract. Do not give those methods an invalid index. The script-facing `op_at` and `op_set_at` normalize valid negative indices and report an invalid index. The only invalid-index check in this fixture explicitly uses `op_at(99)`, which yields a `RuntimeError`. `Map::at` instead delegates to keyed lookup and returns the missing-key default; the example changes that to 7 and the map size stays 1.

`Xfor(value, a)` iterates one value per step. Its C++ `first_step` lets the example print a comma before later values only. `break` stops after the value 20, so 30 is not printed. `Xfor2(key, value, m)` reads the key and value together. Do not infer all ordering guarantees from one Map entry. These are C++ macros, not Xtal language syntax, so use C++ calls such as `value->to_i()` inside them.

```cpp
    ArrayPtr a = xnew<Array>(2);
    a->set_at(0, 10);
    a->set_at(1, 20);
    a->push_back(30);
    std::printf("array-at:%d\n", (int)a->at(1)->to_i());
    std::printf("array-each:");
    Xfor(value, a) {
        if (!first_step) std::printf(",");
        std::printf("%d", (int)value->to_i());
        if (value->to_i() == 20) break;
    }
```

Source: [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [doc/usedoc.cpp:252–297](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L252-L297) · [src/xtal/xtal_macro.h:20–41](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_macro.h#L20-L41) · [src/xtal/xtal_array.h:104–119](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L104-L119) · [src/xtal/xtal_array.h:353–375](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.h#L353-L375) · [src/xtal/xtal_array.cpp:285–295](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L285-L295) · [src/xtal/xtal_map.cpp:26–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L26-L46)

## Call a value, send to a receiver, or just get a member

`compile(text)` builds a `CodePtr` without running it. The local helper checks the code handle before calling it. We evaluate a string that returns a function. `call(5)` passes a positional argument and gives 52, while `call(5, Xnamed(b, 9))` supplies also the optional named argument and gives 59. `send(Xid(length))` looks up `length` on the target Array and returns 3. `Xid` interns the name for lookup. `send2(Xid(distance), Xs("west"))` supplies the secondary key and returns 18. The adjacent `member` call in this fixture only looks up a missing member and returns `undefined`. Do not turn this simple miss into a universal no-exception promise about autoloading or other host hooks.

```cpp
    AnyPtr script_function = eval_source("return fun(a,b:2){ return a*10+b; };");
    if (report_unexpected("compile functions")) return 13;
    AnyPtr positional = script_function->call(5);
    AnyPtr named = script_function->call(5, Xnamed(b, 9));
    AnyPtr receiver_list = a;
    AnyPtr length = receiver_list->send(Xid(length));
    std::printf("call:%d,%d,send-length:%d\n", (int)positional->to_i(), (int)named->to_i(),
            (int)length->to_i());
    AnyPtr choices = eval_source("class Route{ distance#\"east\"{ return 12; } distance#\"west\"{ return 18; }} return Route();");
    if (report_unexpected("compile routes")) return 14;
    AnyPtr result = choices->send2(Xid(distance), Xs("west"));
    AnyPtr missing = choices->member(Xid(no_such_member));
    std::printf("send2:%d,member-absent:%s\n", (int)result->to_i(), is_undefined(missing) ? "undefined" : "other");
    if (report_unexpected("member lookup")) return 15;
```

Source: [doc/usedoc.cpp:128–142](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L128-L142) · [doc/usedoc.cpp:227–251](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L251) · [src/xtal/xtal_any.cpp:29–60](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_any.cpp#L29-L60)

[Continue with native registration and a trusted bytecode round trip](30-native-bindings-and-code.md).

[Wiki contents](README.md)
