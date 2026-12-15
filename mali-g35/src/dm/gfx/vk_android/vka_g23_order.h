// Move only exact learned variants. Never synthesize a key from a shader pair.
static void g23order(size_t *o,unsigned n,const uint8_t *data){
    static const uint64_t costly[][2]={
        {0x6f97448ab85ace9fULL,0xef681f9fd6d1b1a4ULL},
        {0x4671e5e647fc5455ULL,0x9676e0e11d36ace4ULL},
        {0x44a1f699885139b1ULL,0x42c81530252badf1ULL},
        {0xea07a4c30eb1ff0eULL,0x53531d1314483ccaULL},
        {0x1d70ec9618fda007ULL,0x01fb30494148820bULL}};
    unsigned w=0;
    for(unsigned p=0;p<sizeof costly/sizeof *costly;p++)
        for(unsigned i=w;i<n;i++){
            pwrec r; memcpy(&r,data+o[i],sizeof r);
            if(r.kind!=VKA_PW_GFX || r.bad || memcmp(r.key,costly[p],sizeof costly[p]))continue;
            size_t x=o[i];memmove(o+w+1,o+w,(i-w)*sizeof *o);o[w++]=x;break;
        }
}
