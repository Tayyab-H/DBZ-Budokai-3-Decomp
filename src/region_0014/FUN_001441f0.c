#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifCheckStatRpc(void *);
extern s32 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_001441f0(s32 *arg0, f32 fparg0, f32 fparg1, f32 fparg2)
{
    s32 *p;
    while (sceSifCheckStatRpc(D_0047E3C0) != 0) {}
    p = D_00470320;
    p[0] = arg0[0];
    p[1] = arg0[1];
    p[2] = arg0[2];
    p[3] = arg0[3];
    p[4] = (s32)(127.0f * fparg0);
    p[5] = (s32)(63.0f * fparg1) + 0x40;
    if (fparg2 <= 0.0f) {
        p[6] = -1;
    } else {
        p[6] = (s32)((4096.0f * fparg2) / 48000.0f);
    }
    if (sceSifCallRpc(D_0047E3C0, 0xF, 3, D_00470320, 0x20, 0, 0, 0, 0) < 0) {
        return -1;
    }
    return 0;
}
