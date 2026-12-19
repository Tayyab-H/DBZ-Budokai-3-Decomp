#include "m2c_prelude.h"
extern void *register_tcb(void *, s32, s32, s32, s32, void *);
extern s8 D_004703F4;
extern void *D_00470570;
extern u8 D_0046B0A0[];
extern void FUN_0025dca0();
s32 FUN_0025ddd0(void *arg0, void *arg1)
{
    s32 *args = *(s32 **)((u8 *)arg1 + 0x2C);
    s32 x = args[5];
    s32 z = args[4];
    s32 w = args[3];
    s32 y = args[2];
    s32 flag = args[0];
    void *tcb;
    u8 *data;
    f32 value;
    tcb = register_tcb(&FUN_0025dca0, 0, args[1], 0x400, 0x800002, D_0046B0A0);
    data = (u8 *)tcb + 0x30;
    *(s32 *)data = x;
    if (D_00470570 != 0) {
        value = *(f32 *)((u8 *)D_00470570 + 0x88F0);
    } else {
        value = (D_004703F4 != 3) ? 1.0f : 1.2f;
    }
    *(f32 *)(data + 4) = -value;
    *(f32 *)(data + 8) = (f32)y;
    *(s32 *)(data + 0x10) = z;
    *(s32 *)(data + 0x14) = w;
    if (flag != 1) flag = 0;
    *(s32 *)(data + 0x18) = flag;
    return 1;
}
