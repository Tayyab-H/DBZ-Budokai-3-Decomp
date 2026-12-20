/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_25A130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct ScrObj {
    char pad0[0x34];
    s32 f34;
    char pad38[4];
    f32 f3C;
    f32 f40;
    f32 f44;
    char pad48[4];
    u16 f4C[2];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    char pad60[4];
    s16 f64;
} ScrObj;
typedef struct SysDF0 {
    char pad0[0xDF0];
    s16 fDF0;
} SysDF0;
extern ScrObj *D_0058D4F0[];
extern SysDF0 *D_0046FDFC;
extern s32 func_0021C360();
s32 FUN_0025a3a0(s32, f32, f32);
typedef struct ResTbl {
    char pad0[0x14];
    void **f14;
    char pad18[4];
    void **f1C;
} ResTbl;
typedef struct SysE60 {
    char pad0[0xE60];
    void *fE60;
    char padE64[4];
    ResTbl *fE68;
} SysE60;
extern void *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern void set_resource_translation_context(void *, s32);
extern void *func_0022D860(void *, f32);
extern void func_001E9B00(s32, s32, s32, s32, f32, f32);
extern void func_0022C7D0(void *, s32, f32);
typedef struct A3Work2 {
    char pad0[0x2C];
    void *f2C[2];
} A3Work2;
typedef struct A3Work {
    A3Work2 *f0Task;
    char pad4[4];
    s32 f8;
    char padC[0xC];
    f32 f18[2];
    f32 f20[2];
    f32 f28[2];
    s16 f30[2];
    s16 f34[2];
} A3Work;
s32 FUN_0025a3a0(s32 arg, f32 x, f32 z)
{
  SysE60 *sys = (SysE60 *) D_0046FDFC;
  A3Work *w;
  A3Work2 *w2;
  s16 *cnt;
  void *v;
  s32 n;
  f32 zero;
  if (D_0058D4F0[0] == ((void *) 0))
  {
    return 0;
  }
  w = (A3Work *) (((u8 *) D_0058D4F0[0]) + 0x30);
  if (w->f30[arg] >= 3)
  {
    return 0;
  }
  if (arg == 0)
  {
    zero = 0.0f;
    func_001E9B00(1, 0x2B, 0, 0, zero, 1.0f);
  }
  else
  {
    zero = 0.0f;
    func_001E9B00(1, 0x2C, 0, 0, zero, 1.0f);
  }
  w->f20[arg] = x;
  w->f28[arg] = z;
  w->f30[arg] += 1;
  w->f8 |= (arg == 0) ? (1) : (2);
  w->f18[arg] = zero;
  if (!(x < 100.0f))
  {
    w2 = (A3Work2 *) (((u8 *) w->f0Task) + 0x30);
    D_00470704 = (v = sys->fE60);
    D_0047070C = (n = 0x4000000);
    D_00470708 = 0;
    set_resource_translation_context(v, n);
    D_00470238 = 0;
    if (w2->f2C[arg] == ((void *) 0))
    {
      s32 k = func_0021C360(w->f34[arg]);
      void **t = (void **) sys->fE68->f14;
      w2->f2C[arg] = func_0022D860(t[k + 0x84], zero);
    }
    else
    {
      func_0022C7D0(w2->f2C[arg], 1, zero);
    }
  }
  return 1;
}
