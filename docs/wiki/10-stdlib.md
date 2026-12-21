# Standard-library guide: strings, math, XPEG, debugging and utilities

**English** · [日本語](ja/10-stdlib.md) · [繁體中文](zh-TW/10-stdlib.md)

Use the registration index for individual source entries. Here the questions are what object to choose, whether an operation consumes or returns an iterator, and which capabilities are host-provided. None of these entries documents a game API.

|Task|Entry points|Boundary or counterexample|
|---|---|---|
|Join or convert text|String cat, to_i/to_f, to_s; `~`|Ordinary + is not arbitrary string concatenation. data_size need not be Unicode code-point count.|
|Search, split, replace|String::match/scan/parse/split/sub/gsub, xpeg::Element|A successful match is truthy, not necessarily literally true; matching need not consume the entire string.|
|Math|math::abs/min/max, sqrt/pow, sin/cos, PI/E|Bindings call underlying implementations. Names alone do not establish tolerances, random sequences or cross-platform results.|
|Combine/select streams|chain, zip, Iterator::take/find/inject, range, forever|Bound infinite streams before materializing. join consumes its input.|
|List/open files|filesystem::entries/is_directory/open; builtin open|Depends on filesystem_lib. Linux behavior does not promise support in every embedded host.|
|Inspect errors/traces|Exception::message/backtrace; debug::set_*_hook|A build may lack an active hook or GUI. Logging is not implicit for every call.|
|Collection and lifetime|gc/full_gc/enable_gc/disable_gc|Not a repair for invalid C++ ownership. GC stress needs a separate experiment.|
[src/xtal/xtal_bind.cpp:760–811](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L760-L811) [src/xtal/xtal_bind.cpp:908–925](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L908-L925) [src/xtal/xtal_bind.cpp:1071–1100](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1071-L1100) [src/xtal/xtal_bind.cpp:1249–1291](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1291)

### XPEG: constructing a pattern versus matching input
`p: xpeg::bos >> "abc" >> xpeg::eos;` sequences start, literal and end. In 23 “abc” matches and “abcd” does not. These are composable objects, not a regex string sent to a separate engine. `|` selects alternatives, `>>` sequences, decl() introduces recursive rules and cap records captures; parse/scan/match serve different purposes. Upstream examples cover balanced parentheses, simplified XML, arithmetic and scanning captures, not full XML conformance. [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2089–2153](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2089-L2153) · [src/xtal/xtal_bind.cpp:2187–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2187-L2357)

### Some of the standard library is itself Xtal
xtal_bind.cpp first uses native Xdef_* registrations. Its later XTAL_BIND2/Xemb blocks include Xtal definitions and embedded data for, among others, Int::times, Iterator::map/collect/select, String’s XPEG wrappers and builtin::range. Look there rather than searching only for C++ methods. Aliases, dynamic delegation, inheritance and lazy binding mean that neither counting Xdef_method nor listing direct reflected members is a complete public API inventory. Appendices keep declared source entries and observed enumeration separate. [src/xtal/xtal_bind.cpp:1337–1386](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1337-L1386) · [src/xtal/xtal_bind.cpp:1690–1778](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1690-L1778) · [src/xtal/xtal_bind.cpp:1992–1999](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1992-L1999)


[Contents](README.md)
