#include "m2c_prelude.h"

typedef struct CharacterActionMetadata {
    u64 flags;
    u8 pad08[5];
    u8 limit;
    u8 pad0e[6];
    u8 group;
    u8 pad15[0x13];
} CharacterActionMetadata;

extern const CharacterActionMetadata D_004E0660[];
extern const char D_0046B440[];
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern u32 advance_pseudorandom_state(s32);

s32 FUN_0026de30(s32 group, u64 mask, const u8 *available)
{
    s32 preferred_count, fallback_count;
    s32 *preferred, *fallback;
    s32 *weights;
    s32 roll, result;
    s32 i;
    s32 *first, *second;
    const CharacterActionMetadata *entry;
    preferred = (s32 *)allocate_pool_block(0x94C, 0, D_0046B440, 0x1F4);
    fallback = (s32 *)allocate_pool_block(0x94C, 0, D_0046B440, 0x1F5);
    entry = D_004E0660;
    first = preferred;
    second = fallback;
    preferred_count = 0;
    fallback_count = 0;
    i = 0;
    do {
        *first = 0;
        *second = 0;
        if (entry->group == group) {
            u64 flags = entry->flags;
            if (!flags || (flags & mask)) {
                if (flags) {
                    *second = 1;
                    fallback_count++;
                }
                if (available[0] < entry->limit) {
                    *first = 1;
                    preferred_count++;
                }
            }
        }
        ++i;
        ++entry;
        ++available;
        ++first;
        ++second;
    } while (i < 0x253);
    if (preferred_count) {
        roll = advance_pseudorandom_state(0x20) % (u32)preferred_count;
        weights = preferred;
    } else if (fallback_count) {
        roll = advance_pseudorandom_state(0x20) % (u32)fallback_count;
        weights = fallback;
    } else {
        release_pool_block(fallback);
        release_pool_block(preferred);
        return 0;
    }
    result = -1;
    while (roll >= 0) {
        s32 weight = *weights;
        ++result;
        roll -= weight;
        ++weights;
    }
    release_pool_block(fallback);
    release_pool_block(preferred);
    return result;
}
