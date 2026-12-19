#include "m2c_prelude.h"
extern u8 *volatile D_004702B8, *volatile D_004702BC, *volatile D_004702CC;
extern s32 D_004702D0, D_004702D8, D_004702DC;
u8 *malloc_00124b70(s32);
void initialize_pool_boundaries(u8 *);

void initialize_main_memory_pool(s32 size)
{
    u32 address;
    u8 *limit;
    s32 adjustment;
    D_004702CC = malloc_00124b70(size);
    address = (u32)D_004702CC;
    if ((address & 0x3Fu) != 0) {
        adjustment = 0x40 - (address & 0x3Fu);
        address += (u32)adjustment;
        size -= adjustment;
    }
    address += 0x20u;
    size -= 0x40;
    D_004702B8 = (u8 *)address;
    if ((size & 0x3F) != 0)
        size -= size & 0x3F;

    {
        const u32 footer_base = (u32)D_004702B8 + 0x20u;
        limit = (u8 *)(footer_base + (u32)size);
        limit -= 0x40;
    }
    size -= 0x40;
    D_004702BC = limit;
    D_004702D0 = size;
    initialize_pool_boundaries(limit);
    D_004702DC = 0;
    D_004702D8 = 0;
}
