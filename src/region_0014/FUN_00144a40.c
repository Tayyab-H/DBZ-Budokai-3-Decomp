#include "m2c_prelude.h"

s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_00144a40(s32 arg0, s32 arg1, f32 fparg0)
{
    u16 value;
    s8 *dst;
    do {
    } while (sceSifCheckStatRpc(D_0047E3C0) != 0);
    switch (arg1) {
    case 0:
        value = (u32)(256.0f * fparg0);
        break;
    default:
        break;
    }
    dst = (s8 *)D_00470320;
    *(s32 *)(dst + 0) = arg0;
    *(s32 *)(dst + 4) = arg1;
    *(s32 *)(dst + 8) = value;
    if (sceSifCallRpc(D_0047E3C0, 31, 3, D_00470320, 0x10, 0, 0, 0, 0) < 0) {
        return -1;
    }
    return 0;
}
