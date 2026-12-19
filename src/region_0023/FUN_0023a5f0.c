#include "m2c_prelude.h"
u8 **FUN_00238610(s32);
void *memset_001258f8(void *, s32, u32);
u8 *register_tcb(void *, void *, s32, s32, s32, void *);
s32 sprintf_00127488(char *, void *, ...);
extern char D_0046ABE8[];
extern s32 D_0047072C;
extern s32 D_00470730;
extern u8 *D_0058BEB0[];
extern void *D_0044FBA0[];
extern void FUN_00238200();
extern void FUN_00238340();
extern void FUN_002383d0();
s32 FUN_0023a5f0(s32 arg0)
{
    char sp30[16];
    u8 **slot;
    u8 *p;
    u8 *obj;
    u8 **info;
    u8 *task;
    if (D_0047072C == 0) {
        obj = 0;
    } else if (arg0 < 0 || arg0 >= 30) {
        obj = 0;
    } else {
        slot = &D_0058BEB0[arg0];
        if (*slot != 0) {
            obj = 0;
        } else {
            obj = register_tcb(FUN_002383d0, FUN_00238340, 0x5410, 0x1000, 0x2000000, D_0044FBA0[arg0]);
            if (obj == 0) {
                obj = 0;
            } else {
                *slot = obj;
            }
        }
    }
    if (obj == 0) return 0;
    p = obj + 0x30;
    memset_001258f8(p, 0, 0x30);
    *(u8 ***)(p + 0x10) = FUN_00238610(arg0);
    info = *(u8 ***)(p + 0x10);
    if (info != 0) {
        *(f32 *)(p + 4) = (f32)*(s32 *)(*info + 0x1C);
    } else {
        *(f32 *)(p + 4) = 60.0f;
    }
    *(s32 *)(p + 0xC) = arg0;
    sprintf_00127488(sp30, D_0046ABE8, arg0);
    *(u8 **)(p + 0x14) = register_tcb(FUN_00238200, 0, 0x3A10, 0x1000, 0x2000008, sp30);
    task = *(u8 **)(p + 0x14);
    *(s32 *)(task + 0x30) = arg0;
    *(u8 ***)(task + 0x34) = *(u8 ***)(p + 0x10);
    if (D_00470730 == 1) {
        if (arg0 == 0x1B || arg0 == 0x1D) {
            *(s32 *)(p + 8) = 1;
            D_00470730 = 0;
        }
    }
    return 1;
}
