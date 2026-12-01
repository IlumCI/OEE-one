import sys,json,urllib.request,urllib.parse,time
for q in sys.argv[1:]:
  if q.startswith("10."):
    u="https://api.crossref.org/works/"+urllib.parse.quote(q)
  else:
    u="https://api.crossref.org/works?rows=4&query.bibliographic="+urllib.parse.quote(q)
  try: d=json.load(urllib.request.urlopen(urllib.request.Request(u,headers={"User-Agent":"refcheck/0.1"}),timeout=40))
  except Exception as e: print("ERR",q,e);continue
  items=[d["message"]] if q.startswith("10.") else d["message"]["items"]
  print("=====",q)
  for it in items:
    au="; ".join((a.get("given","")+" "+a.get("family","")).strip() for a in it.get("author",[]))[:300]
    ed="; ".join((a.get("given","")+" "+a.get("family","")).strip() for a in it.get("editor",[]))[:200]
    dp=it.get("published-print",it.get("published",it.get("issued",{}))).get("date-parts")
    print(" -",it.get("title"),"|",au,"| ed:",ed,"|",it.get("container-title"),"|",dp,"| v",it.get("volume"),"i",it.get("issue"),"p",it.get("page"),"|",it.get("publisher"),"|",it.get("DOI"),"|",it.get("type"))
  time.sleep(0.3)
