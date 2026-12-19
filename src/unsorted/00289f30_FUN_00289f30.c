#include "m2c_prelude.h"

extern s32 D_004704F8, D_00470558, D_0047084C, D_00470850;
extern u8 *D_0047054C, *D_004708A0;
extern u8 D_004B4B40[];
extern u64 D_004B4B48[];
extern u32 D_004B4B50[];
extern u8 D_004B4B64[], D_004B4B65[];
extern void (*D_00470894)(void);
typedef void (*TaskTick)(void *);
extern void FUN_0028ddf0(void *);
extern void FUN_00289e80(void);
extern void FUN_0028a9e0(void);
extern void FUN_00288870(s32);
extern s32 FUN_001ef510(void *, u32);
extern void FUN_001ef930(void *, void *);
extern void release_pool_block(void *);

void FUN_00289f30(u8 *task)
{
    TaskTick tick;
    switch (D_004704F8) {
    case 2:
        if (D_00470558 == 0xD680)
            goto accepted;
    case 3:
        FUN_00288870(9);
        tick = FUN_0028ddf0;
        *(TaskTick *)(task + 0x1C) = tick == 0 ? 0 : tick;
        D_00470894 = FUN_00289e80;
        if (D_0047054C != 0) {
            release_pool_block(D_0047054C);
            D_0047054C = 0;
        }
        return;
    default:
        return;
    }
accepted:
    D_004708A0 = D_0047054C;
    D_0047054C = 0;
    if (FUN_001ef510(D_004708A0, 0xD680) != 0) {
        FUN_00288870(9);
        tick = FUN_0028ddf0;
        *(TaskTick *)(task + 0x1C) = tick == 0 ? 0 : tick;
        D_00470894 = FUN_00289e80;
        release_pool_block(D_004708A0);
        D_004708A0 = 0;
        return;
    }
    D_004B4B48[0] = 1;
    D_004B4B50[0] = 1;
    FUN_001ef930(D_004B4B40, D_004708A0);
    release_pool_block(D_004708A0);
    D_004B4B65[0] = 0;
    D_004708A0 = 0;
    D_004B4B64[0] = (u8)D_0047084C;
    FUN_00288870(0xA);
    tick = FUN_0028ddf0;
    *(TaskTick *)(task + 0x1C) = tick == 0 ? 0 : tick;
    D_00470894 = FUN_0028a9e0;
    D_00470850 = 0x78;
}
