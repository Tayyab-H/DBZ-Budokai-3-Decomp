#include "m2c_prelude.h"

extern M2C_UNK D_004564A0[];
extern u8 *D_00470570;
extern u8 *D_0047091C;

void FUN_002cb470(void)
{
  u8 *new_var;
  u8 *new_var3;
  u8 *new_var2;
  if ((!((*((f32 *) (((s8 *) D_0047091C) + 0x18))) < 180.0f)) && (D_0047091C != ((u8 *) 0)))
  {
    new_var3 = (new_var2 = D_0047091C);
    *((s32 *) (((s8 *) D_0047091C) + 8)) = 3;
    new_var = new_var3;
    *((f32 *) (((s8 *) new_var2) + 0x1C)) = (f32) (-(*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
    *((f32 *) (((s8 *) new_var) + 0x18)) = 0.0f;
    ((void (**)(u8 *)) (&(*D_004564A0)))[*((s32 *) (((s8 *) new_var2) + 8))](new_var2);
  }
}



