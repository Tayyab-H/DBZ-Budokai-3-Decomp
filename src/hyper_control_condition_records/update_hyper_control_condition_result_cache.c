typedef struct CacheEntry {
    unsigned char pad[8];
    int key;
    unsigned int value;
    unsigned char rest[0x40];
} CacheEntry;
extern unsigned char *D_004708A4;

static inline CacheEntry *find_entry(unsigned char *base, int key)
{
    CacheEntry *entry = (CacheEntry *)(base + 0x430);
    int i;
    for (i = 0; i < 72; i++, entry++) {
        if (entry->key == key) return entry;
    }
    return 0;
}
void update_hyper_control_condition_result_cache(int key, unsigned int value)
{
    unsigned char *base = D_004708A4;
    CacheEntry *entry;
    if (base != 0 && key != -1) {
        entry = find_entry(base, key);
        if (entry != 0) entry->value = value;
    }
}
