#ifndef VKA_G15_SCALE_H
#define VKA_G15_SCALE_H
#include <stdint.h>
/* Experimental physical downscale of the one observed GPU-only D16 atlas.
 * Keep guest layout, storage and dimensions intact. No other resource qualifies. */
static inline unsigned g15_size(int value, unsigned vendor, int mode, int cap,
    unsigned target, unsigned fmt, unsigned flags, unsigned samples,
    unsigned w, unsigned h, unsigned depth, unsigned levels, unsigned stride,
    unsigned layers, uint64_t bytes, unsigned poolflags, int sparse) {
    if ((value!=1024 && value!=2048 && value!=4096) || vendor!=0x13b5 || mode!=4 || cap<128 || cap>4096 ||
        target!=1 || fmt!=0x32 || flags!=0x8 || samples>1 || w!=12288 || h!=12288 || depth!=1 || levels!=1 || stride || layers!=1 ||
        bytes!=0x12000000ull || poolflags!=0xa1 || sparse) return 0;
    return (unsigned)value;
}
/* Map a guest interval onto the smaller attachment, rounding outward. Clip in
 * guest coordinates first; empty and negative rectangles stay empty. */
static inline int g15_interval(int32_t start, int32_t length, unsigned logical, unsigned physical, uint32_t *lo, uint32_t *len) {
    *lo=*len=0;
    if (length<=0 || !logical || !physical) return 0;
    int64_t a=start,b=(int64_t)start+length;
    if(a<0) a=0;
    if(b>(int64_t)logical) b=logical;
    if(a>=b) return 0;
    uint64_t x=(uint64_t)a*physical/logical, y=((uint64_t)b*physical+logical-1)/logical;
    *lo=(uint32_t)x; *len=(uint32_t)(y-x); return 1;
}
#endif
