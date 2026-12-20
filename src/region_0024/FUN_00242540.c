/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_23A890.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
s32 func_001A50F0(s32, s32);
void release_file_request(s32, s32);
extern u8 *D_0046FE48;
extern u8 D_0046ACB8[];
void FUN_00242540(s32);
s32 FUN_001a5130(s32, s32);
s32 func_00127E88(void *, void *, s32);
void func_0020A100(void *);
s32 initialize_resource_descriptor(s32, s32);
void dispatch_registered_resource_format(s32);
typedef struct MotSet {
    u8 *file;
    u8 *list;
    s32 f8;
    s32 nA;
    s32 nB;
    s32 mdl[48];
    s32 obj[52];
} MotSet;
void FUN_00242540(s32 idx) {
    MotSet *e;
    u8 *file;
    s32 n;
    u8 *sub;
    s32 i;
    u8 *ent;
    s32 m;
    s32 j;
    u8 *ent2;
    s32 m2;
    s32 k;

    e = (MotSet *)(D_0046FE48 + idx * sizeof(MotSet));
    file = e->file;
    if (file == 0) {
        return;
    }
    e->file = *(u8 **)(file + 0x40);
    e->list = *(u8 **)(*(u8 **)(file + 0x40) + 0x50);
    n = 0;
    dispatch_registered_resource_format((s32)e->list);
    *(s32 *)(file + 0x40) = 0;
    release_file_request((s32)file, 0);
    e->f8 = 0;

    sub = (u8 *)func_001A50F0((s32)e->list, 0);
    dispatch_registered_resource_format((s32)sub);
    for (i = 0; i < *(s32 *)(sub + 0x10); i++) {
        ent = (u8 *)FUN_001a5130((s32)sub, i);
        m = func_001A50F0((s32)sub, i);
        if (*(s32 *)(ent + 8) >= 0) {
            dispatch_registered_resource_format(m);
        } else if (func_00127E88((void *)m, D_0046ACB8, 4) == 0) {
            func_0020A100((void *)m);
        }
        e->mdl[n] = m;
        if (*(s32 *)(ent + 8) == 1) {
            e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
        }
        n++;
    }
    e->nA = n;

    file = (u8 *)func_001A50F0((s32)e->list, 1);
    dispatch_registered_resource_format((s32)file);
    for (j = 0; j < *(s32 *)(file + 0x10); j++) {
        ent2 = (u8 *)FUN_001a5130((s32)file, j);
        m2 = func_001A50F0((s32)file, j);
        if (*(s32 *)(ent2 + 8) >= 0) {
            dispatch_registered_resource_format(m2);
        } else if (func_00127E88((void *)m2, D_0046ACB8, 4) == 0) {
            func_0020A100((void *)m2);
        }
        e->mdl[n] = m2;
        if (*(s32 *)(ent2 + 8) == 1) {
            e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
        }
        n++;
    }
    e->nB = n;

    file = e->list;
    for (k = 2; k < *(s32 *)(file + 0x10); k++) {
        ent2 = (u8 *)FUN_001a5130((s32)file, k);
        m2 = func_001A50F0((s32)file, k);
        if (*(s32 *)(ent2 + 8) >= 0) {
            dispatch_registered_resource_format(m2);
        } else if (func_00127E88((void *)m2, D_0046ACB8, 4) == 0) {
            func_0020A100((void *)m2);
        }
        e->mdl[n] = m2;
        if (*(s32 *)(ent2 + 8) == 1) {
            e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
        }
        n++;
    }
}
