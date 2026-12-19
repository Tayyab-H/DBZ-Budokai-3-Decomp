#include "m2c_prelude.h"

void FUN_0027e7e0(void);
void FUN_0028df20(void);
void FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 FUN_002c0630(s32, s32, s32);
u8 *allocate_pool_block(s32, s32, void *, s32);
void *memset_001258f8(void *, s32, s32);
u8 *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
void set_global_flag_004705F8(void);
extern void FUN_002c19f0(void);
extern void FUN_002c3d20(void);
extern u8 D_0046EF30[];
extern u8 D_0046EF40[];
extern u8 D_0046EF50[];
extern u8 D_00470120;
extern u8 *D_00470914;
extern u8 D_00470918;
extern s8 D_004B4BE4[];

void FUN_002c4010(void)
{
    u8 *t;
    u8 *p;
    u8 *g = D_00470914;
    *(u8 **)(g + 8) = t = register_tcb(FUN_002c3d20, 0, 0x1001, 8, 2, D_0046EF30);
    *(u8 **)(t + 0x30) = p = allocate_pool_block(0xD0, 0, D_0046EF40, 0xD9);
    memset_001258f8(p, 0, 0xD0);
    *(s32 *)(p + 0x9C) = FUN_002c0630(0x10814, 0x2000, 0);
    *(u8 **)(p + 0xA4) = register_tcb(FUN_002c19f0, 0, 0x3FFF, 8, 2, D_0046EF50);
    *(s8 *)(p + 0xAF) = 0;
    *(s8 *)(p + 0xAD) = *D_004B4BE4;
    *(u8 *)(p + 0xAB) = D_00470918;
    *(u8 *)(p + 0xAC) = D_00470120 - 1;
    *(s8 *)(p + 0xCC) = 0;
    set_global_flag_004705F8();
    FUN_0028df20();
    FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
    FUN_0027e7e0();
}
