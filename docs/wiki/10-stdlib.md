# Standard-library guide: strings, math, XPEG, debugging and utilities

**English** · [日本語](ja/10-stdlib.md) · [繁體中文](zh-TW/10-stdlib.md)

Xtal’s standard library is the set of tools the runtime already offers for everyday work. Start from what you want to do: find a string, read a file, or take items from an iterator. Before choosing a method, check whether it consumes data, returns another iterator, or relies on a host service. The binding index lists individual source entries. No game API is described here.

|Task|Entry points|Boundary or counterexample|
|---|---|---|
|Join or convert text|On a String `s`, use `s.cat(other)`; also see `to_i`, `to_f`, `to_s`, and `~`|Use the string operations rather than treating `+` as universal concatenation. A string's `data_size` is not necessarily its Unicode code-point count.|
|Search, split, replace|String::match/scan/parse/split/sub/gsub, xpeg::Element|A successful match is truthy, not necessarily literally true; matching need not consume the entire string.|
|Math|math::abs/min/max, sqrt/pow, sin/cos, PI/E|Bindings call underlying implementations. Names alone do not establish tolerances, random sequences or cross-platform results.|
|Combine or limit streams of values|`chain`, `zip`, `Iterator::take`, `find`, `inject`, `range`, `forever`|If a stream never ends, limit it before collecting it. `join` consumes the values it reads.|
|List/open files|filesystem::entries/is_directory/open; builtin open|Depends on filesystem_lib. Linux behavior does not promise support in every embedded host.|
|Inspect errors/traces|Exception::message/backtrace; debug::set_*_hook|A build may lack an active hook or GUI. Logging is not implicit for every call.|
|Collection and lifetime|gc/full_gc/enable_gc/disable_gc|Not a repair for invalid C++ ownership. GC stress needs a separate experiment.|
Source: [src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) · [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) · [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) · [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG: constructing a pattern versus matching input
XPEG lets you build a pattern from pieces. Read `p: xpeg::bos >> "abc" >> xpeg::eos;` as start of string, the text `abc`, and end of string. In Probe 23, `abc` matches but `abcd` does not. These pieces are objects you compose, rather than a regular-expression string sent to another engine. Use `|` for alternatives and `>>` for sequence; `decl()` introduces a recursive rule and `cap` records a capture. `parse`, `scan`, and `match` have different roles. The author tests balanced parentheses, simplified XML, arithmetic and capture scanning. Simplified XML is not proof of full XML conformance. [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) · [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### Some of the standard library is itself Xtal
Some library methods are written in Xtal itself. In `xtal_bind.cpp`, early `Xdef_*` registrations expose native implementations. Later `XTAL_BIND2` / `Xemb` blocks include scripts and embedded data for such features as `Int::times`, `Iterator::map/collect/select`, XPEG helpers on `String`, and `builtin::range`. If a search for a C++ method turns up nothing, these blocks are worth reading. Aliases, delegated calls, inheritance and delayed binding mean that counting `Xdef_method` or listing direct members does not count every available method. The appendices label what is declared in source and what was actually enumerated separately. [src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) · [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) · [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[Contents](README.md)
