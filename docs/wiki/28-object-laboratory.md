# Object laboratory: fields, inheritance, dynamic names and mutation

**English** · [日本語](ja/28-object-laboratory.md) · [繁體中文](zh-TW/28-object-laboratory.md)

[Lesson 5](25-course-functions-and-objects.md) introduced one class that stores minutes. These experiments ask what happens when a name is not public, when two classes supply the same method, and when a call changes an existing object versus replacing the value of a variable. Use [chapter 06](06-object.md) for the forms, and this chapter for full runnable comparisons.

## Use a field default, or a constructor when setup needs arguments

In a class body, `_n: 2;` initializes the per-object field to 2. A method named `initialize` runs at construction, so it can turn an argument supplied to the class into a field value. Do not write the raw underscored name from outside. The first example defines a getter `n` and a setter `set_n(v)` by hand; `g.n += 5` goes through them. We count reads before asking for the property again: the getter ran once in this measured case, and the new value is 7. This does not establish the evaluation order of every custom index or receiver expression.

[Source script](course/lab-field-setter.xtal)

```xtal
class Gauge{
    _n: 2;
    + _reads:0;
    n{ ++_reads; return _n; }
    set_n(v){ _n=v; }
}
g:Gauge();
g.n += 5;
println(g.reads);
println(g.n);
```

Expected output:

```text
1
7
```

Child initialization is not a cue to guess its parent's defaults. In the next example, `B.initialize` explicitly calls `A::initialize(v)` for the current instance. Its override of `val` explicitly calls the inherited implementation with `A::val()` before adding three. Starting with 5 yields 9. Here we use the class-qualified names on purpose. A regular `this.val()` would send to the object's actual class; [Probe A01](advanced/A01-lexical-virtual.xtal) contrasts that with lexical calls.

[Source script](course/lab-direct-parent.xtal)

```xtal
class A{
    + _v;
    initialize(v){ _v=v; }
    val{ return _v+1; }
}
class B(A){
    initialize(v){ A::initialize(v); }
    val{ return A::val()+3; }
}
println(B(5).val);
```

Expected output:

```text
9
```

Source: [doc/doc.cpp:865–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L865-L982) · [doc/doc.cpp:999–1058](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L999-L1058)

## Visibility and a directly tested two-base collision

`public` (`+`) lets outside code access a member. The test below calls a `protected` member from a child method and a `private` member from its own class. Attempting those same calls from outside yields `XRE1017` in the two separate negative tests. Raw underscore slots are a different restriction: the class body defines where they are visible. A subclass and a method added afterward cannot use the defining class's original field name by writing `_v`. If you need different read and write permissions, expose separate accessors.

[Source script](course/lab-protected-private.xtal)

```xtal
class A{
    protected hidden{ return 3; }
    private secret{ return 4; }
    read_secret{ return this.secret; }
}
class B(A){ read_hidden{ return this.hidden; } }
println(B().read_hidden);
println(A().read_secret);
```

Expected output:

```text
3
4
```

`C(A,B)` and `D(B,A)` use the same two direct bases in reverse order. An instance of `C` passes both type tests and can call a distinct method from each parent. In this simple same-name collision, `C().both` prints `B` and `D().both` prints `A`. We did not test a diamond inheritance graph here, so do not turn this observation into a general method-resolution formula borrowed from Python or C++. An explicit class-qualified call avoids ambiguity when that is what you want.

[Source script](course/lab-two-bases.xtal)

```xtal
class A{ left{ return 11; } both{ return "A"; }}
class B{ right{ return 22; } both{ return "B"; }}
class C(A,B){}
class D(B,A){}
c:C();
println(c is A);
println(c is B);
println(c.left);
println(c.right);
println(c.both);
println(D().both);
```

Expected output:

```text
true
true
11
22
B
A
```

- **Failure checks:** [protected from outside](course/lab-protected-denied.xtal) and [private from outside](course/lab-private-denied.xtal) report `XRE1017`; [raw field from outside](course/lab-raw-field-denied.xtal) reports `XCE1002`; [field in a late-added method](course/lab-late-raw-field-denied.xtal) and [base field in subclass](course/lab-inherited-slot-denied.xtal) report `XCE1023`.

