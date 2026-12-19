#include "m2c_prelude.h"

M2C_UNK FUN_002f6e40();
M2C_UNK FUN_002f72a0();
M2C_UNK FUN_002f75a0();
s32 advance_pseudorandom_state();
M2C_UNK memcpy_00125740();
extern M2C_UNK D_005C9FF0[];
extern M2C_UNK D_005CA00B[];

s32 FUN_002f8340(u8 *arg0)
{
  u8 sp30[0x1B];
  s32 temp_s1;
  u64 temp_a1;
  temp_s1 = (advance_pseudorandom_state(0x10) << 0x10) & 0xFFFF0000;
  temp_a1 = (u32) (temp_s1 | (advance_pseudorandom_state(0x10) & 0xFFFF));
  *((s16 *) (((s8 *) arg0) + 0)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0))) + 7);
  *((s16 *) (((s8 *) arg0) + 2)) = (s16) ((*((s16 *) (((s8 *) arg0) + 2))) + 7);
  *((s16 *) (((s8 *) arg0) + 4)) = (s16) ((*((s16 *) (((s8 *) arg0) + 4))) + 7);
  *((s16 *) (((s8 *) arg0) + 8)) = (s16) ((*((s16 *) (((s8 *) arg0) + 8))) + 7);
  *((s16 *) (((s8 *) arg0) + 0xA)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xA))) + 7);
  *((s16 *) (((s8 *) arg0) + 0xC)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xC))) + 7);
  *((s16 *) (((s8 *) arg0) + 0xE)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xE))) + 7);
  *((s16 *) (((s8 *) arg0) + 0x10)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x10))) + 7);
  *((s16 *) (((s8 *) arg0) + 0x12)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x12))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x14)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x14))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x16)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x16))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x18)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x18))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x1A)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x1A))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x1C)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x1C))) + 0x12C);
  *((s16 *) (((s8 *) arg0) + 0x1E)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0x1E))) + 0x12C);
  FUN_002f75a0(arg0, temp_a1, &sp30);
  memcpy_00125740(&(*D_005CA00B), &sp30, 0x1B);
  FUN_002f72a0(&sp30);
  memcpy_00125740(&(*D_005C9FF0), &sp30, 0x1B);
  FUN_002f6e40(arg0, &sp30);
  return 0;
}

