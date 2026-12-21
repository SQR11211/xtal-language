# Functions, methods, lambdas and argument contracts

**English** · [日本語](ja/04-call.md) · [繁體中文](zh-TW/04-call.md)

### Five superficially similar forms
|Syntax|What actually happens|
|---|---|
|`x: f;`|Retrieve f without calling it. A free zero-argument function needs `f()`.|
|`o.m`|Send a zero-argument message to o. Reading a property can therefore have side effects.|
|`o::m`|Fetch the member itself instead of sending a message. If callable, invoke it with parentheses.|
|`f: fun(x) x+1;`|Expression body returns the expression; use explicit return for a desired result from a brace body.|
|`o.?m()`|Missing method gives undefined (25). This is not blanket suppression of all runtime errors.|
[doc/doc.cpp:546–596](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L546-L596) [doc/doc.cpp:1692–1771](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1692-L1771)

### Who supplies this?
`fun` captures the defining this. Returning `fun{ return this.n; }` from an object method still yields the original object’s n when invoked as a bare callable (34: 11). A `method` gets its receiver at invocation: `obj.m()` supplies obj. A class-body `m(x){…}` abbreviates a method; `m: fun…` does not have the same binding. Fiber captures this like fun but can suspend. `callee` is the callable itself, not its caller. [doc/doc.cpp:667–744](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L667-L744)

### Positional, named, default and forwarded arguments
For `fun(x,y:4,z:3) x*100+y*10+z`, `f(1,z:8,y:2)` returns 128, `f(1)` returns 143 (05). Names bind formal parameters regardless of argument order. `fun(a,...rest)` collects remaining ordered and named arguments in Arguments. `rest[0]` and `rest["named"]` select different parts. `f(rest)` passes the container itself; `f(...rest)` expands it (36: 9, 4). Multiple arguments and a single Values argument are not generally interchangeable. [test/test_fun.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fun.xtal) · [src/xtal/xtal_bind.cpp:462–496](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L462-L496)

A lambda `|a,b| expr` receives values by rules akin to multiple assignment, not ordinary fun’s default/named matching. Probe 32: adding the two in `l((5,6))` yields 11; for `v:|a| a`, `v(3,9) is Values` is true. The manual rules out declaring defaults/keywords on lambdas. One old arithmetic comment disagrees with 5+6; prefer measured results to a copied comment. [doc/doc.cpp:645–666](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L645-L666)

### Component boundaries
Functions can be stored, returned or used as iterator transforms. In a select/map pipeline `|v| v*3` may execute later. A host callback’s name cannot tell you when it is called, the required result count or whether it can re-enter. Record who supplies this, who requests result slots and who owns its lifetime.


[Contents](README.md)
