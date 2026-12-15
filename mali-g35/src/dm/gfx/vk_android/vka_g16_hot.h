// Access under texture lock. A collision just loses a ranking hint.
typedef struct { uint64_t key,frame; unsigned repeats; } g16_slot;
static inline void g16_mark(g16_slot *s,uint64_t k,uint64_t f){
    g16_slot *slot=&s[k&4095];
    unsigned r=slot->key==k && f-slot->frame<=240 ? slot->repeats:0;
    *slot=(g16_slot){k,f,r<255?r+1:r};
}
static inline int g16_recent(const g16_slot *s,uint64_t k,uint64_t f){
    return k && s[k&4095].key==k && f-s[k&4095].frame<=240;
}
