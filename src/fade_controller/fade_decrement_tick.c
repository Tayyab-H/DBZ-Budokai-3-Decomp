#include "m2c_prelude.h"

M2C_UNK FUN_00262290();
extern M2C_UNK D_00264130[];
extern M2C_UNK (*D_00452AF0[])(f32);
extern s32 D_00470774;
extern s32 D_004707A4;
extern f32 D_004707A8;
extern f32 D_004707AC;
extern s32 D_004707B0;
extern M2C_UNK (*D_004707B4)();
extern M2C_UNK (*D_004707B8)(f32);

void fade_decrement_tick(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  f32 new_var;
  temp_f1 = D_004707A8 - (new_var = D_004707AC);
  D_004707A8 = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    var_v1 = &(*D_00264130);
    D_004707A8 = temp_f1;
    D_004707A8 = 0.0f;
    D_004707A8 = (D_004707A8 = 0.0f);
    if ((&(*D_00264130)) == ((u8 *) 0))
    {
      var_v1 = (u8 *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    if (D_004707B4 != ((u8 *) 0))
    {
      D_004707B4();
    }
    D_004707B4 = (u8 *) 0;
  }
  if (D_004707A4 == 0)
  {
    if (D_004707B8 != ((u8 *) 0))
    {
      D_004707B8(D_004707A8);
    }
  }
  else
  {
    D_00452AF0[D_004707A4](D_004707A8);
  }
  if (D_004707A8 == 1.0f)
  {
    if (D_00470774 != 0)
    {
      D_004707B0 += 1;
      if (D_004707B0 >= 0x14)
      {
        FUN_00262290(D_004707B0 - 0x14);
      }
    }
    else
    {
      D_004707B0 = 0;
      D_004707B0 = 0;
    }
  }
  else
  {
    D_004707B0 = 0;
  }
}






