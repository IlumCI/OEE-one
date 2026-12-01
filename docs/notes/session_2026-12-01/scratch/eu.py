import sys,json,urllib.request,urllib.parse,time
B="https://eutils.ncbi.nlm.nih.gov/entrez/eutils/"
def get(u):
  for i in range(4):
    try: return json.load(urllib.request.urlopen(u,timeout=30))
    except Exception as e: time.sleep(1.5)
  return None
for q in sys.argv[1:]:
  d=get(B+"esearch.fcgi?db=pubmed&retmode=json&term="+urllib.parse.quote(q))
  ids=d["esearchresult"]["idlist"] if d else []
  print("=====",q,"->",ids[:5])
  if not ids: continue
  time.sleep(0.4)
  s=get(B+"esummary.fcgi?db=pubmed&retmode=json&id="+",".join(ids[:3]))
  for i in ids[:3]:
    r=s["result"][i]
    print(" PMID",i,"|",r.get("title"),"|",", ".join(a["name"] for a in r.get("authors",[]))[:300],"|",r.get("source"),r.get("pubdate"),r.get("volume"),"(",r.get("issue"),")",r.get("pages"),"|",r.get("elocationid"))
  time.sleep(0.4)
