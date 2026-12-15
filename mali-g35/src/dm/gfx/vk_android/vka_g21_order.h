// Preserve mesh prefix. Take one recorded variant per pair, preferring
// the exact slow keys learned by g18order. Keep all other records in order.
static unsigned g21order(size_t *offs,unsigned n,unsigned nm,const uint8_t *data,unsigned learned){
    unsigned picked=0, extra=0;
    for(unsigned p=0;p<5;p++){
        for(unsigned i=nm+picked;i<n;i++){
            pwrec r;memcpy(&r,data+offs[i],sizeof r);
            if(r.kind!=VKA_PW_GFX || r.bad || r.key[0]!=g21pairs[p][0] || r.key[1]!=g21pairs[p][1])continue;
            if(i>=nm+learned+extra)extra++;
            size_t x=offs[i];memmove(offs+nm+picked+1,offs+nm+picked,(i-nm-picked)*sizeof x);
            offs[nm+picked++]=x;break;
        }
    }
    return learned+extra;
}
