# December 2026 melanoma source preflight

Bounded metadata/matrix inspection only. The exact-head workflow reports hashes, sample counts and gene-row availability without publishing sample identifiers or expression data. Source guards and download failures mean INCOMPLETE. No endpoint assignment from a guessed label, no clinical scoring, no biological mechanism claim.

| Accession | Intended use | Boundary |
|---|---|---|
| GSE300793 | Pretreatment bulk cohort, 57 samples reported | Source and independent-patient/relapse mapping must be verified; not RECIST |
| GSE300445 | Spatial localization, four primary specimens | Same study as GSE300793; not independent replication |
| GSE300446 | snRNA-seq, two metastases | Same study; not baseline outcome validation |
| GSE294273 | Single-cell immune interaction | Already registered; processed archive ~742.5 MB not downloaded |
| GSE294272 | Related bulk expression | Same study as GSE294273 |
| GSE347762 | Combination immunotherapy pilot | Separate treatment endpoint |
| GSE320041 | Spatial ecotypes | Localization, not clinical prediction |
| GSE320038 | Related bulk TPM resource | Assay compatibility and outcome mapping required |

Authoritative accession pages use https://www.ncbi.nlm.nih.gov/geo/query/acc.cgi?acc= followed by the accession. Study references: https://pmc.ncbi.nlm.nih.gov/articles/PMC13289303/ and https://pmc.ncbi.nlm.nih.gov/articles/PMC13408351/.

Keep all previously negative GSE91061 and matched-baseline CD36 evidence unchanged. Primary proposed future hypothesis: patient-level CD36 association with prespecified relapse endpoint, with myeloid composition and independent macrophage annotation audited separately. Bulk CD36 cannot identify cell of origin; no frozen seven-gene FPKM scorer transfer to another assay. No source matrices redistributed. No raw or controlled-access reads requested.
