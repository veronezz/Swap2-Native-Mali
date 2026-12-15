// Optional per-title portable cache. No VkPipelineCache data crosses devices.
// Called with g_pw_mu held before any worker. Validate the entire list before merging.
static uint64_t shared24[64];
static void load24(void){
    char path[1152];
    snprintf(path,sizeof path,"%s.shared24",g_pw_path);
    FILE *f=fopen(path,"rb"); if(!f)return;
    long sz=fseek(f,0,SEEK_END)?-1:ftell(f);
    rewind(f);
    uint8_t *d=sz>536 && sz<=8389120?malloc((size_t)sz):NULL;
    int readok=d && fread(d,1,(size_t)sz,f)==(size_t)sz;
    fclose(f);
    if(readok){
        size_t len=(size_t)sz-512,o; uint32_t n;
        if(!memcmp(d,VKA_PW_MAGIC2,8) && !vka_pw_header(d,len,&o,&n) && n && n<=16384){
            for(uint32_t i=0;i<n;i++){
                pwrec r; const uint8_t *kb; int ok;
                if(!vka_pw_next(d,len,&o,&r,&kb,&ok)||!ok||r.bad)goto reject;
            }
            if(o==len){
                const char *why=NULL;uint32_t sk=0;
                int added=pw_take(d,len,&sk,&why);
                if(added>0)g_pw_dirty=1;
                memcpy(shared24,d+len,512);
                VLOG("MALI-V3G24 shared total=%u added=%d",n,added);
                free(d);return;
            }
        }
    }
reject:
    VLOG("MALI-V3G24 shared rejected");free(d);
}
// Alternate exact local and community slow records. Fill at most 4 gaps with
// recorded graphics states if a device has no learned priorities yet.
static unsigned order24(size_t *o,unsigned n,const uint8_t *d){
    uint64_t local[64]={0};
    pthread_mutex_lock(&g18lock);
    memcpy(local,g18hot,g18count*sizeof(*local));
    pthread_mutex_unlock(&g18lock);
    unsigned w=0;
    for(unsigned j=0;j<128 && w<24;j++){
        uint64_t h=(j&1)?shared24[j/2]:local[j/2];
        if(!h)continue;
        for(unsigned i=w;i<n;i++){
            pwrec r;memcpy(&r,d+o[i],sizeof r);
            if(r.kind!=VKA_PW_GFX || r.bad || vka_pw_hash(&r,d+o[i]+sizeof r)!=h)continue;
            size_t t=o[i];memmove(o+w+1,o+w,(i-w)*sizeof *o);o[w++]=t;break;
        }
    }
    if(w<4){
        for(unsigned i=w;i<n && w<4;i++){
            pwrec r;memcpy(&r,d+o[i],sizeof r);
            if(r.kind!=VKA_PW_GFX || r.bad)continue;
            size_t t=o[i];memmove(o+w+1,o+w,(i-w)*sizeof *o);o[w++]=t;
        }
    }
    return w;
}
