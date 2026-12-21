# Classes, objects, properties and two-key dispatch

**English** · [日本語](ja/06-object.md) · [繁體中文](zh-TW/06-object.md)

`class Meter{ + _n; twice{ return _n*2; } }` defines an instantiable class. `m:Meter(); m.n=6; println(m.twice);` prints 12 (07). `_n` is an instance slot declared inside that class; an ordinary unmarked method and an unmarked underscored slot have different access implications. `+ _n` exposes getter/setter; assignment sends set_n, not unrestricted raw storage access. Write separate methods for read-only or asymmetric permissions. The manual disallows direct access by a subclass or a method added after the defining class body. [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)

|Form|Meaning|
|---|---|
|`+`/public, `#`/protected, `-`/private|Three equivalent marker pairs in the parser. Defining scope and runtime lookup both matter.|
|`class B(A){v{return 2;}}`|B inherits A and overrides v. Probe 26 obtains 2, confirms B() is A, and distinguishes B::v from A::v by identity.|
|`initialize`|Construction-time initialization. The author’s explicit subclass example calls `A::initialize(x)`; do not import another language’s multiple-inheritance MRO.|
|`Class::name: value`|Defines/adds a member. It does not grant unconditional overwrite: ordinary Class, Global and overwrite have distinct paths.|
|`singleton{…}`|In the upstream test its class is itself and op_call can be supplied. More than a namespace.|
[src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### Message sends, member fetches, dynamic names and secondary keys
`obj.m` sends a message; `C::m` retrieves a member. `obj.(expr)` and `C::(expr)` compute the name at runtime. In probe 37, one primary name read has methods `read#"a"` and `read#"b"`: sending `o.read#k` with k=b returns 13, while a returns 8. Mapping members only by name loses one implementation. The upstream harness also discovers `name#Test` versus `name#Before` by secondary key. [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` looks plausible, but the default CLI does not expose a directly resolvable Method name (17: XRE1021). This neither rules out the C++ class nor prevents fetching the method. Compare actual members and dispatch results rather than inventing global type names.

### Overwrite and persistence are not arbitrary class mutation
The Class::overwrite/reloaded tests keep an existing instance’s test field, add fields and invoke a callback. This is a specific migration path, not replacing C++ object memory. Direct members, inherited_classes and ancestors are distinct views; a direct list does not enumerate every inherited, lazy or secondary-key-qualified API. [test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) · [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) · [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
