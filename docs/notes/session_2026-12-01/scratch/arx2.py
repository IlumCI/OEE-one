import sys,re,html,subprocess,time
UA="Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0 Safari/537.36"
for aid in sys.argv[1:]:
  url="https://arxiv.org/abs/"+aid
  f="pages/arx_"+aid.replace('/','_')+".html"
  subprocess.run(["curl","-s","-L","-A",UA,"-o",f,url])
  s=open(f,encoding='utf-8',errors='ignore').read()
  def m(n): return [html.unescape(x) for x in re.findall(r'<meta name="%s" content="([^"]*)"'%n,s)]
  print("=====",url)
  print(" title:",(m("citation_title") or [None])[0])
  print(" authors:","; ".join(m("citation_author"))[:300])
  print(" date:",(m("citation_date") or [None])[0])
  for lab,cls in [("comments","comments"),("jref","jref")]:
    x=re.search(r'<td class="tablecell %s[^"]*">(.*?)</td>'%cls,s,re.S)
    if x: print(" %s:"%lab,re.sub(r'\s+',' ',re.sub(r'<[^>]+>','',html.unescape(x.group(1)))).strip()[:200])
  a=re.search(r'<blockquote class="abstract[^"]*">(.*?)</blockquote>',s,re.S)
  if a: print(" abs:",re.sub(r'\s+',' ',re.sub(r'<[^>]+>','',html.unescape(a.group(1)))).strip()[:1100])
  time.sleep(0.5)
