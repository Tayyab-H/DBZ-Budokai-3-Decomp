#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s16, void *, void *);
s32 sceSifCheckStatRpc();
extern void *D_00470320;
extern s32 D_00470328;
extern s32 D_0047032C;
extern s32 D_00470330;
extern s32 D_00470334;
extern s32 D_00470338;
extern s32 D_00470348;
extern s32 D_0047034C;
typedef struct { s32 x, y, z, w; } Reply;
extern volatile Reply D_0047E2C0[];
extern M2C_UNK D_0047E3C0[];
extern s32 D_0047E410[];
extern s32 D_0047E414[];
extern s32 D_0047E418[];
extern s32 D_0047E41C[];
extern s32 D_0047E420[];
extern s32 D_0047E424[];
typedef struct { f32 x, y; } Pair;
extern Pair D_0047E428[];

s32 FUN_001439c0(u8 *arg0)
{
    volatile s32 *reply;
    if (D_00470328 != 0)
        return -2;
    do {} while (sceSifCheckStatRpc(D_0047E3C0) != 0);
    memcpy_00125740(D_00470320, arg0, 0x10);
    if (sceSifCallRpc(D_0047E3C0, 0x17, 0, D_00470320, 0x10, (void *)D_0047E2C0, 0x10, 0, 0) < 0)
        return -1;
    if (D_0047E2C0[0].x == -1)
        return -2;
    reply = (volatile s32 *)D_0047E2C0;
    *(s32 *)(arg0 + 0x14) = reply[0];
    D_00470348 = reply[1];
    D_0047034C = reply[2];
    *D_0047E410 = *(s32 *)(arg0 + 0);
    *D_0047E414 = *(s32 *)(arg0 + 4);
    *D_0047E418 = *(s32 *)(arg0 + 8);
    *D_0047E41C = *(s32 *)(arg0 + 0xC);
    *D_0047E420 = *(s32 *)(arg0 + 0x10);
    *D_0047E424 = *(s32 *)(arg0 + 0x14);
    *D_0047E428 = *(Pair *)(arg0 + 0x18);
    D_00470328 = 3;
    D_0047032C = 0;
    D_00470334 = *(s32 *)(arg0 + 0xC);
    D_00470338 = *(s32 *)(arg0 + 0x14);
    D_00470330 = *(s32 *)(arg0 + 4);
    return 0;
}
