#!/usr/bin/env python3
"""Run r483 Wiki probes with isolated processes (stdlib only)."""
import json, pathlib, subprocess, sys
base=pathlib.Path(__file__).resolve().parent
p=base/('advanced' if sys.argv[-1:]==['--advanced'] else 'probes')
if sys.argv[-1:]==['--advanced']:sys.argv.pop()
if len(sys.argv)!=2:
    raise SystemExit("usage: python3 verify.py /absolute/path/to/bin/xtal.exe [--advanced]")
exe=str(pathlib.Path(sys.argv[1]).resolve())
records=json.loads((p/'expected.json').read_text(encoding='utf-8'))
bad=0
for n,e in sorted(records.items()):
    f=p/(n+'.xtal')
    try:
        r=subprocess.run([exe,str(f)],cwd=p,capture_output=True,timeout=10)
        out=r.stdout.decode("utf-8").replace("\r\n","\n")
        err=r.stderr.decode("utf-8").replace("\r\n","\n")
        want=e if isinstance(e,str) else e["output"]
        want=want+"\n" if want else ""
        err_ok=(not err) if isinstance(e,str) else (e["error"] in err)
        ok=(r.returncode==0 and out==want and err_ok)
        print(f'{n}: {"PASS" if ok else "FAIL"}')
        if not ok: print(" rc=",r.returncode,"stdout=",repr(out),"stderr=",repr(err))
    except (OSError, subprocess.TimeoutExpired, UnicodeDecodeError) as x:
        ok=False;print(n,"ERROR:",x)
    if not ok: bad+=1
print(f"{len(records)-bad}/{len(records)} passed; expected diagnostic cases: {sum(isinstance(v,dict) for v in records.values())}")
raise SystemExit(bool(bad))
