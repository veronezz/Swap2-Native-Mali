#ifndef VKA_G24_H
#define VKA_G24_H
#include <stdint.h>
// 3: bounded trimming between hard emergency and normal short-RAM policy.
static inline int g24pressure(int prev,int base,uint64_t bytes,double psi,int over){
    uint64_t mb=bytes>>20;
    if(over || psi>=10 || mb<576 || (prev==2 && mb<672))return 2;
    if(base==2 || (prev==3 && mb<864))return 3;
    return base;
}
static inline uint64_t g24budget(uint64_t avail){
    return (avail<(704ULL<<20)?96ULL:48ULL)<<20;
}
#endif
