"""Bounded public GEO metadata and expression-availability audit, not a clinical score."""
import concurrent.futures, csv, gzip, hashlib, io, json, re, urllib.request
TARGETS=("GSE300793","GSE300445","GSE300446","GSE294273","GSE294272","GSE347762","GSE320041","GSE320038")
MAX_BYTES=4*1024*1024
MAX_TEXT=64*1024*1024
def fetch(url):
    with urllib.request.urlopen(url,timeout=20) as r:
        raw=r.read(MAX_BYTES+1)
    if len(raw)>MAX_BYTES: raise ValueError("RESOURCE_GUARD")
    return raw
def inspect(acc):
    root="https://ftp.ncbi.nlm.nih.gov/geo/series/"+acc[:-3]+"nnn/"+acc+"/"
    out={"accession":acc,"model_scored":False}
    try:
        raw=fetch(root+"matrix/"+acc+"_series_matrix.txt.gz")
        with gzip.GzipFile(fileobj=io.BytesIO(raw)) as f: data=f.read(MAX_TEXT+1)
        if len(data)>MAX_TEXT: raise ValueError("DECOMPRESSION_GUARD")
        text=data.decode("utf-8")
        if acc not in text: raise ValueError("ACCESSION_MISMATCH")
        ids=[]; fields=set(); begin=False; nrows=0; width_errors=0
        for row in csv.reader(io.StringIO(text),delimiter="\t"):
            if not row: continue
            if row[0]=="!Sample_geo_accession": ids=row[1:]
            if row[0]=="!Sample_characteristics_ch1":
                fields.update(x.split(":",1)[0].strip().lower() for x in row[1:] if ":" in x)
            if row[0]=="!series_matrix_table_begin": begin=True; continue
            if row[0]=="!series_matrix_table_end": begin=False; continue
            if begin and row[0]!="ID_REF":
                nrows+=1
                if len(row)!=len(ids)+1: width_errors+=1
        if not ids or len(ids)!=len(set(ids)) or any(not re.fullmatch(r"GSM[0-9]+",x) for x in ids): raise ValueError("INVALID_SAMPLE_ACCESSIONS")
        if width_errors: raise ValueError("MATRIX_WIDTH")
        # Report only aggregate counts. No sample identifiers, free-text fields, expression values or labels.
        out.update(matrix_status="COMPUTATION_PASS_METADATA_ONLY",samples=len(ids),matrix_gene_rows=nrows,characteristic_field_count=len(fields),sha256=hashlib.sha256(raw).hexdigest(),compressed_bytes=len(raw),patient_endpoint_mapping="NOT_ESTABLISHED")
    except Exception as e:
        out.update(matrix_status="INCOMPLETE",error_type=type(e).__name__)
    try:
        listing=fetch(root+"suppl/").decode("utf-8")
        names=re.findall(r'href="([^"]+)"',listing)
        names=[n for n in names if re.fullmatch(r"[A-Za-z0-9_.+%-]+",n) and n.startswith(acc)]
        out.update(supplement_listing_status="PASS" if names else "NO_MATCHING_FILES",supplement_file_count=len(names))
    except Exception as e:
        out.update(supplement_listing_status="INCOMPLETE",supplement_error_type=type(e).__name__)
    return out
def main():
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as ex: results=list(ex.map(inspect,TARGETS))
    print("AUDIT_RESULT "+json.dumps({"results":results,"raw_patient_data_redistributed":False,"cd36_association":"NOT_RUN","legacy_v2":"UNCHANGED","clinical_validation":"NOT_ESTABLISHED"},sort_keys=True))
    if any(r["matrix_status"]!="COMPUTATION_PASS_METADATA_ONLY" for r in results): raise SystemExit("ONE_OR_MORE_SOURCE_CHECKS_INCOMPLETE")
if __name__=="__main__": main()
