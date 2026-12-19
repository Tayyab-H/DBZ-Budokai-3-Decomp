#include "m2c_prelude.h"
#include <stdint.h>

extern u8 D_004502F0[], D_00450470[], D_004505F0[], D_00450770[];

/* Retail callers pass a literal bank in [0, 3]. */
void *FUN_00240f40(u32 slot, s32 bank)
{
    void *address;
    switch (bank) {
    case 0: address = (void *)((uintptr_t)D_004502F0 + ((slot * 3u) << 6)); break;
    case 1: address = (void *)((uintptr_t)D_00450470 + ((slot * 3u) << 6)); break;
    case 2: address = (void *)((uintptr_t)D_004505F0 + ((slot * 3u) << 6)); break;
    case 3: address = (void *)((uintptr_t)D_00450770 + ((slot * 3u) << 6));
    }
    return address;
}