Source: [doc/doc.cpp:892–934](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L892-L934) · [src/xtal/xtal_class.cpp:254–277](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L254-L277) · [src/xtal/xtal_class.cpp:574–608](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_class.cpp#L574-L608)

## Add and retrieve members by a computed name

The computed key is in parentheses. After defining an empty `A`, `A::(k):method{…}` adds a method under the value of `k`. `A().(k)` sends using that name and `A::(k)()` fetches and then calls the retrieved method. The two optional forms in the example return `undefined` for a missing name. An existing method that throws is a different situation: it is not caught merely by using an optional send; see [Probe A03](advanced/A03-optional-errors.xtal).

[Source script](course/lab-computed-name.xtal)

```xtal
class A{}
k:"value";
A::(k):method{ return 12; };
println(A().(k));
println(A::(k)());
println(A().?("missing")===undefined);
println(A::?("missing")===undefined);
```

Expected output:

```text
12
12
true
true
```

Adding an already defined member to an ordinary class with `A::v:…` fails with `XRE1011` in [the duplicate example](course/lab-duplicate-member.xtal). The separate `global` object has an overwrite path, so [writing the same global name twice](course/lab-global-replace.xtal) reads back 34. The normal class case is not the same as `Class::overwrite` or a reload. A singleton is an object whose class is that object itself in the example below. You can call its method by sending or by explicit member fetch followed by a call; it is more than a name prefix.

[Source script](course/lab-singleton.xtal)

```xtal
s:singleton{ f{ return 13; } };
println(s.class===s);
println(s.f);
println(s::f());
```

Expected output:

```text
true
13
13
```

Source: [doc/doc.cpp:1692–1808](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1808) · [test/test_class.xtal:3–117](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_class.xtal#L3-L117) · [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

## A remembered this versus a receiver supplied by the call

Both fetched callables in the next example read `this.n`. The `fun` was defined while the receiver was `a` and remembers that context. The `method` called from `b.transfer` with a bare `m()` receives `b` in this case. The program prints 4 and 9. Receiving the callable from the same object does not guarantee the same behavior when it is called elsewhere.

[Source script](course/lab-fetched-this.xtal)

```xtal
class Meter{
    + _n;
    get_fun{ return fun{ return this.n; }; }
    get_method{ return method{ return this.n; }; }
    transfer(m){ return m(); }
}
a:Meter(); a.n=4;
b:Meter(); b.n=9;
println(b.transfer(a.get_fun));
println(b.transfer(a.get_method));
```

Expected output:

```text
4
9
```

A closely related pitfall is the end of a brace-bodied definition. On this exact build the [ungrouped class case](course/lab-tail-call.xtal) prints only `before`, with no error and exit code 0; the [grouped case](course/lab-grouped-call.xtal) prints `before`, `ran`, `after`. Use parentheses when putting a member call immediately after a class expression. Do not generalize this result to every ungrouped function or every parser version.

Source: [doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744) · [doc/doc.cpp:844–863](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L844-L863)

## Mutation or replacement: observe a saved alias

An alias is another name that refers to the same object. Save one before a compound assignment and read both afterward. In the first example `op_add_assign#Int` returns a new object. `n+=3` assigns that new result to `n`; `saved` still points to the old object (7 and 4). In the second example that method updates the old field and returns `this`, so both see 7. With built-ins, the linked comparison shows that an Array grows through `~=` while a saved String does not change. These are tested contracts, not a general rule that every operator with `=` mutates its receiver.

[Source script](course/lab-custom-rebind.xtal)

```xtal
class Num{ + _v; initialize(v){ _v=v; }}
Num::op_add_assign#Int:method(i){ return Num(this.v+i); };
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

Expected output:

```text
7
4
```

[Source script](course/lab-custom-mutate.xtal)

```xtal
class Num{
    + _v;
    initialize(v){ _v=v; }
    op_add_assign#Int(i){ _v+=i; return this; }
}
n:Num(4);
saved:n;
n+=3;
println(n.v);
println(saved.v);
```

Expected output:

```text
7
7
```

For indexed writes the rule is different: the custom `op_set_at#Int` below stores the value and returns 99, but `c[0]=8` does not replace `c` with that return. `c===prior` stays true and the indexed getter reads 8. The old overload table can make this look like a reassignment; our probe distinguishes them. For conversion, `iter[]` collects the items into an Array and `iter[:]` collects pairs into a Map. The [conversion probe](course/lab-array-map-conversion.xtal) prints `[1, 2, 3]` and `7` from those two forms.

[Source script](course/lab-index-setter.xtal)

```xtal
class C{
    + _v;
    op_set_at#Int(i,v){ _v=v; return 99; }
    op_at#Int(i){ return _v; }
}
c:C();
prior:c;
c[0]=8;
println(c===prior);
println(c[0]);
```

Expected output:

```text
true
8
```

Source: [doc/doc.cpp:1218–1275](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1218-L1275) · [src/xtal/xtal_codebuilder2.cpp:82–134](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_codebuilder2.cpp#L82-L134) · [src/xtal/xtal_array.cpp:348–368](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L348-L368)

[Wiki contents](README.md)
