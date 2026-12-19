#include "m2c_prelude.h"

/* Search occupied slots backwards from the context's insertion cursor. */
void *find_context_resource_record(void *context, u32 key)
{
    u8 *header = (u8 *)context;
    s32 remaining = *(const volatile s16 *)(header + 2);
    s32 index;
    s32 cap;
    u32 address;
    cap = *(const volatile s16 *)(header + 4);
    index = *(const volatile s16 *)(header + 0x12);
    address = *(const volatile u32 *)(header + 0x24);
    if (remaining == 0) goto miss;
    {
        cap -= 1;
        index = cap & (index + (remaining + cap));
        address += (u32)index << 6;
search:
        {
            u32 candidate = *(const volatile u32 *)(address + 4u);
            --remaining;
            if (candidate == key) {
                goto found;
            }
            address -= 0x40u;
            --index;
            if (index >= 0) goto next;
            {
                index = cap;
                { u32 shift = (u32)cap << 6; address = *(const volatile u32 *)(header + 0x24) + shift; }
            }
            goto next;
        }
found:
        *(s16 *)(header + 0x16) = (s16)index;
        goto done;
next:
        if (remaining > 0) goto search;
    }
miss:
    address = 0;
done:
    return (void *)address;
}
