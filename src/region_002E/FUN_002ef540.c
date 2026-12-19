#include "m2c_prelude.h"

M2C_UNK FUN_002e3f60();
M2C_UNK FUN_002e3f80();
M2C_UNK FUN_002ecfd0();
M2C_UNK FUN_002edc50();
M2C_UNK FUN_002ee1c0();
M2C_UNK FUN_002ee7a0();
M2C_UNK FUN_002ee9f0();
s16 FUN_002f4a70();
s16 FUN_002f4a80();
M2C_UNK FUN_002f4a90();
extern s64 D_004B4B40[];
extern void FUN_002ef4c0();
extern void FUN_002ef7c0();

void FUN_002ef540(u8 *arg0)
{
  void *var_v1;
  s16 temp_a2;
  u8 *s0;
  s32 flag;
  flag = 0;
  s0 = *((u8 **) (arg0 + 0x30));
  FUN_002ee1c0(s0);
  FUN_002ecfd0(s0, 1);
  if (FUN_002f4a80(*((s32 *) (s0 + 0x58))) == 4)
  {
    if (FUN_002f4a70(*((s32 *) (s0 + 0x58))) == 0)
    {
      flag = 1;
    }
    FUN_002f4a90(*((s32 *) (s0 + 0x58)));
    *((s32 *) (s0 + 0x58)) = 0;
    if (flag != 0)
    {
      temp_a2 = *((s16 *) (s0 + 0x14));
      *(((s8 *) (&D_004B4B40[temp_a2 * 5])) + 0x2B5D6) = 0;
      FUN_002ee7a0(s0, 0, temp_a2);
      FUN_002ee9f0(s0);
      FUN_002edc50(s0);
      *((s16 *) (s0 + 0x18)) = 4;
      FUN_002e3f80(0x3000, 0);
      FUN_002e3f60(6, -1, 0);
      var_v1 = &FUN_002ef4c0;
      if ((&FUN_002ef4c0) == 0)
      {
        var_v1 = 0;
      }
      else
      {
        var_v1 = &FUN_002ef4c0;
      }
      *((void **) (arg0 + 0x1C)) = var_v1;
    }
    else
    {
      var_v1 = &FUN_002ef7c0;
      if ((&FUN_002ef7c0) == 0)
      {
        var_v1 = 0;
      }
      else
      {
        var_v1 = &FUN_002ef7c0;
      }
      *((void **) (arg0 + 0x1C)) = var_v1;
    }
  }
}


