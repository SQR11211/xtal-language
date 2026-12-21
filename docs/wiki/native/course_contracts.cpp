#include "xtal.h"
#include "xtal_macro.h"
#include "xtal_lib/xtal_cstdiostream.h"
#include "xtal_lib/xtal_posixfilesystem.h"
#include "xtal_lib/xtal_chcode.h"
#include "xtal_lib/xtal_errormessage_jp_utf8.h"
#include <cstdio>
using namespace xtal;

struct TrailBase {
    explicit TrailBase(int seed) : count(seed) {}
    int advance(int distance) { count += distance; return count; }
    int count;
};

struct TrailCounter : public TrailBase {
    explicit TrailCounter(int seed) : TrailBase(seed) {}
};

XTAL_PREBIND(TrailBase) { Xregister(Lib); }
XTAL_BIND(TrailBase) { Xdef_method(advance); }
XTAL_PREBIND(TrailCounter) {
    Xregister(Lib);
    Xinherit(TrailBase);
    Xdef_ctor1(int);
        Xparam(seed, 4);
}

static bool report_unexpected(const char* phase) {
    XTAL_CATCH_EXCEPT(error) {
        std::fprintf(stderr, "%s: ", phase);
        stderr_stream()->println(error);
        return true;
    }
    return false;
}

static AnyPtr eval_source(const char* text) {
    CodePtr code = compile(text);
    if (code) return code->call();
    return undefined;
}

static int exercise(const char* script_path, const char* roundtrip_path) {
    AnyPtr integer = 9;
    AnyPtr floating = 2.5f;
    AnyPtr original_text = Xs("north");
    StringPtr rendered = original_text->to_s();
    StringPtr checked_text = ptr_cast<String>(original_text);
    StringPtr wrong_type = ptr_cast<String>(integer);
    std::printf("types:%d,%.1f,%s,%s,%s\n", (int)integer->to_i(), (double)floating->to_f(),
            rendered->c_str(), checked_text ? "string" : "absent", wrong_type ? "string" : "absent");
    if (report_unexpected("types")) return 10;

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
    std::printf("\n");
    (void)a->op_at(99);
    XTAL_CATCH_EXCEPT(error) {
        std::printf("array-bound:%s\n", ptr_cast<RuntimeError>(error) ? "RuntimeError" : "other");
    }
    else {
        std::fprintf(stderr, "array-bound: expected exception\n");
        return 11;
    }

    MapPtr m = xnew<Map>();
    m->set_at(Xs("north"), 3);
    std::printf("map-absent:%s\n", is_undefined(m->at(Xs("away"))) ? "undefined" : "not-undefined");
    m->set_default_value(7);
    std::printf("map-default:%d,size:%u\n", (int)m->at(Xs("away"))->to_i(), (unsigned)m->size());
    Xfor2(key, value, m) {
        StringPtr key_text = key->to_s();
        std::printf("map-each:%s,%d\n", key_text->c_str(), (int)value->to_i());
    }
    if (report_unexpected("containers")) return 12;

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

    AnyPtr top_explicit = load(script_path);
    if (report_unexpected("load return")) return 16;
    AnyPtr top_implicit = eval_source("count: 8;");
    if (report_unexpected("implicit top level")) return 17;
    AnyPtr exposed = top_implicit->member(Xid(count));
    std::printf("top-level:%d,%d\n", (int)top_explicit->to_i(),(int)exposed->to_i());
    if (report_unexpected("top-level value")) return 18;

    cpp_class<TrailBase>();
    cpp_class<TrailCounter>();
    AnyPtr default_counter = eval_source("return lib::TrailCounter();");
    if (report_unexpected("default ctor")) return 19;
    AnyPtr named_counter = eval_source("return lib::TrailCounter(seed: 7);");
    if (report_unexpected("named ctor")) return 20;
    SmartPtr<TrailCounter> exact = ptr_cast<TrailCounter>(named_counter);
    SmartPtr<TrailBase> upcast = ptr_cast<TrailBase>(named_counter);
    if (!exact || !upcast) return 21;
    AnyPtr advanced = default_counter->send(Xid(advance), 5);
    std::printf("inherits:%d,%d,%d\n",(int)advanced->to_i(),exact->count,upcast->count);
    if (report_unexpected("inheritance")) return 22;
    SmartPtr<TrailCounter> managed = xnew<TrailCounter>(6);
    std::printf("managed-custom:%d\n", managed->advance(4));

    {
        CodePtr compiled = compile_file(script_path);
        if (report_unexpected("compile for bytecode") || !compiled) return 23;
        FileStreamPtr out = xnew<FileStream>(roundtrip_path, Xs("w"));
        out->serialize(compiled);
        out->close();
        if (report_unexpected("write bytecode")) return 24;
    }
    {
        FileStreamPtr in = xnew<FileStream>(roundtrip_path, Xs("r"));
        AnyPtr blob = in->deserialize();
        if (report_unexpected("read locally generated bytecode")) return 25;
        CodePtr code = ptr_cast<Code>(blob);
        if (!code) return 26;
        AnyPtr value = code->call();
        if (report_unexpected("call code from bytecode")) return 27;
        std::printf("trusted-code-roundtrip:%d\n", (int)value->to_i());
    }
    if (report_unexpected("convert regenerated result")) return 28;

    CodePtr invalid = compile("class :");
    XTAL_CATCH_EXCEPT(error) {
        std::printf("compile-failure:%s,null-code:%s\n",
                ptr_cast<CompileError>(error) ? "CompileError" : "other", !invalid ? "yes" : "no");
    }
    else { return 29; }
    (void)eval_source("throw \"trail\";");
    XTAL_CATCH_EXCEPT(error) {
        const ExceptionPtr caught = ptr_cast<Exception>(error);
        if (!caught) return 31;
        const StringPtr txt = caught->message();
        std::printf("execution-throw:%s\n", txt->c_str());
    }
    else { return 30; }

    return 0;
}

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    CStdioStdStreamLib streams;
    PosixFilesystemLib fs;
    UTF8ChCodeLib encoding;
    Setting settings;
    settings.std_stream_lib = &streams;
    settings.filesystem_lib = &fs;
    settings.ch_code_lib = &encoding;
    initialize(settings);
    bind_error_message();
    const int status = exercise(argv[1], argv[2]);
    uninitialize();
    return status;
}
