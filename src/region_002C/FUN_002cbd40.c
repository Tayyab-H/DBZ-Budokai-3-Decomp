#include "m2c_prelude.h"

M2C_UNK FUN_002eaeb0();
M2C_UNK FUN_002eaf70();
s32 FUN_002eb140();
M2C_UNK FUN_002eb380();
extern M2C_UNK D_004564A0[];
extern u8 *D_00470570;
extern u8 *D_0047091C;
extern M2C_UNK D_00492FCE[];

void FUN_002cbd40(void)
{
  s32 new_var2;
  s32 var_a0;
  u32 var_s1;
  s32 new_var3;
  u8 *temp_s0;
  u8 *new_var;
  temp_s0 = D_0047091C;
  var_s1 = 0;
  if (!((*((f32 *) (((s8 *) temp_s0) + 0x18))) <= 5.0f))
  {
    var_s1 = (*((u16 *) (((u8 *) D_00492FCE) + (((((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x13A4))) * 3) << 3) - (*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x13A4)))) << 3)))) & 0xFFFFu;
  }
  FUN_002eaf70(var_s1 & 0x4000);
  new_var3 = FUN_002eb140();
  var_a0 = new_var3;
  if ((var_a0 == 0) && (var_s1 & 8))
  {
    FUN_002eaeb0(var_a0);
    var_a0 = 1;
  }
  if (var_a0 != 0)
  {
    FUN_002eb380(var_a0);
    new_var2 = new_var3;
    if ((*((s32 *) (((s8 *) temp_s0) + 0xC))) != (*((s32 *) (((s8 *) temp_s0) + 0x14))))
    {
      if (D_0047091C != ((void *) 0))
      {
        temp_s0 = (s8 *) D_0047091C;
        new_var = D_0047091C;
        *((s32 *) (temp_s0 + 8)) = 1;
        temp_s0 = new_var;
        *((f32 *) (temp_s0 + 0x1C)) = (f32) (-(*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
        *((f32 *) (temp_s0 + 0x18)) = 0.0f;
        ((M2C_UNK (*)()) (*((s32 *) (((u8 *) D_004564A0) + ((*((s32 *) (temp_s0 + 8))) * 4)))))(new_var);
      }
    }
    else
    {
      if (((temp_s0 = D_0047091C) != ((void *) 0)) & ((char) 0xFFu))
      {
        *((s32 *) (temp_s0 + 8)) = 4;
        *((f32 *) (temp_s0 + 0x1C)) = (f32) (-(*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
        *((f32 *) (temp_s0 + 0x18)) = 0.0f;
        ((M2C_UNK (*)()) (*((s32 *) ((&(*(new_var = D_004564A0))) + ((*((s32 *) (temp_s0 + 8))) * 4)))))(temp_s0);
        var_a0 = new_var2;
      }
    }
  }
}






