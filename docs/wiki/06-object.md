# Classes, objects, properties and two-key dispatch

**English** · [日本語](ja/06-object.md) · [繁體中文](zh-TW/06-object.md)

A class is a recipe for creating objects. In `class Meter{ + _n; twice{ return _n*2; } }`, `Meter()` creates one instance. Probe 07 calls `m.n=6`, then `println(m.twice)` prints `12`. The backing field is `_n`, but `+ _n` exposes a getter and setter: assignment calls `set_n` instead of granting direct access to storage. An unmarked method and an unmarked field starting with `_` do not have the same access rules. For read-only or asymmetric access, write separate accessor methods. The manual says subclasses and methods added after the class body cannot directly access the original field. [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [test/test_assign.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_assign.xtal)



Try Probe 07 one step at a time: create the object, assign its property, then read its method result and property.

```xtal
class Meter{ + _n; twice{ return _n*2; } }
m: Meter();
m.n = 6;
println(m.twice); println(m.n);
```

The two lines are 12 and 6. Reading the property confirms that the setter stored the number used by the method.

|Form|Meaning|
|---|---|
|`+`/public, `#`/protected, `-`/private|Three equivalent marker pairs in the parser. Defining scope and runtime lookup both matter.|
|`class B(A){v{return 2;}}`|`B` inherits from `A` and supplies its own `v`. Probe 26 sees `2`, confirms `B() is A`, and shows that `B::v` and `A::v` are not the same member.|
|`initialize`|Construction-time initialization. The author’s explicit subclass example calls `A::initialize(x)`; do not import another language’s multiple-inheritance MRO.|
|`Class::name: value`|Defines/adds a member. It does not grant unconditional overwrite: ordinary Class, Global and overwrite have distinct paths.|
|`singleton{…}`|In the upstream test its class is itself and op_call can be supplied. More than a namespace.|
Source: [src/xtal/xtal_parser.cpp:1794–1845](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1794-L1845) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp)

### Message sends, member fetches, dynamic names and secondary keys
`obj.m` sends a message, which can run a method. `C::m` instead fetches the member. In `obj.(expr)` and `C::(expr)`, Xtal evaluates `expr` to find the name. A *secondary key* provides another way to choose a member with the same primary name. Probe 37 defines `read#"a"` and `read#"b"`: `o.read#k` returns `13` when `k` is `"b"` and `8` when it is `"a"`. A port that stores members under their name alone would lose one of those two methods. The upstream test runner uses the same idea to distinguish `name#Test` from `name#Before`. [doc/doc.cpp:1707–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1707-L1808) · [test/exec.xtal:39–70](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L39-L70)

`B::v is Method` looks like a reasonable type check until you run it. The default CLI has no directly resolvable script name `Method`, and Probe 17 reports `XRE1021`. You can still fetch `B::v`, and there may still be a corresponding C++ class. Compare the fetched members or the results of calling them rather than inventing a type name that the build does not register.

### Overwrite and persistence are not arbitrary class mutation
The author's `Class::overwrite` and `reloaded` tests show a particular kind of update: an existing instance keeps its test field, gets some new fields, and receives a callback. This is not permission to replace native object memory. When you inspect a class, `members`, `inherited_classes` and `ancestors` show different parts. A list of direct members cannot enumerate everything inherited, registered later or qualified by a secondary key. [test/test_reload.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_reload.xtal) · [src/xtal/xtal_bind.cpp:522–553](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L522-L553) · [src/xtal/xtal_bind.cpp:1479–1521](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1479-L1521)


[Precise rules, counterexamples and evidence](22-precision.md)

[Contents](README.md)
