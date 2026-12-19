#include "m2c_prelude.h"

u32 advance_pseudorandom_state(s32);
extern s8 D_004E6560[];
extern s8 D_004E77C4[];
extern s8 D_00511450[];

s32 FUN_002a1b30(void)
{
    s32 choices[7];
    s8 *base = D_004E6560;
    u32 count = 0;
    s32 i = 0;
    s32 *next = choices;
    s32 offset = *D_00511450 * 0x1210;
    s32 bits = D_004E77C4[offset] & 0x7F;
    u32 pick;
    do {
        if (!(bits & (1 << i))) {
            *next = i;
            count++;
            next++;
        }
        i++;
    } while (i < 7);
    pick = advance_pseudorandom_state(3) % count;
    base[offset + 0x1264] |= (s8)(1 << choices[pick]);
    return choices[pick];
}
