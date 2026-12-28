/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_23A890.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#include "m2c_prelude.h"
typedef struct ResourceHeader { u8 pad[0x10]; s32 count; } ResourceHeader;
typedef struct ResourceEntry { u8 pad[8]; s32 type; } ResourceEntry;
typedef struct MotSet {
    u8 *file;
    ResourceHeader *list;
    s32 f8,nA,nB,ready;
    u8 pad[8];
    void *models[64];
    void *descriptors[64];
} MotSet;
extern u8 *D_0046FE4C;
extern char D_0046AD08[];
extern void release_file_request(void *,s32);
extern void *get_resource_header_entry(ResourceHeader *,s32);
extern ResourceEntry *FUN_001a5130(ResourceHeader *,s32);
extern s32 strncmp_00127e88(const void *,const void *,s32);
extern void FUN_0020a100(void *);
extern void *initialize_resource_descriptor(void *,void *);
extern void dispatch_registered_resource_format(void *);
void FUN_00244f00(s32 idx,s32 bank) {
    MotSet *e;
    u8 *file;
    s32 n;
    ResourceHeader *sub;
    s32 i;
    ResourceEntry *ent;
    void *m;
    s32 j;
    ResourceEntry *ent2;
    void *m2;
    s32 k;
    ResourceEntry *ent3;
    void *m3;

    { s32 a2 = idx * 0x480; u32 offset; idx = (s32)(D_0046FE4C + a2); offset = bank * 0x220; e = (MotSet *)(offset + idx + 0x50); }
    file = e->file;
    if (file == 0) {
        return;
    }
    e->file = *(u8 **)(file + 0x40);
    e->list = *(ResourceHeader **)(*(u8 **)(file + 0x40) + 0x50);
    n = 0;
    dispatch_registered_resource_format(e->list);
    *(u8 **)(file + 0x40) = 0;
    release_file_request(file, 0);
    e->f8 = 0;

    sub = (ResourceHeader *)get_resource_header_entry(e->list, 0);
    dispatch_registered_resource_format(sub);
    for (i = 0; i < sub->count; i++) {
        ent = FUN_001a5130(sub, i);
        m = get_resource_header_entry(sub, i);
        if (ent->type >= 0) {
            dispatch_registered_resource_format(m);
        } else if (strncmp_00127e88(m, D_0046AD08, 4) == 0) {
            FUN_0020a100(m);
        }
        e->models[n] = m;
        if (ent->type == 1) {
            e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
        }
        n++;
    }
    e->nA = n;

    file = (u8 *)get_resource_header_entry(e->list, 1);
    dispatch_registered_resource_format((ResourceHeader *)file);
    for (j = 0; j < *(s32 *)(file + 0x10); j++) {
        ent2 = FUN_001a5130((ResourceHeader *)file, j);
        m2 = get_resource_header_entry((ResourceHeader *)file, j);
        if (ent2->type >= 0) {
            dispatch_registered_resource_format(m2);
        } else if (strncmp_00127e88(m2, D_0046AD08, 4) == 0) {
            FUN_0020a100(m2);
        }
        e->models[n] = m2;
        if (ent2->type == 1) {
            e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
        }
        n++;
    }
    e->nB = n;

    file = (u8 *)e->list;
    for (k = 2; k < *(s32 *)(file + 0x10); k++) {
        ent3 = FUN_001a5130((ResourceHeader *)file, k);
        m3 = get_resource_header_entry((ResourceHeader *)file, k);
        if (ent3->type >= 0) {
            dispatch_registered_resource_format(m3);
        } else if (strncmp_00127e88(m3, D_0046AD08, 4) == 0) {
            FUN_0020a100(m3);
        }
        e->models[n] = m3;
        if (ent3->type == 1) {
            e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
        }
        n++;
    }
    e->ready = 1;
}
