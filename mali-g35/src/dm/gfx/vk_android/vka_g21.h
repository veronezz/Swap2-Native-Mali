// Mali G21 policies. These hints never remove a shader from a draw.
#ifndef VKA_G21_H
#define VKA_G21_H
#include <stdint.h>
#include <string.h>
static const uint64_t g21pairs[5][2]={
 {0x4c7ab4d49b01ce35ULL,0x183428b7ad33a3e4ULL},
 {0x43a50e8e763810eeULL,0xfa998d0ed212944aULL},
 {0x6ffdf4c2049a750bULL,0xa09c73086ffd6a95ULL},
 {0xcf2c4d976f81f001ULL,0xf7ee79f32f12eb69ULL},
 {0x17f87e72538228f4ULL,0x7df50f111414b801ULL}
};
static inline int g21slow(uint64_t v,uint64_t f){
    for(unsigned i=0;i<5;i++)if(v==g21pairs[i][0]&&f==g21pairs[i][1])return 1;
    return 0;
}
// Keep a bounded subset of *otherwise evictable* re-created textures for
// a few more frames. Do not claim memory when available RAM is unknown.
static inline int g21keep(uint64_t avail,uint64_t age,uint64_t bytes,uint64_t *held){
    const uint64_t mb=1ULL<<20;
    if(avail<384*mb || !bytes || bytes>2*mb)return 0;
    unsigned frames=avail<768*mb?8:avail<1280*mb?20:48;
    uint64_t limit=(avail<768*mb?32:avail<1280*mb?64:96)*mb;
    if(age>=frames || *held>limit-bytes)return 0;
    *held+=bytes;return 1;
}
static inline unsigned g21age(int pct){
    return pct>=92?90:pct>=85?180:pct>=75?360:0;
}
static inline int g21cold(uint64_t frame,uint64_t last,unsigned age,int live,int busy,int retired){
    return live && !busy && !retired && age && last && frame>last && frame-last>=age;
}
#endif
