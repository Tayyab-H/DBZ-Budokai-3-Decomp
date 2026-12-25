#include "m2c_prelude.h"

typedef struct Root Root;
extern void FUN_00208f70(Root *);
extern void FUN_002433f0(s32);
extern void FUN_002bf3b0(void);
extern void *D_0046FE44;
extern u8 D_004502F0[], D_00450470[];
extern f32 D_00450AF0[][4];

void FUN_00240a90(s32 index)
{
    u8 *const state = (u8 *)D_0046FE44 + (u32)index * 128;
    const u8 *const entries_a = D_004502F0 + (u32)index * 192;
    const u8 *const entries_b = D_00450470 + (u32)index * 192;
    s32 selector_a = *(s8 *)(state + 0x3B);
    u8 *object_a;
    u8 *object_b;
    const f32 *params_a;
    const f32 *params_b;
    s16 mode;

    if (selector_a == -1) {
        return;
    }

    object_a = *(u8 *const *)(entries_a + 0x24);
    object_b = *(u8 *const *)(entries_b + 0x24);
    params_a = D_00450AF0[selector_a];
    params_b = D_00450AF0[*(s8 *)(state + 0x3C)];

    *(f32 *)(object_a + 0x8C) = params_a[0];
    *(f32 *)(object_a + 0x9C) = params_a[1];
    *(f32 *)(object_a + 0xAC) = params_a[2];
    *(f32 *)(object_a + 0xBC) = params_a[3];

    *(f32 *)(object_b + 0x8C) = params_b[0];
    *(f32 *)(object_b + 0x9C) = params_b[1];
    *(f32 *)(object_b + 0xAC) = params_b[2];
    *(f32 *)(object_b + 0xBC) = params_b[3];

    mode = *(s16 *)((u8 *)D_0046FE44 + 0x100);
    switch (mode) {
    case 0:
        FUN_002433f0(index);
        break;
    case 1:
        FUN_002bf3b0();
        break;
    }

    *(f32 *)(object_a + 0x8C) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_a + 0x9C) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_a + 0xAC) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_a + 0xBC) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_b + 0x8C) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_b + 0x9C) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_b + 0xAC) *= *(f32 *)(state + 0x28);
    *(f32 *)(object_b + 0xBC) *= *(f32 *)(state + 0x28);

    FUN_00208f70(*(Root **)(state + 0x40));
    FUN_00208f70(*(Root **)(state + 0x44));
}
