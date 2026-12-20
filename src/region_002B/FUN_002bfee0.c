/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/str_status.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
#endif
#ifndef MENU_MN_TOURMODE_H
#define MENU_MN_TOURMODE_H
#endif
#ifndef STORY_STR_STATUS_H
#define STORY_STR_STATUS_H
#endif
extern s32 *D_0046FE44;
extern s32 *D_0047011C;
extern s32 queue_file_read_by_id(s32, s32, s32);
s32 func_002BECB0(s32 a0, s32 a1);
extern s32 func_002BECB0(s32, s32);
s32 FUN_002bfee0(s32 a0, s32 a1, s32 a2) {
    s32 r;
    *(s16 *)((char *)D_0046FE44 + 0x100) = 1;
    switch (a2) {
    case 1:
        if (D_0047011C[0x1C4 / 4] != 1 || D_0047011C[0x1D0 / 4] != 2) {
            func_002BECB0(a0, a1);
            D_0047011C[0x2D4 / 4] = queue_file_read_by_id(0xE82, 0, 1);
            r = D_0047011C[0x2D4 / 4];
            D_0047011C[0x1C4 / 4] = 0;
        }
        D_0047011C[0x1D0 / 4] = 1;
        break;
    case 2:
        func_002BECB0(a0, a1);
        D_0047011C[0x2D4 / 4] = queue_file_read_by_id(0xE82, 0, 1);
        r = D_0047011C[0x2D4 / 4];
        D_0047011C[0x1D0 / 4] = 2;
        D_0047011C[0x1C4 / 4] = 0;
        break;
    default:
        return 0;
    }
    return r;
}
