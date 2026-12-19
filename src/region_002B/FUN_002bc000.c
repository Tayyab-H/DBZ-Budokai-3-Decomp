#include "m2c_prelude.h"

typedef struct { u32 x[4]; } Block16;
s32 FUN_0022bf80(s32);
void FUN_0028ee90(void *, void *, void *, void *, Block16 *, s32, s32, s32);
extern Block16 D_00455E00;
extern u8 *D_00470910;
extern void FUN_002bbcb0();

void FUN_002bc000(u8 *arg0)
{
    Block16 sp20;
    u8 *var_v1;
    sp20 = D_00455E00;
    if (FUN_0022bf80(*(s32 *)(D_00470910 + 0x1C0)) == 0xFF) {
        FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C,
                    D_00470910 + 0x158, D_00470910 + 0x168,
                    &sp20, *(s32 *)(D_00470910 + 0x274),
                    *(s32 *)(D_00470910 + 0x278), 0x600000);
        *(s32 *)(D_00470910 + 0x40C) = 0;
        if ((u8 *)FUN_002bbcb0 == (u8 *)0) {
            var_v1 = (u8 *)0;
        } else {
            var_v1 = (u8 *)FUN_002bbcb0;
        }
        *(u8 **)(arg0 + 0x1C) = var_v1;
    }
}
