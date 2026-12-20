/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_1CBD90.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Big { char pad[0x8934]; void *tbl[2]; } Big;
extern Big *D_00470570;
typedef struct Arg { char pad[0x2c]; int *p; } Arg;
int FUN_001ce340(void *unused, Arg *a) {
    int *p = a->p;
    s8 *f = (s8 *)((char *)D_00470570->tbl[p[2]] + p[1] * 0x680 + 0xCBE);
    *f = p[0] ? 0 : 1;
    return 1;
}
