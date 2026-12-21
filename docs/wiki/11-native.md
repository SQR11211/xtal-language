# Embedding in C++: from initialization to a callable native class

**English** · [日本語](ja/11-native.md) · [繁體中文](zh-TW/11-native.md)

### A minimal host that actually ran
See the provided C++ and Xtal sources. C++ owns WikiMeter.n and add; the script constructs with 40, adds 2, writes 9 to the property, then reads it. Expect exactly 42 and 9 on separate stdout lines, no stderr and exit zero. This checks C++→VM startup and construction, plus Xtal→C++ methods and property access. It does not validate object lifetimes in other hosts. [wiki_meter.cpp](native/wiki_meter.cpp) · [interop.xtal](native/interop.xtal)

From the checkout root, first build the static library (chapter 14). Set W to the **absolute path of the shared Wiki directory** before running these commands.
```sh
g++ -O2 -fno-rtti -fno-exceptions -DNDEBUG -DXTAL_USE_PTHREAD_TLS \
  -I src/xtal "$W/native/wiki_meter.cpp" lib/libxtal.a -lpthread -o /tmp/wiki-meter
/tmp/wiki-meter "$W/native/interop.xtal"
```

### Host responsibilities
1. **Configure services.** This example constructs C stdio, POSIX filesystem and UTF8ChCodeLib objects, stores their pointers in Setting and initializes. They must survive until uninitialize. The Windows sample uses different service implementations; a port is not just renaming these classes. [doc/usedoc.cpp:27–90](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L27-L90) · [gcc/xtal.cpp:68–99](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L68-L99)
2. **Expose the type.** In XTAL_PREBIND(WikiMeter), Xregister(Lib) selects the namespace and Xdef_ctor1(int) the constructor. In XTAL_BIND(WikiMeter), Xdef_var(n) and Xdef_method(add) expose a property and a method. The example explicitly requests cpp_class<WikiMeter>(). A C++ declaration alone does not make lib::WikiMeter visible. [doc/usedoc.cpp:350–401](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L350-L401) · [gcc/test.cpp:15–65](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L15-L65)
3. **Call, fetch and convert.** AnyPtr holds a language value; call invokes it, send targets a receiver, send2 adds a secondary key and member fetches a member. Xid interns a name. to_i/to_s convert; they do not identify a type. Check ptr_cast<T> rather than trusting a printed resemblance. [doc/usedoc.cpp:144–202](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L144-L202) · [doc/usedoc.cpp:227–298](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L227-L298)
4. **Handle errors and teardown.** XTAL_CATCH_EXCEPT(e) checks a VM exception, not a direct C++ try/catch translation. Our host explicitly turns it into a failing process status, unlike the ordinary upstream CLI. End scopes that own AnyPtr/CodePtr before uninitialize; host references must not outlive the environment.
5. **Results and ownership.** For multiple return values, account for caller arity and the extraction point; do not silently convert a Values tail to a vector. SmartPtr, xnew and custom management strategies exist. Not every raw pointer may be deleted by Xtal: state who owns each side. [doc/usedoc.cpp:203–225](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L203-L225) · [gcc/test.cpp:30–52](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/test.cpp#L30-L52)

### Deliberate exclusions
No GUI, networking, audio or game loop was opened, and no engine changes or build switches hide failing tests. This is minimal evidence of extending original Xtal. For a new binding test name resolution, value/type and the failure path; finding a C++ symbol only establishes native availability.


[Contents](README.md)
