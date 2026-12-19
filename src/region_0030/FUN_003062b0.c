#include "m2c_prelude.h"
void FUN_00133b50(s32, s32, s32);
void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_003053d0(void *, s32, s32, s32);
void FUN_00305680(void);
void retire_tcb_record(s32);
extern u8 *D_0047097C;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
void FUN_003062b0(s32 arg0)
{
    f32 vec[4];
    u32 flags;
    flags = *(u16 *)(D_00492FCE + D_004B4B63[0] * 0xB8);
    FUN_00133b50(0, 10000, D_004B4B63[0]);
    vec[0] = 320.0f;
    vec[1] = 360.0f;
    vec[2] = 10.0f;
    vec[3] = 1.0f;
    FUN_003053d0(vec, *(s32 *)(D_0047097C + 0xF4), 0, 0x600000);
    FUN_00305680();
    if (flags & 0x4000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f)) {
            FUN_00143d60(0, 0, 3, 0);
        }
        retire_tcb_record(arg0);
    }
}
