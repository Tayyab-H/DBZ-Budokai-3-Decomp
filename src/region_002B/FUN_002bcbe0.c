#include "m2c_prelude.h"

typedef struct {
    u64 words[2];
} Block16;

s32 FUN_0022bf80(s32);
void FUN_002b5fd0(u64, u8);
void FUN_0028ee90(void *, void *, void *, void *, Block16 *, s32, s32, s32);
extern Block16 D_00455D90;
extern u8 *D_00470910;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];
extern void FUN_002bcae0();

void FUN_002bcbe0(u8 *arg0)
{
    Block16 sp20;
    u8 *var_v1;
    u16 temp_a0;
    sp20 = D_00455D90;
    if (FUN_0022bf80(*(s32 *)(D_00470910 + 0x1D4)) == 0xFF) {
        temp_a0 = *(u16 *)(D_00492FCE + *D_004B4B63 * 0xB8);
        if (temp_a0 & 1) {
            FUN_002b5fd0(0x0020000000000000ULL, (1 << *D_004B4B63) & 0xFF);
            return;
        }
        if (temp_a0 & 0x5000) {
            FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C,
                D_00470910 + 0x158, D_00470910 + 0x168,
                &sp20, *(s32 *)(D_00470910 + 0x274),
                *(s32 *)(D_00470910 + 0x278), 0x600000);
            var_v1 = (u8 *)FUN_002bcae0;
            if (FUN_002bcae0 == (u8 *)0) {
                var_v1 = (u8 *)0;
            }
            *(u8 **)(arg0 + 0x1C) = var_v1;
        }
    }
}
