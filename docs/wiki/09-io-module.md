# Modules, I/O, formatting and serialization

**English** · [日本語](ja/09-io-module.md) · [繁體中文](zh-TW/09-io-module.md)

### Four entry points with different contracts
1. `compile(source,source_name)` and `compile_file(path)` produce Code, not proof that the file body ran. Invoke it explicitly with `code()` or C++ `code->call()`.
2. `load(filename)` compiles and executes the file; the CLI follows this path after parsing script arguments. Distinguish missing files, syntax errors and errors after execution starts.
3. `require_source(name)` consults hooks (mappings or functions supplying Code) before files. `require(name)` calls that Code. Do not assume permanent identity caching from other languages’ require. The code constructs a temporary name.xtalc string yet actually passes name to open; follow the argument, not the suffix in an adjacent line. [src/xtal/xtal_environment.cpp:988–1051](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_environment.cpp#L988-L1051)
4. `lib::name` first checks existing members; AutoLoader then searches its path list. A non-undefined result can be stored as a member. `lib.append_load_path(".")` controls the lookup directory. In 29 a separate wikimodule.xtal returns [34]; two lookups return the same object. In 20 an integer is registered without any file. Failure handling is path dependent, not universal negative caching. [src/xtal/xtal_lib.cpp:9–64](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_lib.cpp#L9-L64)

### File scope, environment and exported names
`filelocal` is the file’s top level; builtin provides names such as println, and lib is a lookup/registration object. global has separate overwrite behavior. For import issues check cwd, load paths, the returned value and prior registrations before guessing from file extensions. Probe 29 deliberately runs with probes/ as cwd.

### Streams and formatting
MemoryStream reads/writes memory; StringStream wraps a string; FileStream(path,mode) depends on the host filesystem. Standard streams and compression wrappers are separate classes. tell/seek manage position; get_s/get_s_all are not numeric byte reads. Probe 24 writes u8, rewinds, reads 23. Probe 30 writes put_u16be(0x1234) and reads bytes 18,52 (hexadecimal 12,34): trust explicit le/be operations, not host CPU endianness. [src/xtal/xtal_bind.cpp:610–730](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L610-L730)

String distinguishes length from data_size. With multibyte input, distinguish characters, storage units and bytes. The GCC CLI allows UTF-8, SJIS and EUC; `%f` formats, whereas `%t`/Text and translation maps are another layer. Check the selected character library before changing a language rule. [gcc/xtal.cpp:16–46](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/gcc/xtal.cpp#L16-L46) · [src/xtal/xtal_bind.cpp:150–183](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L150-L183) · [src/xtal/xtal_bind.cpp:1249–1260](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1249-L1260)

### Persistence
`ms.serialize(a); ms.seek(0); b:ms.deserialize;` round-trips Xtal serialization. In 31 a contains itself: b[2]===b and b[1] is 8 after reading. Upstream separately tests Values and inherited instances. This is not JSON or proof of cross-revision/CPU/host compatibility. Format versions are independent of the language version. For interchange, specify byte order, encoding, versions and admissible types; this book tests trusted local inputs, not arbitrary object streams from strangers. [test/test_serialize.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_serialize.xtal) · [src/xtal/xtal_serializer.cpp:7–33](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_serializer.cpp#L7-L33) · [doc/usedoc.cpp:461–480](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/usedoc.cpp#L461-L480)


[Contents](README.md)
