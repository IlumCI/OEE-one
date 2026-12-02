#!/usr/bin/env python3
# Writes docs/REPORT_2026-12-02.md from the live doc's markdown export: decodes the latest export (bytes_b64) found in a
# session transcript (or reads a decoded .md), puts the chart PNGs of docs/report/ where the doc embeds its widgets,
# and adds a header. Usage: report_export.py TRANSCRIPT.jsonl|EXPORT.md OUT.md
import sys,re,base64
src,out=sys.argv[1],sys.argv[2]
if src.endswith('.md'):md=open(src).read()
else:
  last=None
  for l in open(src):
    if 'bytes_b64' in l:
      for m in re.finditer(r'\\?"bytes_b64\\?"\s*:\s*\\?"([A-Za-z0-9+/=]+)',l):last=m.group(1)
  md=base64.b64decode(last).decode('utf-8')
P=[('whole-era blocks','ar8c_era.png','Knowledge over one law'),('_fid','ar8c_fidelity.png','What sets how far it builds'),
   ('w2b7','ar10_alleles.png','AR10 alleles by epoch'),('x4','ar10x4_split.png','Knowledge or habits'),('stats.txt, verdict.txt','ar10x_forest.png','Fidelity assays')]
def rep(m):
  cap=m.group(1);c=cap.replace('\\','')
  for key,png,alt in P:
    if key in c:return '![%s](report/%s)\n\n*%s*'%(alt,png,cap)
  return m.group(0)
md2,n=re.subn(r'&#91;embedded content: (.*?)\\\]',rep,md)
md2=re.sub(r' \u00b7 @[^\n]+','',md2)  # no personal names in the repository copy (the byline's mention chip)
hd=('> Exported from the live report (https://claude.ai/artifact/4SXPqX34Zn7oy358S4m36H) at the end of the session. The charts '
    'are screenshots of the live widgets (docs/report/*.png); their data and generators are in docs/results/ and '
    'docs/notes/session_2026-12-01/charts/.\n\n')
i=md2.find('\n\n')+2  # after the title line
open(out,'w').write(md2[:i]+hd+md2[i:])
print('embeds replaced:',n,'| left:',md2.count('embedded content'))
