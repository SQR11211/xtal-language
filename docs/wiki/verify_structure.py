#!/usr/bin/env python3
"""Check table/section parity, pinned-source reference parity, and local paths.
Usage: python3 verify_structure.py [path-to-r483-checkout]
Outputs JSON and exits nonzero on any mismatch. Requires only Python 3.
"""
import collections, hashlib, json, pathlib, re, sys, urllib.parse
root=pathlib.Path(__file__).resolve().parent
locales=['en','ja','zh-TW']
dirs=[root,root/'ja',root/'zh-TW']
rev='e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3'
prefix='https://github.com/SQR11211/xtal-language/blob/'+rev+'/'
source=pathlib.Path(sys.argv[1]).resolve() if len(sys.argv)>1 else None
errors=[]
opcode_targets_checked=0
books=[{p.name:p for p in d.glob('*.md')} for d in dirs]
names=sorted(books[0]); targets=set(); locs=0; pins=0; bounds=0; seen={}
def scan(p):
 global locs,pins,bounds,opcode_targets_checked
 text=p.read_text(encoding='utf-8')
 shape=[]; sources=[]; fence=False; snippets=[]; block=[]
 for line in text.splitlines():
  if line.lstrip().startswith(chr(96)*3):
   shape.append('fence');fence=not fence
   if not fence:snippets.append(tuple(block));block=[]
   continue
  if fence:
   block.append(line.split('//',1)[0].rstrip())
   continue
  if re.match(r'^#{1,6} ',line):shape.append('H'+str(len(line)-len(line.lstrip('#'))))
  elif line.startswith('|'):shape.append('row')
  elif re.match(r'^(?:[-*]|\d+\.) ',line):shape.append('list')
  if source and p.name=='17-opcodes.md' and re.match(r'^\|\d+\|',line):
   num,op=line.split('|')[1:3];refs=re.findall(r'#L(\d+)\)',line)
   if len(refs)!=2:errors.append([p.name,op,'expected declaration and dispatch refs'])
   else:
    for file,line_no,pattern in [('xtal_inst.h',refs[0],r'XTAL_DEF_INST_\d+\(\s*'+num+r'\s*,\s*'+op+r'\b'),('xtal_vmachine.cpp',refs[1],r'XTAL_VM_CASE(?:_FIRST)?\('+op+r'\)')]:
     q=source/'src'/'xtal'/file
     if q.is_file():
      lines=q.read_bytes().splitlines();n=int(line_no)
      if not 1<=n<=len(lines) or not re.search(pattern,lines[n-1].decode('utf-8','replace')):errors.append([p.name,op,file,n,'anchored source token mismatch'])
      opcode_targets_checked+=1
  for name,url in re.findall(r'\[([^\]\n]*)\]\(([^)\s]*)\)',line):
   if url.startswith(prefix):
    sources.append(url);pins+=1
    rp,_,anchor=url[len(prefix):].partition('#');targets.add((rp,anchor))
    if source:
     fn=source/rp
     if not fn.is_file():errors.append([str(p.relative_to(root)),url,'source file missing']);continue
     if anchor:
      m=re.fullmatch(r'L(\d+)(?:-L(\d+))?',anchor)
      if not m:errors.append([str(p.relative_to(root)),url,'unexpected anchor']);continue
      if rp not in seen:seen[rp]=len(fn.read_bytes().splitlines())
      if not 1<=int(m[1])<=int(m[2] or m[1])<=seen[rp]:errors.append([str(p.relative_to(root)),url,'line bounds'])
      bounds+=1
   elif not urllib.parse.urlparse(url).scheme and not url.startswith('#'):
    locs+=1
    loc=(p.parent/urllib.parse.unquote(url.split('#')[0])).resolve()
    if not loc.exists() or root not in loc.parents:errors.append([str(p.relative_to(root)),url,'local target missing or outside Wiki'])
 if fence:errors.append([p.name,'unterminated fence'])
 return shape,sorted(sources),snippets
for b in books[1:]:
 if sorted(b)!=names:errors.append(['page inventory mismatch'])
for name in names:
 ff=[scan(b[name]) for b in books if name in b]
 for num,res in enumerate(ff[1:],1):
  for k,tag in enumerate(['heading/table/list/fence shape','pinned references','code examples without comments']):
   if res[k]!=ff[0][k]:errors.append([locales[num],name,tag, 'en='+str(len(ff[0][k])), 'translation='+str(len(res[k]))])
result={'source_commit':rev,'languages':locales,'pages_each':len(names),'markdown_pages':sum(len(b) for b in books),'pinned_link_occurrences':pins,'distinct_pinned_source_targets':len(targets),'relative_link_occurrences':locs,'pinned_line_ranges_checked_against_optional_source':bounds,'exact_opcode_declaration_and_dispatch_targets':opcode_targets_checked,'checks':['same page inventory','heading depths; table rows; list items; fenced blocks','code examples ignoring translated comments','pinned source reference multiset','relative Markdown links','optional checkout line ranges and opcode source identifiers'],'errors':errors}
print(json.dumps(result,ensure_ascii=False,indent=2))
sys.exit(bool(errors))
