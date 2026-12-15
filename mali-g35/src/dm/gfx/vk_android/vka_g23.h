#ifndef VKA_G23_H
#define VKA_G23_H
#include <stdint.h>
static inline unsigned g23age(unsigned base,int pct,unsigned uses){
    if(!base || pct>=90 || uses<4)return base;
    return base+(uses>=24?base:base/2);
}
static inline int g23room(uint64_t mb,uint64_t min_mb,uint64_t elapsed){
    return mb>=min_mb && mb>=2048 && elapsed<22000000000ULL;
}
static inline int g23keep(uint64_t avail,uint64_t age,uint64_t bytes,uint64_t *held,unsigned repeats){
    const uint64_t mb=1ULL<<20;
    if(avail<384*mb || !bytes)return 0;
    unsigned tier=avail<768*mb?0:avail<1280*mb?1:2;
    unsigned hot=repeats>=2;
    unsigned frames=hot?(tier==0?16:tier==1?40:72):(tier==0?8:tier==1?20:48);
    uint64_t cap=(tier==0?32:tier==1?64:96)*mb;
    if(!hot)cap=cap*3/4;
    if(age>=frames || bytes>(hot?8:2)*mb || *held>cap-bytes)return 0;
    *held+=bytes;return 1;
}
static inline float g23filter(float a,int mip,int cmp,int integer){
    return mip && !cmp && !integer && a>2.f ? 2.f:a;
}
#endif
