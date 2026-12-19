#include "m2c_prelude.h"

typedef struct { s32 id; s32 threshold; s32 value; } Entry;
extern Entry D_004693C0[];

s32 is_character_animation_transition_eligible(u8 *arg0)
{
    s32 level = *(s32 *)(arg0 + 0xBA4);
    Entry *entry = D_004693C0;
    s32 id = *(s32 *)(arg0 + 0x1CFC);
    s32 value;
    s32 result;
    if (level < 0) entry = D_004693C0;
    goto test;
loop:
    if (id == value && level >= entry->threshold) {
        value = entry->value;
        goto done;
    }
    entry++;
test:
    value = entry->id;
    if (value != -1) goto loop;
    value = 0;
done:
    if ((value == 1) & -1) return 0;
    return 1;
}
