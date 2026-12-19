#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, s32, s32, s32, s32);
s32 sceSifCheckStatRpc(void *);
extern void *D_00470320;
extern s8 D_0047E3C0[64];

s32 FUN_001444e0(void *arg0, s32 arg1, f32 fparg0)
{
    s8 *dst;
    do {
    } while (sceSifCheckStatRpc(D_0047E3C0) != 0);
    dst = (s8 *)D_00470320;
    *(s32 *)(dst + 0x00) = *(s32 *)((s8 *)arg0 + 0x00);
    *(s32 *)(dst + 0x04) = *(s32 *)((s8 *)arg0 + 0x04);
    *(s32 *)(dst + 0x08) = *(s32 *)((s8 *)arg0 + 0x08);
    *(s32 *)(dst + 0x0C) = *(s32 *)((s8 *)arg0 + 0x0C);
    *(s32 *)(dst + 0x10) = arg1;
    *(s32 *)(dst + 0x14) = (s32)(128.0f * fparg0);
    return -(sceSifCallRpc(D_0047E3C0, 0x23, 3, D_00470320, 0x20, 0, 0, 0, 0) < 0);
}
