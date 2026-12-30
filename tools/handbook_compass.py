#!/usr/bin/env python3
"""Read-only handbook navigator and link checker for Pytyliki."""
import argparse, json, re, sys
from pathlib import Path
from urllib.parse import unquote, urlsplit
ROOT=Path(__file__).resolve().parents[1]
DOCS=ROOT/"docs"/"handbook"
PAGES=["index.md","LEARNING_PATH.md","ARCHITECTURE_MAP.md","BRANCHES_AND_VERSIONING.md","QUALITY_AND_COMPLETION.md","SUPPLEMENTARY_MATERIALS.md","DESIGN_SYSTEM.md"]
TITLES=["Start","Learn","Architecture","Branches/releases","Quality/evidence","Materials","Design"]
LINK_RE=re.compile(r"(?<!!)\[[^\]]+\]\(([^)]+)\)")
def check():
 missing=["docs/handbook/"+p for p in PAGES if not (DOCS/p).is_file()]
 broken=[]
 for source in sorted(DOCS.glob('*.md')) if DOCS.is_dir() else []:
  for n,line in enumerate(source.read_text(encoding='utf-8').splitlines(),1):
   for raw in LINK_RE.findall(line):
    target=raw.strip().split(maxsplit=1)[0].strip('<>'); parts=urlsplit(target)
    if parts.scheme or target.startswith('#') or not parts.path: continue
    path=(source.parent/unquote(parts.path)).resolve()
    try: path.relative_to(ROOT.resolve())
    except ValueError: broken.append({'source':str(source.relative_to(ROOT)),'line':n,'target':target,'reason':'outside repository'}); continue
    if not path.exists(): broken.append({'source':str(source.relative_to(ROOT)),'line':n,'target':target,'reason':'missing'})
 return {'project':'Pytyliki','missing_pages':missing,'broken_links':broken,'status':'pass' if not missing and not broken else 'incomplete'}
def main():
 parser=argparse.ArgumentParser(description='Pytyliki handbook compass'); parser.add_argument('command',choices=['map','check','self-test'],nargs='?',default='map'); parser.add_argument('--json',action='store_true'); a=parser.parse_args()
 if a.command=='map':
  result={'project':'Pytyliki','pages':[{'title':t,'path':'docs/handbook/'+p} for t,p in zip(TITLES,PAGES)]}
  if a.json: print(json.dumps(result,ensure_ascii=False,indent=2))
  else:
   print('Pytyliki handbook compass')
   for x in result['pages']: print('- '+x['title']+': '+x['path'])
  return 0
 result=check()
 if a.command=='self-test': result['self_test']={'project':True,'page_catalog':len(PAGES)==7,'repo_root':ROOT.is_dir()}; result['status']='pass' if result['status']=='pass' and all(result['self_test'].values()) else 'incomplete'
 if a.json: print(json.dumps(result,ensure_ascii=False,indent=2))
 else:
  print('Pytyliki: '+result['status'])
  for x in result['missing_pages']: print('MISSING: '+x)
  for x in result['broken_links']: print('BROKEN: '+x['source']+':'+str(x['line'])+' -> '+x['target'])
 return 0 if result['status']=='pass' else 1
if __name__=='__main__': sys.exit(main())
