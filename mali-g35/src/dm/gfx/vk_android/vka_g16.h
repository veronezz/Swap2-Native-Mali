// Private offset array of a single warm worker. Keep mesh prefix intact.
// Prefer the latest record of each costly shader, then other costly variants.
// Never change serialized data, shader validation or skip rules.
static unsigned g16_prioritize(size_t *o,uint32_t n,uint32_t nm,const uint8_t *data) {
    if(n<=nm || n>65536) return 0;
    uint8_t *priority=calloc(n,1);
    size_t *tmp=malloc(n*sizeof *tmp);
    uint64_t *seen=calloc(4*n,sizeof *seen);
    if(!priority || !tmp || !seen){ free(priority);free(tmp);free(seen);return 0; }
    unsigned count=0;
    for(uint32_t j=n;j-->nm;){
        pwrec r; memcpy(&r,data+o[j],sizeof r);
        for(int k=0;k<2;k++){
            uint64_t h=r.key[k];
            if(!h || !heavy_has(h)) continue;
            if(!priority[j]){priority[j]=1;count++;}
            unsigned i=h%(4*n);
            while(seen[i] && seen[i]!=h) i=(i+1)%(4*n);
            if(!seen[i]) {seen[i]=h;priority[j]=2;}
        }
    }
    unsigned w=nm;
    for(int p=2;p>0;p--) for(uint32_t j=n;j-->nm;) if(priority[j]==p) tmp[w++]=o[j];
    for(uint32_t j=nm;j<n;j++) if(!priority[j]) tmp[w++]=o[j];
    memcpy(o+nm,tmp+nm,(n-nm)*sizeof *tmp);
    free(tmp);free(priority);free(seen);return count;
}
