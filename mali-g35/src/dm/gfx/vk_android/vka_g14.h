// G14: policy helpers. No Vulkan state or guest data is changed here.
#ifndef VKA_G14_H
#define VKA_G14_H
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#define G14_MIB (1ull << 20)
#define G14_MAP_SLOTS 128u
// Exact range key, not just starting address; collisions are ordinary misses.
static inline unsigned g14_map_slot(uintptr_t lo, uintptr_t hi) {
    uint64_t x = ((uint64_t)lo >> 12) ^ (((uint64_t)hi >> 12) * 0x9e3779b97f4a7c15ull);
    x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33;
    return (unsigned)x & (G14_MAP_SLOTS - 1);
}
static inline int g14_map_valid(const _Atomic uint64_t *b, uintptr_t base, uintptr_t end,
                                unsigned shift, uintptr_t lo, uintptr_t hi, uint64_t gen) {
    if (!b || !gen || lo < base || hi > end || lo >= hi) return 0;
    size_t first = (lo-base) >> shift, last = (hi-1-base) >> shift;
    for (size_t i=first; i<=last; ++i)
        if (atomic_load_explicit(&b[i], memory_order_acquire) >= gen) return 0;
    return 1;
}
// 0 = normal; 1 = short RAM, keep a bounded recent working set; 2 = emergency.
// Unknown available RAM never relaxes an existing pressure rule.
static inline int g14_tex_tier(uint64_t avail, int short_ram, int heap_over,
                               double psi, int emergency_mb) {
    if (emergency_mb < 256) emergency_mb=256;
    if (emergency_mb > 2048) emergency_mb=2048;
    if (heap_over || (avail && avail < (uint64_t)emergency_mb*G14_MIB) || psi >= 15.0) return 2;
    if (short_ram) return avail ? 1 : 2;
    return 0;
}
static inline uint64_t g14_tex_age(uint64_t original, int tier, int moderate_frames) {
    if (tier == 2) return 2;
    if (tier != 1) return original;
    if (moderate_frames < 2) moderate_frames=2;
    if (moderate_frames > 60) moderate_frames=60;
    // Do not carry a 120/300-frame retention into moderate pressure.
    return (uint64_t)moderate_frames;
}
#endif
