/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/skill_cmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
typedef struct SkObjC {
      f32 unk00;
      s16 unk04;
      s16 unk06;
      u8 *unk08;
      u8 *unk0C;
      u8 pad10[0x10];
      u8 unk20[0x10];
      u8 unk30[0x10];
      s32 unk40;
      void *unk44;
      void *unk48;
      void *unk4C;
      u8 pad50[0x04];
      void *unk54;
      void *unk58;
      void *unk5C;
} SkObjC;
extern void func_00146F60(f32 *, s32 *);
extern void func_00141C30(f32 *, f32 *, f32 *);
typedef struct SkEff {
      u8 pad00[0x40];
      u8 f40[0x10];
      s16 f50;
      s16 f52;
      s16 f54;
      s16 f56;
      s16 f58;
      u8 pad5A[0x12];
      s32 f6C;
      u8 pad70[0x8];
      s32 f78;
      u8 pad7C[0x4];
      f32 f80;
      u8 pad84[0xC];
      s16 f90;
      s16 pad92;
      s16 f94;
      s16 f96;
      s16 f98;
      s16 pad9A[2];
      s16 f9E;
      s16 fA0;
      s16 fA2;
      s16 fA4;
      s16 padA6[2];
      s16 fAA;
      u8 padAC[4];
} __attribute__((aligned(16))) SkEff;
typedef struct SkSnd {
      u8 pad00[0x10];
      s32 f10;
      s16 f14;
      s16 f16;
      u8 pad18[8];
} __attribute__((aligned(16))) SkSnd;
extern s16 func_0020F690(void);
extern void func_00214DD0(SkEff *);
extern void func_00214F80(s32, SkEff *);
extern void func_0025BD40(SkSnd *);
void FUN_00251c20(SkObjC *ob) {
    f32 v110[4] __attribute__((aligned(16)));
    f32 v100[4] __attribute__((aligned(16)));
    SkEff e;
    SkSnd sn;
    u8 *s0 = ob->unk0C;

    if (ob->unk04 & 0x200) {
        return;
    }
    if (*(s16 *)(s0 + 0x96) != 0) {
        memset_001258f8(&e, 0, 0xB0);
        e.f50 = 0x400;
        e.f52 = *(s16 *)(s0 + 0x9C);
        e.f54 = *(s16 *)(s0 + 0x9E);
        e.f56 = *(s16 *)(s0 + 0xA0);
        e.f58 = *(s16 *)(s0 + 0xA2);
        if (e.f56 == 9 || e.f58 == 5) {
            v110[1] = 1.0f;
            v110[3] = 1.0f;
            v110[0] = 0.0f;
            v110[2] = 0.0f;
            func_00146F60(v100, (s32 *)ob->unk30);
            func_00141C30((f32 *)e.f40, v110, v100);
        }
        e.f94 = *(s16 *)(s0 + 0x8C);
        e.f96 = *(s16 *)(s0 + 0x8E);
        e.f98 = *(s16 *)(s0 + 0x90);
        e.f9E = *(s16 *)(s0 + 0x92);
        e.fA0 = *(s16 *)(s0 + 0x94);
        e.fA2 = *(s16 *)(s0 + 0x96);
        e.fA4 = *(s16 *)(s0 + 0x98);
        e.fAA = *(s16 *)(s0 + 0x9A);
        e.f6C = (s32)ob->unk08;
        e.f90 = func_0020F690();
        e.f80 = *(f32 *)(s0 + 0xA4);
        e.f78 = *(s32 *)(s0 + 0xA8);
        func_00214DD0(&e);
        func_00214F80(*(s16 *)(s0 + 0x9C), &e);
    }
    if (*(s16 *)(s0 + 0x9A) != 0) {
        sn.f10 = (s32)ob->unk08;
        sn.f14 = *(s16 *)(s0 + 0x92);
        sn.f16 = *(s16 *)(s0 + 0x9A);
        func_0025BD40(&sn);
    }
}
