/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/evt_scrp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
#endif
extern s32 *D_004708D0;
extern s8 D_004B4B63[];
extern s8 D_00511450[];
extern s32 func_002A1020(s32);
extern void func_002A0D50(s32);
void func_002A56A0(void);
extern void FUN_002b5330(s32, char *, s32, s32, s32);
extern void func_002B5030(s32, s32, s32);
extern void func_002B4E40(s32, void *, void *, s32);
extern void func_002A56A0(void);
extern char D_00511479[];
void FUN_002a5790(s32 *a0) {
    s32 *g = D_004708D0;
    void *f;
    if (func_002A1020(g[0xA0 / 4]) == 0) {
        FUN_002b5330(0x5000, D_00511479, 0, 0x601000, 0);
        func_002B5030(0, D_004B4B63[0], D_00511450[0]);
        if (*(s8 *)((char *)g + 0xC4) == 1) {
            func_002B4E40(0, (char *)g + 0xA4, (char *)g + 0xA8, 0);
        } else {
            func_002B4E40(0, (char *)g + 0xA4, 0, 0);
        }
        func_002A0D50(0);
        f = func_002A56A0;
        a0[0x1C / 4] = (s32)((f == 0) ? 0 : f);
    }
}
