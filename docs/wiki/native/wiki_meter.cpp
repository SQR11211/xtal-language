#include "xtal.h"
#include "xtal_macro.h"
#include "xtal_lib/xtal_cstdiostream.h"
#include "xtal_lib/xtal_posixfilesystem.h"
#include "xtal_lib/xtal_chcode.h"
using namespace xtal;
struct WikiMeter {
  int n;
  explicit WikiMeter(int v): n(v) {}
  int add(int v) { return n += v; }
};
XTAL_PREBIND(WikiMeter) { Xregister(Lib); Xdef_ctor1(int); }
XTAL_BIND(WikiMeter) { Xdef_var(n); Xdef_method(add); }
int main(int argc,char** argv) {
  if(argc!=2)return 2;
  CStdioStdStreamLib io; PosixFilesystemLib fs; UTF8ChCodeLib encoding;
  Setting cfg; cfg.std_stream_lib=&io; cfg.filesystem_lib=&fs; cfg.ch_code_lib=&encoding;
  initialize(cfg);
  int status=0;
  { cpp_class<WikiMeter>(); load(argv[1]);
    XTAL_CATCH_EXCEPT(e){stderr_stream()->println(e); status=1;}
  }
  uninitialize(); return status;
}
