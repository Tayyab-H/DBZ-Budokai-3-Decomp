#include "m2c_prelude.h"

M2C_UNK FUN_00208e50();
M2C_UNK FUN_00208f70();
M2C_UNK FUN_00209390();
M2C_UNK FUN_00215500();
M2C_UNK FUN_00240ff0();
M2C_UNK FUN_00243280();
M2C_UNK FUN_002bdd10();
M2C_UNK FUN_002be0b0();
extern u8 *D_0046FDCC;
extern u8 *D_0046FE44;
extern u8 *D_0047011C;
extern f32 D_0051D9A8[4];

void FUN_002bf970(u8 *arg0)
{
  s8 *new_var3;
  f32 temp_f1;
  f32 new_var2;
  f32 *new_var9;
  s16 temp_v1;
  unsigned int new_var4;
  s8 *new_var8;
  f32 new_var;
  float new_var6;
  u8 *temp_a0;
  u8 *temp_a0_2;
  f32 *new_var7;
  u8 *temp_a0_3;
  u8 *temp_a0_4;
  u8 *temp_a0_5;
  u8 *temp_s0;
  u8 *temp_s0_2;
  float new_var5;
  temp_s0 = D_0046FE44;
  if (((*((s16 *) (((s8 *) temp_s0) + 0x100))) == 1) && (!((*((s32 *) (((s8 *) D_0047011C) + 0x1BC))) & 1)))
  {
    temp_a0_3 = arg0;
    new_var3 = (s8 *) temp_s0;
    FUN_002be0b0(*((s32 *) (((s8 *) temp_a0_3) + 0xB8)));
    temp_f1 = ((f32) (*((s8 *) (((s8 *) (*((u8 **) (((s8 *) temp_a0_3) + 0xB4)))) + 0x11E7)))) / 99.0f;
    new_var5 = 0.01f;
    new_var8 = (s8 *) temp_s0;
    if ((*((s32 *) (((s8 *) temp_s0) + 0x2C))) & 2)
    {
      *((f32 *) (new_var3 + 0x24)) += new_var5 * D_0051D9A8[0];
      *((f32 *) (new_var3 + 0x28)) += new_var5 * D_0051D9A8[0];
      if (!((*((f32 *) (new_var3 + 0x24))) <= 1.0f))
      {
        *((f32 *) (new_var3 + 0x24)) = 1.0f;
      }
      if (!((*((f32 *) (((s8 *) temp_s0) + 0x28))) <= 1.0f))
      {
        *((f32 *) (new_var8 + 0x28)) = 1.0f;
      }
    }
    else
    {
      *((f32 *) (new_var8 + 0x24)) = temp_f1;
      ;
      if (!(temp_f1 <= 1.0f))
      {
        *((f32 *) (new_var8 + 0x24)) = 1.0f;
      }
      if (((*((s16 *) (new_var8 + 0x34))) != 0) || ((temp_v1 = *((s16 *) (new_var8 + 0x36)), temp_v1 == 0x28)) || (temp_v1 >= 0x40))
      {
        FUN_00243280(0);
      }
      else
      {
        *((s32 *) (new_var8 + 0x28)) = 0;
      }
    }
    FUN_00240ff0(0, *((s8 *) (new_var3 + 0x39)));
    if ((*((s16 *) (new_var3 + 0x36))) == 0xE)
    {
      FUN_002bdd10(temp_a0_3);
    }
    temp_a0 = *((u8 **) (((s8 *) D_0047011C) + 0x1B0));
    temp_s0_2 = D_0046FE44;
    if (temp_a0 != ((void *) 0))
    {
      FUN_00208f70(temp_a0);
    }
    temp_a0_2 = *((u8 **) (((s8 *) D_0047011C) + 0x1B8));
    if (temp_a0_2 != ((void *) 0))
    {
      FUN_00208f70(temp_a0_2);
    }
    if (((*((s32 *) (((s8 *) temp_a0_3) + 0xD8))) != 5) && ((*((s32 *) (((s8 *) temp_s0_2) + 0x2C))) & 0x20))
    {
      temp_a0_3 = *((u8 **) (((s8 *) D_0047011C) + 0x1B0));
      if (temp_a0_3 != ((void *) 0))
      {
        FUN_00209390(temp_a0_3);
      }
      temp_a0_4 = *((u8 **) (((s8 *) D_0047011C) + 0x1B8));
      if (temp_a0_4 != ((void *) 0))
      {
        FUN_00209390(temp_a0_4);
      }
      *((s32 *) (((s8 *) temp_s0_2) + 0x2C)) = (s32) ((*((s32 *) (((s8 *) temp_s0_2) + 0x2C))) & (~0x20));
      temp_s0 = D_0046FE44;
    }
    FUN_00208e50(0x400010, 1);
    temp_s0_2 = (s8 *) D_0046FDCC;
    ;
    ;
    if ((*((s32 *) (temp_s0_2 + 0x98))) != 0)
    {
      FUN_00215500(0x400);
    }
    temp_a0_5 = *((u8 **) (((s8 *) D_0047011C) + 0x1A4));
    if (temp_a0_5 != ((void *) 0))
    {
      FUN_00208f70(temp_a0_5);
      if ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_0047011C) + 0x1A4)))) + 0x38))) < 0)
      {
        *((u8 **) (((s8 *) D_0047011C) + 0x1A4)) = (void *) 0;
      }
    }
  }
}












