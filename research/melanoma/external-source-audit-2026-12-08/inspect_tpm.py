import csv,gzip,hashlib,io,json,math,statistics,urllib.request
URL="https://ftp.ncbi.nlm.nih.gov/geo/series/GSE320nnn/GSE320038/suppl/GSE320038_Melanoma_tumor_bulk_RNAseq_TPM.tsv.gz"
with urllib.request.urlopen(URL,timeout=25) as r: raw=r.read(4*1024*1024+1)
if len(raw)>4*1024*1024: raise RuntimeError("RESOURCE_GUARD")
with gzip.GzipFile(fileobj=io.BytesIO(raw)) as r: b=r.read(32*1024*1024+1)
if len(b)>32*1024*1024: raise RuntimeError("DECOMPRESSION_GUARD")
rows=csv.reader(io.StringIO(b.decode("utf-8-sig")),delimiter="\t")
header=next(rows)
markers=("CD36","APOE","TREM2","CD163","CD68")
vals={m:[] for m in markers}; n=0
for row in rows:
    if not row: continue
    n+=1
    if len(row)!=len(header): raise RuntimeError("ROW_WIDTH")
    for m in markers:
        if row[0]==m: vals[m].append(row[1:])
def rank(v):
    order=sorted(range(len(v)),key=lambda i:v[i]); out=[0.]*len(v); a=0
    while a<len(v):
        b=a+1
        while b<len(v) and v[order[b]]==v[order[a]]: b+=1
        for i in order[a:b]: out[i]=(a+b-1)/2
        a=b
    return out
out={"source_sha256":hashlib.sha256(raw).hexdigest(),"gene_rows":n,"columns":len(header),"exact_first_column_marker_counts":{m:len(v) for m,v in vals.items()},"patient_mapping":"NOT_ESTABLISHED","clinical_association":"NOT_RUN"}
if all(len(v)==1 for v in vals.values()) and len(header)==15:
    try:
        v={m:[float(x) for x in vv[0]] for m,vv in vals.items()}
        if all(math.isfinite(x) and x>=0 for vv in v.values() for x in vv):
            out["exploratory_specimen_level_spearman"]={m:statistics.correlation(rank(v["CD36"]),rank(v[m])) if len(set(v[m]))>1 and len(set(v["CD36"]))>1 else None for m in markers[1:]}
    except ValueError: pass
print("TPM_AUDIT_RESULT "+json.dumps(out,sort_keys=True))
