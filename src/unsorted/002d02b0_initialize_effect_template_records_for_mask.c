#include "m2c_prelude.h"

extern void *memcpy_00125740(void *, const void *, s32);
extern void *memset_001258f8(void *, s32, s32);
extern u32 D_00470924;
extern s32 D_00470928;
extern f32 D_00495700[16];
extern f32 D_00495740[16];
extern u8 D_00495800[0x100];
extern u8 D_005C2100[0x2000];
extern f32 D_005C4100[8];

static inline void fill_selected_effect_slots(void)
{
    s32 i;
    s32 offset;
    u8 *row;
    f32 *first;
    f32 *second;

    i = 0;
    offset = 0;
    row = D_00495800;
    first = D_00495700;
    second = D_00495740;
    do {
        if ((D_00470924 >> i) & 1u) {
            memcpy_00125740(offset + (D_005C2100 + (D_00470928 << 9)), D_005C4100, 0x20);
            memcpy_00125740(row, D_005C4100, 0x10);
            *first = D_005C4100[6];
            *second = D_005C4100[7];
        }
        i++;
        offset += 0x20;
        row += 0x10;
        first++;
        second++;
    } while (i < 16);
}

void initialize_effect_template_records_for_mask(u32 mask)
{
    s32 block;
    D_005C4100[0] = 1.0f;
    D_00470924 = mask;
    D_005C4100[1] = 1.0f;
    D_005C4100[2] = 1.0f;
    D_00470928 = 0;
    D_005C4100[3] = 1.0f;
    memset_001258f8(&D_005C4100[4], 0, 16);

    block = 0;
    do {
        D_00470928 = block;
        fill_selected_effect_slots();
        block++;
    } while (block < 16);
    D_00470928 = 0;
    fill_selected_effect_slots();
}
