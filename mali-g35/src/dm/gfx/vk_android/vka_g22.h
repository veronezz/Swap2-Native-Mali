// Only the optional full-pipeline lookup before a synchronous GPL build.
// Stop after a single expensive miss or a cumulative 12 ms of misses.
static inline int g22stop(unsigned long long miss_ns,unsigned long long total_ns) {
    return miss_ns>=5000000ULL || total_ns>=12000000ULL;
}
