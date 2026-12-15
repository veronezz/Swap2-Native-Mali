// Linux memory hints for the CPU copy of a tracked texture. Never drop its contents.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <sys/mman.h>
#ifndef MADV_PAGEOUT
#define MADV_PAGEOUT 21
#endif
#ifndef MADV_COLD
#define MADV_COLD 20
#endif
static inline int mg_range(uintptr_t base,size_t len,size_t page,uintptr_t *lo,uintptr_t *hi){
    if(!base || !page || (page&(page-1)) || len<262144 || len>UINTPTR_MAX-base || page-1>UINTPTR_MAX-base)return 0;
    *lo=(base+page-1)&~(page-1);
    *hi=(base+len)&~(page-1);
    return *hi>*lo;
}
typedef int (*mg_advice)(void*,size_t,int);
static inline int mg_apply(void *p,size_t bytes,int mode,mg_advice advise){
    if(mode!=1 && mode!=2)return 0;
    if(mode==1){
        if(!advise(p,bytes,MADV_PAGEOUT))return 1;
        if(errno!=EINVAL && errno!=ENOSYS)return -errno;
    }
    if(!advise(p,bytes,MADV_COLD))return 2;
    return -errno;
}
