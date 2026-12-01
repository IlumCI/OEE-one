#!/bin/bash
# usage: pm.sh "query"  -> fetch PubMed search (redirects to article if unique)
UA="Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0 Safari/537.36"
q=$(python3 -I -c 'import sys,urllib.parse;print(urllib.parse.quote(sys.argv[1]))' "$1")
f=pages/pm_$(echo "$1"|md5sum|cut -c1-8).html
url=$(curl -s -L -A "$UA" -o "$f" -w '%{url_effective}' "https://pubmed.ncbi.nlm.nih.gov/?term=$q")
echo "URL: $url"
python3 -I - "$f" <<'PY'
import sys,re,html
s=open(sys.argv[1],encoding='utf-8',errors='ignore').read()
def meta(n):
  m=re.findall(r'<meta name="%s" content="([^"]*)"'%n,s)
  return [html.unescape(x) for x in m]
for n in ["citation_title","citation_journal_title","citation_date","citation_volume","citation_issue","citation_firstpage","citation_doi","citation_pmid"]:
  v=meta(n)
  if v: print(n,":",v[0])
a=meta("citation_authors")
if a: print("authors:",a[0][:400])
c=re.search(r'<span class="cit">(.*?)</span>',s,re.S)
if c: print("cit:",html.unescape(c.group(1)).strip())
if not meta("citation_title"):
  for m in re.finditer(r'class="docsum-title"[^>]*>(.*?)</a>',s,re.S):
    print("RESULT:",re.sub(r'\s+',' ',re.sub(r'<[^>]+>','',html.unescape(m.group(1)))).strip()[:200])
PY
