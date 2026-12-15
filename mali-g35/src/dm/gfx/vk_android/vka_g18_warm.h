// Rank exact records, newest slow successful graphics builds first.
// On disk these hashes are hints only. Validation and deadly checks still apply.
static pthread_mutex_t g18lock=PTHREAD_MUTEX_INITIALIZER;
static uint64_t g18hot[64];
static unsigned g18count;
static int g18file(char *path){
    return *g_pw_path && snprintf(path,1152,"%s.g18",g_pw_path)<1152;
}
static void g18learn(vka_shader *const sh[5],int kind,const void *kb,uint32_t len,uint64_t ms){
    char path[1152];
    if(ms<250 || (ms<400 && !VKA_ENV("DM_VK_MALI_LEARN32",0)) || !g18file(path))return;
    pwrec r;memset(&r,0,sizeof r);r.kind=kind;r.klen=len;
    for(int i=0;i<5;i++) r.key[i]=sh[i]?sh[i]->key:0;
    uint64_t hash=vka_pw_hash(&r,kb);
    pthread_mutex_lock(&g18lock);
    unsigned j=0;while(j<g18count && g18hot[j]!=hash)j++;
    if(j==g18count && j<64)g18count++;
    if(j==64)j--;
    memmove(g18hot+1,g18hot,j*sizeof(hash));g18hot[0]=hash;
    char tmp[1160];snprintf(tmp,sizeof tmp,"%s.tmp",path);
    FILE *f=fopen(tmp,"wb");
    if(f){int ok=fwrite(g18hot,sizeof(hash),g18count,f)==g18count;
        if(!fclose(f)&&ok)rename(tmp,path);else unlink(tmp);}
    pthread_mutex_unlock(&g18lock);
}
static void g18load(void){
    char path[1152];if(!g18file(path))return;
    FILE *f=fopen(path,"rb");if(!f)return;
    g18count=fread(g18hot,sizeof(uint64_t),64,f);fclose(f);
}
static unsigned g18order(size_t *o,unsigned n,unsigned nm,const uint8_t *data){
    unsigned w=nm;
    pthread_mutex_lock(&g18lock);
    for(unsigned j=0;j<g18count;j++){
        for(unsigned i=w;i<n;i++){
            pwrec r;memcpy(&r,data+o[i],sizeof r);
            if(vka_pw_hash(&r,data+o[i]+sizeof r)!=g18hot[j])continue;
            size_t t=o[i];memmove(o+w+1,o+w,(i-w)*sizeof *o);o[w++]=t;break;
        }
    }
    pthread_mutex_unlock(&g18lock);
    return w-nm;
}
