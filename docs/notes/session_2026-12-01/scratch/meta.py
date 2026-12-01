import sys,re,html,subprocess,hashlib
UA="Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0 Safari/537.36"
for url in sys.argv[1:]:
  f="pages/m_"+hashlib.md5(url.encode()).hexdigest()[:10]+".html"
  r=subprocess.run(["curl","-s","-L","-A",UA,"-o",f,"-w","%{http_code} %{url_effective}",url],capture_output=True,text=True)
  print("=====",url,"->",r.stdout)
  try: s=open(f,encoding='utf-8',errors='ignore').read()
  except: print("no file");continue
  t=re.search(r'<title[^>]*>(.*?)</title>',s,re.S)
  print("TITLE:",re.sub(r'\s+',' ',html.unescape(t.group(1))).strip()[:250] if t else None)
  seen={}
  for m in re.finditer(r'<meta\s+(?:name|property)\s*=\s*"([^"]+)"\s+content\s*=\s*"([^"]*)"',s,re.I):
    k=m.group(1).lower();v=html.unescape(m.group(2)).strip()
    if k.startswith(("citation_","dc.","prism.","og:title","book:")) and k not in ("citation_reference","citation_abstract","citation_pdf_url","citation_fulltext_html_url","citation_abstract_html_url","citation_author_institution","citation_author_email","citation_author_orcid","citation_keywords"):
      seen.setdefault(k,[]).append(v)
  for m in re.finditer(r'<meta\s+content\s*=\s*"([^"]*)"\s+(?:name|property)\s*=\s*"([^"]+)"',s,re.I):
    k=m.group(2).lower();v=html.unescape(m.group(1)).strip()
    if k.startswith(("citation_","dc.","prism.","og:title")) and k not in ("citation_reference","citation_abstract","citation_pdf_url"):
      seen.setdefault(k,[]).append(v)
  for k,v in seen.items():
    if k=="citation_author" or k=="dc.creator": print(k,":","; ".join(v)[:500])
    else: print(k,":",v[0][:250])
