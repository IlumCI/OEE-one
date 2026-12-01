#!/bin/bash
# usage: gbook.sh ISBN
UA="Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0 Safari/537.36"
f=pages/gb_$1.html
curl -s -L -A "$UA" "https://books.google.com/books?vid=ISBN$1" -o "$f"
python3 -I - "$f" <<'PY'
import sys,re,html
s=open(sys.argv[1],encoding='utf-8',errors='ignore').read()
t=re.search(r'<title>(.*?)</title>',s,re.S)
print("TITLE:",html.unescape(t.group(1)).strip() if t else None)
for m in re.finditer(r'<meta (?:property|name)="(og:title|description|og:description|og:url)" content="([^"]*)"',s):
  print(m.group(1),":",html.unescape(m.group(2))[:300])
# bibliographic table
b=re.search(r'Bibliographic information(.*?)</table>',s,re.S)
if b:
  txt=re.sub(r'<[^>]+>',' | ',b.group(1));txt=re.sub(r'(\s*\|\s*)+',' | ',html.unescape(txt))
  print("BIB:",txt[:900])
PY
