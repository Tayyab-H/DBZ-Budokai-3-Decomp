#include "m2c_prelude.h"
typedef struct Obj_002F03A0_a0 Obj_002F03A0_a0;
typedef struct Obj_00307F10_a0 Obj_00307F10_a0;
typedef struct Obj_00307F10_a0_30 Obj_00307F10_a0_30;

/* 0x34 bytes; used by 1 functions; e.g. arg:00307F10:arg0 */
struct Obj_00307F10_a0 {
    u8 pad_0[0x1c];
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    Obj_00307F10_a0_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_00307F10_a0[1 - 2 * (sizeof(Obj_00307F10_a0) != 0x34)];

/* 0x30 bytes; used by 1 functions; e.g. arg:00307F10:arg0>0x30 */
struct Obj_00307F10_a0_30 {
    u8 pad_0[0x10];
    Obj_002F03A0_a0 * unk_10; /* 0x10 */
    u8 pad_14[0x2];
    s8 unk_16; /* 0x16 */
    s8 unk_17; /* 0x17 */
    s8 unk_18; /* 0x18 */
    s8 unk_19; /* 0x19 */
    s8 unk_1A; /* 0x1a */
    s8 unk_1B; /* 0x1b */
    s8 unk_1C; /* 0x1c */
    s8 unk_1D; /* 0x1d */
    u8 pad_1E[0xa];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_00307F10_a0_30[1 - 2 * (sizeof(Obj_00307F10_a0_30) != 0x30)];


M2C_UNK FUN_002e6b50();
s64 FUN_002f03a0();
s64 FUN_002f03b0();
u8 * FUN_002f03c0();
M2C_UNK FUN_002f04d0();
M2C_UNK FUN_003077e0();
extern s16 D_0046B560[];
extern s8 D_004B4B5D[];
extern s8 D_004B4B5F[];
extern void FUN_00307d50();
extern void FUN_00307e40();

void FUN_00307f10(Obj_00307F10_a0 *arg0)
{
  Obj_00307F10_a0_30 *temp_s1;
  s64 temp_a0;
  s8 *var_v1;
  s8 *var_v1_2;
  u8 *temp_v0;
  temp_s1 = arg0->unk_30;
  FUN_003077e0(temp_s1);
  temp_v0 = FUN_002f03c0(temp_s1->unk_10);
  temp_s1->unk_16 = *((s8 *) (((s8 *) temp_v0) + 0xF));
  temp_s1->unk_17 = *((s8 *) (((s8 *) temp_v0) + 0x10));
  temp_s1->unk_18 = *((s8 *) (((s8 *) temp_v0) + 0x11));
  temp_s1->unk_19 = *((s8 *) (((s8 *) temp_v0) + 0x12));
  temp_s1->unk_1A = *((s8 *) (((s8 *) temp_v0) + 0x13));
  temp_s1->unk_1B = *((s8 *) (((s8 *) temp_v0) + 0x14));
  temp_s1->unk_1C = *((s8 *) (((s8 *) temp_v0) + 0x15));
  temp_s1->unk_1D = *((s8 *) (((s8 *) temp_v0) + 0xE));
  temp_s1->unk_28 = *((s32 *) (((s8 *) temp_v0) + 0));
  temp_s1->unk_2C = *((s32 *) (((s8 *) temp_v0) + 4));
  if ((((s64) (FUN_002f03b0(temp_s1->unk_10) << 0x30)) >> 0x30) >= 4)
  {
    temp_a0 = ((s64) (FUN_002f03a0(temp_s1->unk_10) << 0x30)) >> 0x30;
    switch (temp_a0)
    {
      case -1:
        return;

      case 0:
        FUN_002f04d0(temp_s1->unk_10);
        var_v1 = &FUN_00307e40;
        if (var_v1 == 0) var_v1 = 0;
        else var_v1 = &FUN_00307e40;
        arg0->unk_1C = var_v1;
        break;

      case 1:
        *D_004B4B5D = (s16) (*((&(*D_0046B560)) + (*((s16 *) (((s8 *) temp_v0) + 0xC)))));
        *D_004B4B5F = 0;
        FUN_002e6b50(temp_a0);
        var_v1_2 = &FUN_00307d50;
        if ((&FUN_00307d50) == ((void *) 0))
      {
        var_v1_2 = (void *) 0;
      }
        arg0->unk_1C = var_v1_2;
        break;

    }

  }
}

