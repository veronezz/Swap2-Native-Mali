#ifndef VKA_PROBE28_H
#define VKA_PROBE28_H
#include <stdint.h>
// Only reached after the normal synchronous lookup policy has tripped.
// All accesses serialized by gate28. No sleep on the rendering thread.
typedef struct { uint64_t next, spent; unsigned attempts, busy, misses; } probe28_state;
static inline int probe28_begin(probe28_state *s, uint64_t now) {
    if(s->busy || s->attempts>=32 || s->spent>=200000000ULL || now<s->next) return 0;
    ++s->attempts;
    s->busy=1;
    return 1;
}
static inline void probe28_end(probe28_state *s,uint64_t now,uint64_t cost,int hit) {
    int extra=s->busy;
    s->busy=0;
    if(extra) s->spent+=cost;
    if(cost>=250000000ULL || (extra && cost>=100000000ULL)) s->attempts=32;
    if(hit) { s->misses=0; s->next=now; return; }
    if(s->misses<4) ++s->misses;
    s->next=now+(2000000000ULL<<(s->misses-1));
}
#endif
