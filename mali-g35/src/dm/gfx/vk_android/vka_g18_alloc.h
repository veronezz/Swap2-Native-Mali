// Pipeline host callbacks only. Keep allocator identity fixed for the device.
// Pool medium objects in 2 MiB slabs. Larger alignments and small allocations
// use malloc. Never assume the ICD routes internal allocations through us.
#include <sys/mman.h>
typedef struct g18slab {struct g18slab *next; void *head; unsigned used;} g18slab;
typedef struct {size_t size; void *base; g18slab *owner; unsigned bin;} g18hdr;
static pthread_mutex_t g18mu=PTHREAD_MUTEX_INITIALIZER;
static g18slab *g18bins[32];
static unsigned g18blocks,g18live,g18peak;
#define G18SPAN (2u<<20)
static void *VKAPI_PTR g18alloc(void *u,size_t n,size_t a,VkSystemAllocationScope scope){
    (void)u;(void)scope;
    if(a<16)a=16;
    if((a&(a-1)) || a>SIZE_MAX/2 || n>SIZE_MAX-a-sizeof(g18hdr)) return NULL;
    size_t need=n+a+sizeof(g18hdr), step=8192;
    unsigned b=0;
    while(b<32 && step<need){step+=8192;b++;}
    g18slab *s=NULL; void *raw=NULL;
    if(n>=8192 && b<32){
        pthread_mutex_lock(&g18mu);
        for(s=g18bins[b];s&&!s->head;s=s->next){}
        if(!s && g18blocks<128){
            void *mem=mmap(NULL,G18SPAN,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
            if(mem!=MAP_FAILED){
                s=mem; s->next=g18bins[b];g18bins[b]=s;g18blocks++;
                for(size_t off=64;off+step<=G18SPAN;off+=step){
                    void **p=(void**)((char*)mem+off);*p=s->head;s->head=p;
                }
            }
        }
        if(s){raw=s->head;s->head=*(void**)raw;s->used++;if(++g18live>g18peak)g18peak=g18live;}
        pthread_mutex_unlock(&g18mu);
    }
    if(!raw)raw=malloc(need);
    if(!raw)return NULL;
    void *out=(void*)(((uintptr_t)raw+sizeof(g18hdr)+a-1)&~(uintptr_t)(a-1));
    *((g18hdr*)out-1)=(g18hdr){n,raw,s,b};
    return out;
}
static void VKAPI_PTR g18free(void *u,void *p){
    (void)u;if(!p)return;
    g18hdr h=*((g18hdr*)p-1);g18slab *s=h.owner;
    if(!s){free(h.base);return;}
    pthread_mutex_lock(&g18mu);
    *(void**)h.base=s->head;s->head=h.base;g18live--;
    if(!--s->used){
        g18slab **link=&g18bins[h.bin];
        while(*link!=s)link=&(*link)->next;
        *link=s->next;g18blocks--;munmap(s,G18SPAN);
    }
    pthread_mutex_unlock(&g18mu);
}
static void *VKAPI_PTR g18resize(void *u,void *p,size_t n,size_t a,VkSystemAllocationScope scope){
    if(!n){g18free(u,p);return NULL;}
    void *q=g18alloc(u,n,a,scope);
    if(q&&p){size_t old=((g18hdr*)p-1)->size;memcpy(q,p,n<old?n:old);g18free(u,p);}
    return q;
}
static const VkAllocationCallbacks g18cb={.pfnAllocation=g18alloc,.pfnReallocation=g18resize,.pfnFree=g18free};
