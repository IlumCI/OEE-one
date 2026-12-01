import json,sys,urllib.request,urllib.parse
qs=sys.argv[1:]
for q in qs:
  u="https://www.googleapis.com/books/v1/volumes?q="+urllib.parse.quote(q)+"&maxResults=5"
  try:
    d=json.load(urllib.request.urlopen(u,timeout=30))
  except Exception as e:
    print("ERR",q,e);continue
  print("=== ",q)
  for it in d.get("items",[])[:5]:
    v=it["volumeInfo"]
    print(" -",v.get("title"),"|",v.get("subtitle"),"|",v.get("authors"),"|",v.get("publisher"),"|",v.get("publishedDate"),"|",[x.get("identifier") for x in v.get("industryIdentifiers",[])],"|",v.get("infoLink"))
