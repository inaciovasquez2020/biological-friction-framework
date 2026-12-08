# Inspect public processed RDS; no outcome labels or patient-level output.
args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==1L)
x <- readRDS(args[1])
markers <- c("CD36","APOE","TREM2","CD163","CD68")
cat("RDS_ROOT_CLASS",paste(class(x),collapse=","),"\n")
inspect <- function(m, tag) {
  if (!(is.matrix(m) || is.data.frame(m))) return(invisible(NULL))
  cat("TABLE",tag,"DIM",nrow(m),ncol(m),"\n")
  # Only exact gene symbols in explicit row names or a unique recognized gene column.
  if (nrow(m)<5L || ncol(m)<2L) return(invisible(NULL))
  for (axis in c("rows","columns")) {
    y <- if(axis=="rows") m else t(m)
    ids <- rownames(y)
    if(is.null(ids) || !all(vapply(markers,function(g)sum(ids==g)==1L,logical(1)))) next
    k <- match(markers,ids)
    z <- y[k,,drop=FALSE]
    if(is.data.frame(z) && !all(vapply(z,is.numeric,logical(1)))) next
    z <- as.matrix(z)
    if(!is.numeric(z) || any(!is.finite(z))) next
    # No labels, no patient linkage, no p-values or claim of independent specimens.
    rho <- vapply(seq.int(2L,length(markers)),function(j) suppressWarnings(cor(z[1,],z[j,],method="spearman")),numeric(1))
    cat("MARKER_COVERAGE",tag,axis,"N_SPECIMENS",ncol(z),"\n")
    for(j in seq_along(rho)) cat("EXPLORATORY_RHO",markers[j+1L],format(rho[j],digits=12),"\n")
    return(invisible(NULL))
  }
  cat("MARKER_MAPPING_NOT_ESTABLISHED",tag,"\n")
}
if (is.matrix(x)||is.data.frame(x)) { inspect(x,"root")
} else if (is.list(x) && !is.object(x)) {
  cat("PLAIN_LIST_LENGTH",length(x),"\n")
  stopifnot(length(x)<=200L)
  for(i in seq_along(x)) inspect(x[[i]],paste0("element_",i))
} else cat("UNSUPPORTED_OBJECT_CLASS\n")
cat("CLINICAL_ENDPOINT_MAPPING := NOT_ESTABLISHED\n")
